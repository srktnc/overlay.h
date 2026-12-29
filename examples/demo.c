#include <SDL3/SDL.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "../overlay.h"

static void color(SDL_Renderer *r,uint32_t c) {
    SDL_SetRenderDrawColor(r,c>>24,(c>>16)&255,(c>>8)&255,c&255);
}
static void fill(void *ctx,ovl_rect b,uint32_t c) {
    SDL_FRect rect={b.x,b.y,b.w,b.h};
    color(ctx,c);
    SDL_RenderFillRect(ctx,&rect);
}
static void label(void *ctx,float x,float y,const char *s,uint32_t c) {
    color(ctx,c);
    SDL_RenderDebugText(ctx,x,y,s);
}
static void scene(SDL_Renderer *r,float time,int trails) {
    color(r,0x101934ff);
    SDL_RenderClear(r);
    for (int i=0;i<450;i++)
        fill(r,ovl_box((i*719)%960,(i*i*37+i*19)%540,2,2),0xb3cdff88);
    for (int i=0;i<8;i++) {
        float radius=70+54*i,angle=time/(i+1)+i*2.6f;
        for (int j=0;j<560;j++) {
            float a=angle-j*0.01122f;
            float x=radius*cosf(a),y=radius*sinf(a)*0.54f;
            float size=j==0 ? 12 : trails && j<45 ? 4 : 1;
            fill(r,ovl_box(580+x+y*0.4f-size/2,270+y-x*0.36f-size/2,size,size),
                 j==0 ? 0xffcd80ff : trails && j<45 ? 0x76edffff : 0x759dffff);
        }
    }
    for (int i=60;i>0;i--) {
        float w=sqrtf(3600-i*i);
        fill(r,ovl_box(580-w,270-i,2*w,2*i),0xffae4333);
    }
    label(r,24,24,"ORBIT   /   SHIFT + TAB   Open controls",0xf8fbffff);
}
int main(int argc,char **argv) {
    int preview=argc>1 && !strcmp(argv[1],"--preview");
    SDL_Window *window=NULL;
    SDL_Renderer *r=NULL;
    SDL_Surface *surface=NULL;
    if (preview) {
        surface=SDL_CreateSurface(960,540,SDL_PIXELFORMAT_RGBA32);
        if (surface) r=SDL_CreateSoftwareRenderer(surface);
    } else if (SDL_Init(SDL_INIT_VIDEO)) {
        SDL_CreateWindowAndRenderer("Orbit | overlay.h",960,540,0,&window,&r);
    }
    if (!r || !SDL_SetRenderDrawBlendMode(r,SDL_BLENDMODE_BLEND)) {
        fprintf(stderr,"%s\n",SDL_GetError()); return 1;
    }
    ovl_canvas canvas={r,fill,label};
    ovl_ui ui={0};
    int running=1,trails=1,paused=0,status=0;
    float speed=0.65f,time=2;
    Uint64 last=SDL_GetTicks();
    if (preview) ovl_key(&ui,1,0,0);
    while (running) {
        SDL_Event e;
        while (!preview && SDL_PollEvent(&e)) {
            if (e.type==SDL_EVENT_QUIT) running=0;
            if (e.type==SDL_EVENT_WINDOW_FOCUS_LOST) ovl_show(&ui,0);
            if (e.type==SDL_EVENT_KEY_DOWN) {
                if (ovl_key(&ui,e.key.key==SDLK_TAB && (e.key.mod&SDL_KMOD_SHIFT),
                            e.key.key==SDLK_ESCAPE,e.key.repeat)) continue;
                if (e.key.key==SDLK_SPACE && !e.key.repeat) paused=!paused;
            }
            if (e.type==SDL_EVENT_MOUSE_MOTION)
                ovl_pointer(&ui,e.motion.x,e.motion.y,(e.motion.state&SDL_BUTTON_LMASK)!=0);
            if ((e.type==SDL_EVENT_MOUSE_BUTTON_DOWN || e.type==SDL_EVENT_MOUSE_BUTTON_UP)
                && e.button.button==SDL_BUTTON_LEFT)
                ovl_pointer(&ui,e.button.x,e.button.y,e.type==SDL_EVENT_MOUSE_BUTTON_DOWN);
        }
        Uint64 now=SDL_GetTicks();
        if (!paused) time+=(now-last)*0.003f*speed;
        last=now;
        scene(r,time,trails);
        if (ovl_begin(&ui,canvas,960,540)) {
            char info[64];
            ovl_fill(&ui,ovl_box(0,0,960,56),0x101a30ff);
            ovl_label(&ui,32,24,"OVERLAY.H    /    ORBIT",0x65ead3ff);
            ovl_label(&ui,760,24,"SHIFT + TAB   Close",0xffffffff);
            ovl_panel(&ui,ovl_box(52,118,304,306),"Simulation");
            snprintf(info,sizeof info,"Orbital speed              %3d%%",(int)(speed*100+0.5f));
            ovl_label(&ui,76,186,info,0xd6e3ffff);
            ovl_slider(&ui,1,ovl_box(76,210,256,18),&speed);
            if (ovl_button(&ui,2,ovl_box(76,252,256,38),trails?"Trails                     ON":"Trails                    OFF")) trails=!trails;
            if (ovl_button(&ui,3,ovl_box(76,300,256,38),paused?"Resume simulation":"Pause simulation")) paused=!paused;
            if (ovl_button(&ui,4,ovl_box(76,364,256,38),"Back to orbit            ESC")) ovl_show(&ui,0);
            ovl_end(&ui);
        }
        SDL_RenderPresent(r);
        if (preview) {
            status=!SDL_SaveBMP(surface,"preview.bmp");
            break;
        }
        SDL_Delay(16);
    }
    SDL_DestroyRenderer(r);
    if (surface) SDL_DestroySurface(surface);
    if (window) SDL_DestroyWindow(window);
    SDL_Quit();
    return status;
}
