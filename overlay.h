#ifndef OVL_OVERLAY_H
#define OVL_OVERLAY_H
#include <stdint.h>

/* Colors are 0xRRGGBBAA. Coordinates are in host drawing units, origin top left. */
typedef struct ovl_rect { float x,y,w,h; } ovl_rect;
typedef struct ovl_canvas {
    void *user;
    void (*fill)(void *, ovl_rect, uint32_t);
    void (*text)(void *, float, float, const char *, uint32_t);
} ovl_canvas;

/* Zero initialize once per viewport. */
typedef struct ovl_ui {
    ovl_canvas canvas;
    int open, down, pressed, released;
    unsigned active;
    float x,y,press_x,press_y;
} ovl_ui;

static inline ovl_rect ovl_box(float x,float y,float w,float h) {
    ovl_rect r={x,y,w,h}; return r;
}
static inline int ovl_contains(ovl_rect r,float x,float y) {
    return x>=r.x && y>=r.y && x<r.x+r.w && y<r.y+r.h;
}
static inline void ovl_show(ovl_ui *u,int visible) {
    u->open=!!visible;
    u->active=0;
    u->down=u->pressed=u->released=0;
}
/* Pass key-down events only. Returns whether the overlay consumed the key. */
static inline int ovl_key(ovl_ui *u,int shift_tab,int escape,int repeat) {
    if (shift_tab) {
        if (!repeat) ovl_show(u,!u->open);
        return 1;
    }
    if (!u->open) return 0;
    if (escape && !repeat) ovl_show(u,0);
    return 1;
}
static inline int ovl_pointer(ovl_ui *u,float x,float y,int down) {
    if (!u->open) return 0;
    if (u->released) return 1;
    u->x=x; u->y=y;
    if (down && !u->down) {
        u->pressed=1; u->press_x=x; u->press_y=y;
    }
    if (!down && u->down) u->released=1;
    u->down=!!down;
    return 1;
}
static inline void ovl_fill(ovl_ui *u,ovl_rect r,uint32_t color) {
    if (u->open && r.w>0 && r.h>0) u->canvas.fill(u->canvas.user,r,color);
}
static inline void ovl_label(ovl_ui *u,float x,float y,const char *s,uint32_t color) {
    if (u->open) u->canvas.text(u->canvas.user,x,y,s,color);
}
static inline int ovl_begin(ovl_ui *u,ovl_canvas canvas,float w,float h) {
    if (!u->open) return 0;
    u->canvas=canvas;
    ovl_fill(u,ovl_box(0,0,w,h),0x040916ad);
    return 1;
}
static inline void ovl_end(ovl_ui *u) {
    if (u->released) u->active=0;
    u->pressed=u->released=0;
}
static inline void ovl_panel(ovl_ui *u,ovl_rect r,const char *title) {
    ovl_fill(u,ovl_box(r.x+5,r.y+8,r.w,r.h),0x02061566);
    ovl_fill(u,r,0x152039fa);
    ovl_fill(u,ovl_box(r.x,r.y,r.w,40),0x223252ff);
    ovl_fill(u,ovl_box(r.x,r.y,4,40),0x65ead3ff);
    ovl_label(u,r.x+18,r.y+16,title,0xf4f7ffff);
}
/* IDs must be stable, unique and nonzero. */
static inline int ovl_capture(ovl_ui *u,unsigned id,ovl_rect r) {
    if (!u->open || !id) return 0;
    if (!u->active && u->pressed && ovl_contains(r,u->press_x,u->press_y))
        u->active=id;
    return u->active==id;
}
static inline int ovl_button(ovl_ui *u,unsigned id,ovl_rect r,const char *label) {
    int hot=ovl_contains(r,u->x,u->y), held=ovl_capture(u,id,r);
    ovl_fill(u,r,held ? 0x44c5b2ff : hot ? 0x84f6deff : 0x344a70ff);
    ovl_label(u,r.x+14,r.y+(r.h-8)/2,label,hot||held ? 0x081b29ff : 0xffffffff);
    return held && hot && u->released;
}
static inline int ovl_slider(ovl_ui *u,unsigned id,ovl_rect r,float *value) {
    int held=ovl_capture(u,id,r);
    float before=*value, t;
    if (!u->open || r.w<=0) return 0;
    t=held ? (u->x-r.x)/r.w : before;
    *value=t<0 ? 0 : t>1 ? 1 : t;
    ovl_fill(u,ovl_box(r.x,r.y+r.h/2-2,r.w,4),0x394f72ff);
    ovl_fill(u,ovl_box(r.x,r.y+r.h/2-2,r.w*(*value),4),0x65ead3ff);
    ovl_fill(u,ovl_box(r.x+(r.w-8)*(*value),r.y,8,r.h),0xffffffff);
    return *value!=before;
}
#endif
