#include <stdlib.h>
#include <stdio.h>

#include <sys/ipc.h>
#include <sys/shm.h>

#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <X11/extensions/XShm.h>

#define WIDTH 800
#define HEIGHT 600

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

  XSelectInput(display, window, ExposureMask | KeyPressMask);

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

  XMapWindow(display, window);

  int running = 1;

  while (running) {
    XEvent event;
    XNextEvent(display, &event);

    if (event.type == Expose) {
      XPutImage(display, window, gc, image, 0, 0, 0, 0, WIDTH, HEIGHT);
    }

    if (event.type == KeyPress) {
      running = 0;
    }
  }

  XDestroyImage(image);
  XFreeGC(display, gc);
  XDestroyWindow(display, window);
  XCloseDisplay(display);

  return 0;
}
