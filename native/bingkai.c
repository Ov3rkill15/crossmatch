#define _GNU_SOURCE
// Bingkai jendela lewat X11. Pustaka `ui` tidak punya fungsi untuk mengecilkan, membesarkan, atau
// menggeser jendela, jadi permintaannya dikirim ke pengelola jendela lewat koneksi sendiri. Bingkai
// bawaannya dilepas karena Crossmatch menggambar bilahnya sendiri.
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <xcb/xcb.h>
#include "ikon.h"

static xcb_connection_t *conn;
static xcb_window_t root, window;

static xcb_atom_t atom(const char *name) {
    xcb_intern_atom_reply_t *r = xcb_intern_atom_reply(conn, xcb_intern_atom(conn, 0, (uint16_t)strlen(name), name), NULL);
    xcb_atom_t a = r ? r->atom : XCB_ATOM_NONE;
    free(r);
    return a;
}

// Isi properti bertipe angka 32 bit; mengembalikan jumlahnya.
static uint32_t values(xcb_window_t w, const char *name, uint32_t *out, uint32_t max) {
    xcb_get_property_reply_t *r = xcb_get_property_reply(conn, xcb_get_property(conn, 0, w, atom(name), XCB_ATOM_ANY, 0, max), NULL);
    uint32_t n = 0;
    if (r && r->format == 32) {
        n = (uint32_t)xcb_get_property_value_length(r) / 4u;
        if (n > max) n = max;
        memcpy(out, xcb_get_property_value(r), n * 4u);
    }
    free(r);
    return n;
}

// Jendela milik proses ini.
static xcb_window_t find(xcb_window_t w, int depth) {
    uint32_t pid = 0;
    if (values(w, "_NET_WM_PID", &pid, 1) == 1 && pid == (uint32_t)getpid()) return w;
    if (depth > 3) return 0;
    xcb_query_tree_reply_t *t = xcb_query_tree_reply(conn, xcb_query_tree(conn, w), NULL);
    if (!t) return 0;
    xcb_window_t found = 0;
    xcb_window_t *kids = xcb_query_tree_children(t);
    for (int i = 0; i < xcb_query_tree_children_length(t) && !found; i++) found = find(kids[i], depth + 1);
    free(t);
    return found;
}

static int32_t ask(const char *type, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e) {
    xcb_client_message_event_t m = { .response_type = XCB_CLIENT_MESSAGE, .format = 32, .window = window, .type = atom(type) };
    uint32_t data[5] = { a, b, c, d, e };
    memcpy(m.data.data32, data, sizeof data);
    xcb_send_event(conn, 0, root, XCB_EVENT_MASK_SUBSTRUCTURE_REDIRECT | XCB_EVENT_MASK_SUBSTRUCTURE_NOTIFY, (const char *)&m);
    xcb_flush(conn);
    return xcb_connection_has_error(conn) ? -1 : 0;
}

// Dipanggil sebelum jendela dibuka. Di Wayland tidak ada cara untuk memindahkan jendela dari luar
// `ui`, jadi X11 didahulukan jika ada.
int32_t crossmatch_frame_prefer(void) {
    const char *display = getenv("DISPLAY");
    if (!display || !display[0]) return -1;
    conn = xcb_connect(NULL, NULL);
    if (xcb_connection_has_error(conn)) {
        xcb_disconnect(conn);
        conn = NULL;
        return -1;
    }
    root = xcb_setup_roots_iterator(xcb_get_setup(conn)).data->root;
    return setenv("WAYLAND_DISPLAY", "", 1);
}

