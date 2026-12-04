/* Named parts that the runtime adds to a save container (win.h: save_part_put, save_part_get).
 *
 * The container is that of season.c: three words (version, flags, count), then 1000 rows of 0x10c bytes (offset,
 * size, name of 260 bytes), then the parts. Version 2 and 4 store each part with the byte run code of zwrite
 * 0x932e10, version 1 and 3 store it as it is. The original opens a part by its exact name (zopen 0x9326e0) and
 * extracts only the parts whose name ends in .tmp (load_game_data 0x82a9c0 calls 0x933320 with "*.tmp" at
 * 0x82acbc), so it never reads a part of another name. The proof for the season part:
 * docs/research/2026-10-17-season-save-part.md.
 *
 * The code is that of season.c (add_part, read_part) with the part's name as an argument. season.c keeps its own
 * copy, so the season part stays as tested. Only host file calls: no game memory. */
#include "win.h"
#include "../host.h"

#include <fcntl.h>
#include <stdlib.h>
#include <string.h>

#define HEADER_ROWS 1000u
#define ROW_SIZE 0x10cu
#define ROW_NAME 8u
#define NAME_SIZE 260u
#define MAX_PARTS 999u             /* zopen 0x9326e0 refuses a new part when the count is 999 (0x932a3e) */

static int read_at(int fd, int64_t at, void *buf, uint32_t n)
{
    return host_seek(fd, at, SEEK_SET) == at && host_read(fd, buf, n) == (long)n;
}

static int write_at(int fd, int64_t at, const void *buf, uint32_t n)
{
    return host_seek(fd, at, SEEK_SET) == at && host_write(fd, buf, n) == (long)n;
}

static void put32(uint8_t *p, uint32_t v) { memcpy(p, &v, 4); }
static uint32_t get32(const uint8_t *p) { uint32_t v; memcpy(&v, p, 4); return v; }

/* The byte run code of zwrite 0x932e10 (season.c encode). */
static uint32_t encode(const uint8_t *in, uint32_t n, uint8_t *out)
{
    uint32_t o = 0;
    for (uint32_t i = 0; i < n;) {
        uint32_t j = i + 1;
        while (j < n && in[j] == in[i] && j - i < 0x7f) j++;
        uint32_t count = j - i;
        if (count < 2 && in[i] < 0x81) {
            out[o++] = in[i];
        } else {
            out[o++] = (uint8_t)(count + 0x80);
            out[o++] = in[i];
        }
        i = j;
    }
    return o;
}

/* The decoder of zread 0x932c30 (season.c decode): n bytes out of at most room stored bytes. */
static int decode(const uint8_t *in, uint32_t room, uint8_t *out, uint32_t n)
{
    uint32_t o = 0, i = 0;
    while (o < n && i < room) {
        uint8_t b = in[i++];
        if (b < 0x81) { out[o++] = b; continue; }
        if (i >= room) return 0;
        for (uint32_t k = 0; k < (uint32_t)(b - 0x80) && o < n; k++) out[o++] = in[i];
        i++;
    }
    return o == n;
}

int save_part_put(const char *host, const char *name, const uint8_t *data, uint32_t size)
{
    size_t name_len = strlen(name);
    if (name_len >= NAME_SIZE) return 1;
    int fd = host_open(host, O_RDWR, 0);
    if (fd < 0) return 1;
    int bad = 1;
    uint8_t head[12], row[ROW_SIZE], *stored = NULL;
    if (!read_at(fd, 0, head, 12)) goto done;
    uint32_t version = get32(head), count = get32(head + 8);
    if (version < 1 || version > 4 || count > HEADER_ROWS) goto done;
    uint32_t at = count;                        /* the row of the part: a new row, or the row it has */
    for (uint32_t k = 0; k < count; k++) {
        if (!read_at(fd, 12 + (int64_t)k * ROW_SIZE, row, ROW_SIZE)) goto done;
        if (!strncmp((const char *)row + ROW_NAME, name, NAME_SIZE)) { at = k; break; }
    }
    if (at == count && count >= MAX_PARTS) goto done;
    stored = malloc(2 * (size_t)size + 1);
    if (!stored) goto done;
    uint32_t n = size;
    if (version == 2 || version == 4) n = encode(data, size, stored);
    else memcpy(stored, data, size);
    int64_t end = host_seek(fd, 0, SEEK_END);
    /* The row holds an unsigned 32-bit offset: the part must end below 4 GB. */
    if (end < 12 + (int64_t)HEADER_ROWS * ROW_SIZE || end + n > 0xfffffffe) goto done;
    /* The bytes first, then the row, then the count: a write that stops half way leaves the old file whole. */
    if (!write_at(fd, end, stored, n)) goto done;
    memset(row, 0, sizeof row);
    put32(row, (uint32_t)end);
    put32(row + 4, size);
    memcpy(row + ROW_NAME, name, name_len + 1);
    if (!write_at(fd, 12 + (int64_t)at * ROW_SIZE, row, ROW_SIZE)) goto done;
    if (at == count) {
        put32(head + 8, count + 1);
        if (!write_at(fd, 8, head + 8, 4)) goto done;
    }
    bad = 0;
done:
    free(stored);
    host_close(fd);
    return bad;
}

int save_part_get(const char *host, const char *name, uint32_t max, uint8_t **data, uint32_t *size)
{
    *data = NULL;
    *size = 0;
    int fd = host_open(host, O_RDONLY, 0);
    if (fd < 0) return 0;
    int result = 0;
    uint8_t head[12], row[ROW_SIZE], *stored = NULL, *out = NULL;
    if (!read_at(fd, 0, head, 12)) goto done;
    uint32_t version = get32(head), count = get32(head + 8);
    if (version < 1 || version > 4 || count > HEADER_ROWS) goto done;
    for (uint32_t k = 0; k < count; k++) {
        if (!read_at(fd, 12 + (int64_t)k * ROW_SIZE, row, ROW_SIZE)) goto done;
        if (strncmp((const char *)row + ROW_NAME, name, NAME_SIZE)) continue;
        result = -1;
        uint32_t offset = get32(row), n = get32(row + 4);
        if (n == 0 || n > max) break;
        int64_t end = host_seek(fd, 0, SEEK_END);
        if (end <= (int64_t)offset) break;
        uint32_t room = end - offset < 2 * (int64_t)max ? (uint32_t)(end - offset) : 2 * max;
        stored = malloc(room);
        out = malloc(n);
        if (!stored || !out || !read_at(fd, offset, stored, room)) break;
        if (version == 2 || version == 4) {
            if (!decode(stored, room, out, n)) break;
        } else {
            if (room < n) break;
            memcpy(out, stored, n);
        }
        *data = out;
        *size = n;
        out = NULL;
        result = 1;
        break;
    }
done:
    free(stored);
    free(out);
    host_close(fd);
    return result;
}
