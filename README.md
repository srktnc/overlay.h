# overlay.h

A single-header in-game overlay for C99 and C++11. Two callbacks draw rectangles and text. The header has no external dependencies or heap allocations.

![Orbit demo with simulation controls](preview.png)

## Run the example

Run `make demo` with SDL3 and pkg-config installed. Shift+Tab toggles the overlay. Drag the speed slider, switch trails on or off, or pause the simulation. Esc returns to the scene. Space pauses the simulation when the overlay is closed.

Run `make test` for C and C++ tests without SDL. Run `./orbit --preview` after building to render a frame to preview.bmp without opening a window.

## Integrate

Copy overlay.h into your project. Keep one zero-initialized ovl_ui per viewport. Supply alpha-blended fill and text callbacks using top-left coordinates and 0xRRGGBBAA colors. Labels assume an 8-pixel font height. See [the SDL3 example](examples/demo.c) for both callbacks.

Forward key downs to `ovl_key(&ui, shift_tab, escape, repeat)` and mouse motion and left button changes to `ovl_pointer(&ui, x, y, left_down)`. Use the same coordinates as your canvas. A nonzero return consumes the event. While ui.open is true, suppress game input and release any relative cursor lock. Clear held gameplay controls on opening and call `ovl_show(&ui, 0)` on focus loss.

Draw after the scene and before presenting the frame.

```c
#include "overlay.h"
static ovl_ui ui;
static float volume = 0.75f;

void draw_menu(ovl_canvas canvas, float width, float height) {
    if (!ovl_begin(&ui, canvas, width, height)) return;
    ovl_panel(&ui, ovl_box(24, 24, 280, 160), "Volume");
    ovl_slider(&ui, 1, ovl_box(44, 84, 240, 18), &volume);
    if (ovl_button(&ui, 2, ovl_box(44, 124, 240, 36), "Resume"))
        ovl_show(&ui, 0);
    ovl_end(&ui);
}
```

Use stable, unique, positive widget IDs. Sliders operate on [0, 1]. The input model handles one left-button click per frame. Layout, clipping, font rendering and restoring renderer state belong to the host. The overlay runs inside applications that integrate it.
