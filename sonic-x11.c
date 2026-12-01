#include <X11/X.h>
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <X11/extensions/XI2.h>
#include <stdio.h>

Display* dpy;
Window w_root, w;
XEvent ev;
int screen;
XWindowAttributes w_attr = {.width = 800, .height = 600};

XPoint to_xpoint(float f_x, float f_y) {
  XPoint res = {.x = (w_attr.width + (int)(f_x * w_attr.width)) / 2,
                .y = (w_attr.height + (int)(f_y * w_attr.height)) / 2};
  return res;
}

void count_event() {
  static int e = 0;
  e++;
  printf("Event: %i\n", e);
}

int main() {
  float first_triangle[] = {0.0f, 0.5f, -0.5f, -0.5f, 0.5f, -0.5f};

  dpy = XOpenDisplay(NULL);

  XSetWindowAttributes w_attr_set = {
      .background_pixel = BlackPixel(dpy, screen),
      .event_mask = StructureNotifyMask | ResizeRedirectMask | ExposureMask |
                    KeyPressMask};

  screen = DefaultScreen(dpy);
  w_root = DefaultRootWindow(dpy);
  w = XCreateWindow(dpy, w_root, 0, 0, 800, 600, 0, DefaultDepth(dpy, screen),
                    InputOutput, DefaultVisual(dpy, screen),
                    CWBackPixel | CWEventMask, &w_attr_set);

  KeySym ks;
  unsigned char done = 0;
  XMapWindow(dpy, w);
  XSync(dpy, 0);
  while (!done) {
    XNextEvent(dpy, &ev);
    XClearWindow(dpy, w);
    count_event();

    switch (ev.type) {
      case KeyPress:
        ks = XLookupKeysym(&ev.xkey, 0);
        if (ks == XK_Q || ks == XK_Escape) {
          done = 1;
        }
        break;
    }
    XFlush(dpy);
  }

  XClearWindow(dpy, w);
  XCloseDisplay(dpy);
  return 0;
}
