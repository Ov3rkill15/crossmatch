#define _GNU_SOURCE
// Gambar emoji berwarna dari huruf emoji Windows. Tanpa pustaka huruf atau berkasnya, emoji tampil
// seperti teks biasa.
#include <limits.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#if __has_include(<ft2build.h>) && __has_include(<hb.h>) && __has_include(<hb-ft.h>)
#include <ft2build.h>
#include FT_FREETYPE_H
#include <hb.h>
#include <hb-ft.h>

#define DEP(name, lib) static const char name[] __attribute__((used, section(".blood.deplibs"), aligned(1))) = lib
DEP(dep_freetype, "freetype");
DEP(dep_harfbuzz, "harfbuzz");

static FT_Library library;
static FT_Face face;
static int tried;

static int ready(void) {
    if (tried) return face != NULL;
    tried = 1;
    const char *path = getenv("CROSSMATCH_EMOJI");
    if (!path || !path[0]) path = "/mnt/c/Windows/Fonts/seguiemj.ttf";
    if (FT_Init_FreeType(&library) != 0) return 0;
    if (FT_New_Face(library, path, 0, &face) != 0) face = NULL;
    if (face && (!FT_HAS_COLOR(face) || !FT_IS_SCALABLE(face))) {
        FT_Done_Face(face);
        face = NULL;
    }
    return face != NULL;
}

// Menumpuk satu gambar huruf ke `out` (RGBA, warna sudah dikali alfa) yang sisinya `px`.
static void put(const FT_Bitmap *m, int left, int top, uint32_t px, uint8_t *out) {
    for (int y = 0; y < (int)m->rows; y++) {
        for (int x = 0; x < (int)m->width; x++) {
            int ox = left + x, oy = top + y;
            if (ox < 0 || oy < 0 || ox >= (int)px || oy >= (int)px) continue;
            // FreeType memberi BGRA yang sudah dikali alfa.
            const uint8_t *s = m->buffer + y * m->pitch + x * 4;
            uint8_t *d = out + ((size_t)oy * px + (size_t)ox) * 4u;
            uint32_t keep = 255u - s[3];
            for (int c = 0; c < 4; c++) d[c] = (uint8_t)(s[c == 3 ? 3 : 2 - c] + (d[c] * keep + 127u) / 255u);
        }
    }
}

typedef struct { int x0, y0, x1, y1; } box_t;

// Menata `n` huruf. Dengan `out`, hurufnya digambar setelah digeser `dx`, `dy`; tanpa itu hanya
// batasnya yang dihitung. Mengembalikan 0 jika ada huruf yang tidak dikenal.
static int run(const hb_glyph_info_t *info, const hb_glyph_position_t *at, unsigned n, int dx, int dy, uint32_t px, uint8_t *out, box_t *box) {
    int pen = 0;
    for (unsigned i = 0; i < n; i++) {
        if (!info[i].codepoint || FT_Load_Glyph(face, info[i].codepoint, FT_LOAD_COLOR | FT_LOAD_RENDER) != 0) return 0;
        const FT_GlyphSlot g = face->glyph;
        int x = (pen + at[i].x_offset) / 64 + g->bitmap_left, y = -at[i].y_offset / 64 - g->bitmap_top;
        pen += at[i].x_advance;
        if (!g->bitmap.width || !g->bitmap.rows) continue;
        if (g->bitmap.pixel_mode != FT_PIXEL_MODE_BGRA || g->bitmap.pitch <= 0) return 0;
        if (out) put(&g->bitmap, x + dx, y + dy, px, out);
        int right = x + (int)g->bitmap.width, low = y + (int)g->bitmap.rows;
        if (x < box->x0) box->x0 = x;
        if (y < box->y0) box->y0 = y;
        if (right > box->x1) box->x1 = right;
        if (low > box->y1) box->y1 = low;
    }
    return box->x1 > box->x0 && box->y1 > box->y0;
}

// Menggambar satu emoji `text` di tengah persegi `px` sebagai RGBA biasa. Mengembalikan 1 jika berhasil.
int32_t crossmatch_emoji_draw(const uint8_t *text, size_t len, uint32_t px, uint8_t *out, size_t cap) {
    if (!text || !len || len > 256 || px < 8 || px > 256 || cap < (size_t)px * px * 4u || !ready()) return 0;
    int32_t ok = 0;
    uint32_t size = px * 9u / 10u;
    // Gabungan seperti keluarga dan bendera bisa lebih lebar dari satu emoji, jadi dikecilkan sampai muat.
    for (int round = 0; round < 4 && !ok && size >= 6u; round++) {
        if (FT_Set_Pixel_Sizes(face, 0, size) != 0) break;
        hb_font_t *font = hb_ft_font_create_referenced(face);
        hb_buffer_t *buf = hb_buffer_create();
        hb_buffer_add_utf8(buf, (const char *)text, (int)len, 0, (int)len);
        hb_buffer_guess_segment_properties(buf);
        hb_shape(font, buf, NULL, 0);
        unsigned n = 0;
        const hb_glyph_info_t *info = hb_buffer_get_glyph_infos(buf, &n);
        const hb_glyph_position_t *at = hb_buffer_get_glyph_positions(buf, &n);
        box_t box = { INT_MAX, INT_MAX, INT_MIN, INT_MIN };
        int known = run(info, at, n, 0, 0, px, NULL, &box);
        if (known) {
            uint32_t w = (uint32_t)(box.x1 - box.x0), h = (uint32_t)(box.y1 - box.y0), side = w > h ? w : h;
            if (side <= px) {
                memset(out, 0, (size_t)px * px * 4u);
                run(info, at, n, ((int)px - (int)w) / 2 - box.x0, ((int)px - (int)h) / 2 - box.y0, px, out, &box);
                ok = 1;
            } else {
                size = size * px / side;
            }
        }
        hb_buffer_destroy(buf);
        hb_font_destroy(font);
        if (!known) break;
    }
    // Pustaka `ui` meminta warna yang belum dikali alfa.
    for (size_t i = 0; ok && i < (size_t)px * px * 4u; i += 4) {
        uint32_t a = out[i + 3];
        for (int c = 0; a && c < 3; c++) {
            uint32_t full = (out[i + (size_t)c] * 255u + a / 2u) / a;
            out[i + (size_t)c] = (uint8_t)(full > 255u ? 255u : full);
        }
    }
    return ok;
}
#else
int32_t crossmatch_emoji_draw(const uint8_t *text, size_t len, uint32_t px, uint8_t *out, size_t cap) {
    (void)text; (void)len; (void)px; (void)out; (void)cap;
    return 0;
}
#endif
