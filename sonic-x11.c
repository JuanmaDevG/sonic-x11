#include <X11/X.h>
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <X11/extensions/XI2.h>
#include <stdio.h>

Display *dpy;
Window w_root, w;
XEvent ev;
int screen;
XWindowAttributes winfo = {.width = 800, .height = 600};

void count_event() {
  static int e = 0;
  e++;
  printf("Event: %i\n", e);
}

void reconfig_window(XConfigureEvent *cfg) {
  winfo.x = cfg->x;
  winfo.y = cfg->y;
  winfo.width = cfg->width;
  winfo.height = cfg->height;
  winfo.border_width = cfg->border_width;
  winfo.override_redirect = cfg->override_redirect;
}

XPoint to_xpoint(float f_x, float f_y) {
  XPoint res = {.x = (winfo.width + (int)(f_x * winfo.width)) / 2,
                .y = (winfo.height + (int)(f_y * winfo.height)) / 2};
  return res;
}

int main() {
  float first_triangle[] = {0.0f, 0.5f, -0.5f, -0.5f, 0.5f, -0.5f};

  dpy = XOpenDisplay(NULL);

  XSetWindowAttributes wset_attrs = {
      .background_pixel = BlackPixel(dpy, screen),
      .event_mask = StructureNotifyMask | ResizeRedirectMask | ExposureMask |
                    KeyPressMask};

  screen = DefaultScreen(dpy);
  w_root = DefaultRootWindow(dpy);
  w = XCreateWindow(dpy, w_root, 0, 0, winfo.width, winfo.height, 0,
                    DefaultDepth(dpy, screen), InputOutput,
                    DefaultVisual(dpy, screen), CWBackPixel | CWEventMask,
                    &wset_attrs);

  KeySym ks;
  Bool done = False;
  XMapWindow(dpy, w);
  XSync(dpy, 0);
  while (!done) {
    XNextEvent(dpy, &ev);
    XClearWindow(dpy, w);
    count_event();

    switch (ev.type) {
    case ResizeRequest:
      puts("Resize request");
      winfo.width = ev.xresizerequest.width;
      winfo.height = ev.xresizerequest.height;
      break;
    case ConfigureNotify:
      puts("Configure event");
      reconfig_window(&ev.xconfigure);
      break;
    case DestroyNotify:
      XCloseDisplay(dpy);
      return 0;
    case MapNotify:
      puts("Map event");
      break;
    case ReparentNotify:
      puts("Reparent event");
      break;
    case UnmapNotify:
      // TODO: use for cleanup before window destroyed
      puts("Unmap event");
      break;
    case KeyPress:
      ks = XLookupKeysym(&ev.xkey, 0);
      if (ks == XK_q || ks == XK_Escape) {
        done = True;
      }
      // TODO: remove later, only for testing
      if (ks == XK_w)
        printf("Width is: %i\n", winfo.width);
      else if (ks == XK_h)
        printf("Height is: %i\n", winfo.height);
      break;
    }
    XFlush(dpy);
  }

  XDestroyWindow(dpy, w);
  XCloseDisplay(dpy);
  return 0;
}
