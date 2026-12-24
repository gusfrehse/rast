#include <stdlib.h>
#include <stdio.h>
#include <math.h>

#include <sys/ipc.h>
#include <sys/shm.h>

#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <X11/extensions/XShm.h>

#include "obj.h"

#define WIDTH 800
#define HEIGHT 600

static inline int max(int a, int b) {
  return (a > b) ? a : b;
}
static inline int min(int a, int b) {
  return (a < b) ? a : b;
}

struct image {
  int w;
  int h;
  void* data;
};

void line(XImage* img, int x0, int y0, int x1, int y1, unsigned long color) {
  if (x0 < 0 || y0 < 0 || x1 < 0 || y1 < 0 || x0 >= img->width ||
      y0 >= img->height || x1 >= img->width || y1 >= img->height)
    return;

  float mx_f = (x1 + x0) / 2.0;
  float my_f = (y1 + y0) / 2.0;
  int mx = round(mx_f);
  int my = round(my_f);
  printf(
      "x0: %d, y0: %d, x1: %d, y1: %d, mx: %d %3.4f, my: %d %3.4f\n",
      x0,
      y0,
      x1,
      y1,
      mx,
      mx_f,
      my,
      my_f
  );

  // img->data[mx + my * img->bytes_per_line] = color;
  XPutPixel(img, mx, my, color);
  XPutPixel(img, mx, my, color);

  if (max(abs(x0 - x1), abs(y0 - y1)) <= 1) {
    printf("finished line\n");
    return;
  }

  line(img, x0, y0, mx, my, color);
  line(img, mx, my, x1, y1, color);
}

int main(void) {
  Display* display = XOpenDisplay(NULL);
  if (!display) return 1;

  int screen = DefaultScreen(display);

  Window window = XCreateSimpleWindow(
      display,
      RootWindow(display, screen),
      100,
      100,
      WIDTH,
      HEIGHT,
      0,
      BlackPixel(display, screen),
      BlackPixel(display, screen)
  );

  XSelectInput(
      display,
      window,
      ExposureMask | KeyPressMask | ButtonPressMask | ButtonReleaseMask |
          PointerMotionMask
  );

  XStoreName(display, window, "rast");

  GC gc = XCreateGC(display, window, 0, NULL);

  XImage* image = XCreateImage(
      display,
      DefaultVisual(display, screen),
      DefaultDepth(display, screen),
      ZPixmap,
      0,
      NULL,
      WIDTH,
      HEIGHT,
      32,
      0
  );

  printf("width: %d\n", image->width);
  printf("height: %d\n", image->height);
  printf("depth: %d\n", image->depth);
  printf("bpp: %d\n", image->bits_per_pixel);
  printf("stride: %d bytes\n", image->bytes_per_line);

  printf("masks:\n");
  printf("\tR: %08lx\n", image->red_mask);
  printf("\tG: %08lx\n", image->green_mask);
  printf("\tB: %08lx\n", image->blue_mask);

  image->data = calloc(image->bytes_per_line, HEIGHT);

  // Example: fill the framebuffer
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      unsigned long pixel = (x * 255 / WIDTH) << 16 | (y * 255 / HEIGHT) << 8;

      XPutPixel(image, x, y, pixel);
    }
  }

  line(image, 30, 30, 40, 30, 0x00ffffff);
  line(image, 30, 30, 30, 40, 0x00ffffff);
  line(image, 30, 30, 40, 40, 0x00ffffff);
  line(image, 30, 30, 50, 40, 0x00ffffff);
  line(image, 30, 30, 47, 67, 0x00ffffff);

  XMapWindow(display, window);

  int running = 1;
  int selected = 0;
  int xsel = -1;
  int ysel = -1;

  while (running) {
    while (XPending(display)) {
      XEvent event;
      XNextEvent(display, &event);

      if (event.type == KeyPress) {
        running = 0;
      }

      if (event.type == ButtonPress) {
        xsel = event.xbutton.x;
        ysel = event.xbutton.y;
        selected = 1;
      }

      if (event.type == ButtonRelease) {
        selected = 0;
      }

      if (event.type == MotionNotify) {
        if (selected) {
          line(image, event.xbutton.x, event.xbutton.y, xsel, ysel, 0x00dd4422);
          xsel = event.xbutton.x;
          ysel = event.xbutton.y;
        }
      }
    }

    XPutImage(display, window, gc, image, 0, 0, 0, 0, WIDTH, HEIGHT);
  }

  XDestroyImage(image);
  XFreeGC(display, gc);
  XDestroyWindow(display, window);
  XCloseDisplay(display);

  return 0;
}
