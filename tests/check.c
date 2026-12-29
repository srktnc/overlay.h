#include "../overlay.h"
#include <assert.h>
static void fill(void *p,ovl_rect r,uint32_t c) {
    assert(r.w>0 && r.h>0 && c); ++*(int *)p;
}
static void text(void *p,float x,float y,const char *s,uint32_t c) {
    assert(x>=0 && y>=0 && *s && c); ++*(int *)p;
}
int main(void) {
    static ovl_ui u;
    int calls=0;
    ovl_canvas canvas={&calls,fill,text};
    ovl_rect r=ovl_box(0,0,100,20);
    float v=0;
    assert(!ovl_begin(&u,canvas,100,100) && !calls);
    assert(!ovl_pointer(&u,10,10,1) && !ovl_key(&u,0,0,0));
    assert(ovl_key(&u,1,0,0) && u.open);
    assert(ovl_key(&u,1,0,1) && u.open);
    assert(ovl_pointer(&u,10,10,1) && ovl_pointer(&u,10,10,0));
    assert(ovl_begin(&u,canvas,100,100));
    assert(ovl_button(&u,1,r,"OK") && calls==3);
    ovl_end(&u);
    ovl_pointer(&u,10,10,1);
    assert(ovl_begin(&u,canvas,100,100));
    assert(!ovl_button(&u,1,r,"OK"));
    ovl_end(&u);
    ovl_pointer(&u,120,10,0);
    assert(ovl_begin(&u,canvas,100,100));
    assert(!ovl_button(&u,1,r,"OK"));
    ovl_end(&u);
    ovl_pointer(&u,50,10,1);
    assert(ovl_begin(&u,canvas,100,100));
    assert(ovl_slider(&u,2,r,&v) && v==0.5f);
    ovl_end(&u);
    ovl_pointer(&u,150,40,1);
    assert(ovl_begin(&u,canvas,100,100));
    assert(ovl_slider(&u,2,r,&v) && v==1);
    ovl_end(&u);
    assert(ovl_key(&u,0,1,0) && !u.open && !u.active && !u.down);
    assert(ovl_key(&u,1,0,0) && u.open);
    assert(ovl_key(&u,1,0,0) && !u.open);
    return 0;
}