// Melepas bingkai bawaan. Pengelola jendela membacanya saat jendela dipetakan, jadi dipanggil
// selagi jendelanya masih tersembunyi.
int32_t crossmatch_frame_strip(void) {
    if (!conn) return -1;
    window = find(root, 0);
    if (!window) return -1;
    xcb_change_property(conn, XCB_PROP_MODE_REPLACE, window, atom("_NET_WM_ICON"), XCB_ATOM_CARDINAL, 32, sizeof ikon / sizeof ikon[0], ikon);
    uint32_t hints[5] = { 2u, 0u, 0u, 0u, 0u };
    xcb_atom_t motif = atom("_MOTIF_WM_HINTS");
    xcb_void_cookie_t set = xcb_change_property_checked(conn, XCB_PROP_MODE_REPLACE, window, motif, motif, 32, 5, hints);
    xcb_generic_error_t *failed = xcb_request_check(conn, set);
    free(failed);
    return failed ? -1 : 0;
}

// Lebar (0) atau tinggi (1) layar dalam piksel; 0 jika tidak diketahui.
int32_t crossmatch_frame_screen(int32_t side) {
    if (!conn) return 0;
    const xcb_screen_t *s = xcb_setup_roots_iterator(xcb_get_setup(conn)).data;
    return side ? s->height_in_pixels : s->width_in_pixels;
}

int32_t crossmatch_frame_minimize(void) { return window ? ask("WM_CHANGE_STATE", 3, 0, 0, 0, 0) : -1; }

int32_t crossmatch_frame_maximize(void) {
    return window ? ask("_NET_WM_STATE", 2, atom("_NET_WM_STATE_MAXIMIZED_VERT"), atom("_NET_WM_STATE_MAXIMIZED_HORZ"), 1, 0) : -1;
}

// 1 jika jendela sedang besar.
int32_t crossmatch_frame_maximized(void) {
    if (!window || xcb_connection_has_error(conn)) return 0;
    uint32_t states[16];
    xcb_atom_t vert = atom("_NET_WM_STATE_MAXIMIZED_VERT");
    uint32_t n = values(window, "_NET_WM_STATE", states, 16);
    for (uint32_t i = 0; i < n; i++) if (states[i] == vert) return 1;
    return 0;
}

// 1 jika jendela ini, atau anaknya, yang sedang menerima ketikan; -1 jika tidak diketahui.
int32_t crossmatch_frame_active(void) {
    if (!window || xcb_connection_has_error(conn)) return -1;
    xcb_get_input_focus_reply_t *f = xcb_get_input_focus_reply(conn, xcb_get_input_focus(conn), NULL);
    if (!f) return -1;
    xcb_window_t at = f->focus;
    free(f);
    for (int depth = 0; at > 1 && at != root && depth < 4; depth++) {
        if (at == window) return 1;
        xcb_query_tree_reply_t *t = xcb_query_tree_reply(conn, xcb_query_tree(conn, at), NULL);
        if (!t) return 0;
        at = t->parent;
        free(t);
    }
    return 0;
}

// Menyerahkan seretan ke pengelola jendela. `direction` menurut _NET_WM_MOVERESIZE: 0-7 sisi dan
// sudut searah jarum jam dari kiri atas, 8 menggeser.
int32_t crossmatch_frame_drag(uint32_t direction) {
    if (!window) return -1;
    xcb_query_pointer_reply_t *p = xcb_query_pointer_reply(conn, xcb_query_pointer(conn, root), NULL);
    if (!p) return -1;
    uint32_t x = (uint32_t)p->root_x, y = (uint32_t)p->root_y;
    free(p);
    int32_t asked = ask("_NET_WM_MOVERESIZE", x, y, direction, 1, 1);
    // Pengelola jendela mengambil alih penunjuk, jadi jendela tidak pernah menerima pelepasan
    // tombolnya dan akan mengira tombol itu masih ditekan.
    xcb_button_release_event_t up = {
        .response_type = XCB_BUTTON_RELEASE, .detail = 1, .root = root, .event = window,
        .root_x = (int16_t)x, .root_y = (int16_t)y, .event_x = -1, .event_y = -1,
        .state = XCB_BUTTON_MASK_1, .same_screen = 1,
    };
    xcb_send_event(conn, 0, window, XCB_EVENT_MASK_NO_EVENT, (const char *)&up);
    xcb_flush(conn);
    return asked;
}
