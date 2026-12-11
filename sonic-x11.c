#include <X11/X.h>
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <X11/extensions/XI2.h>
#include <stdio.h>

typedef unsigned long pixel;

const int ALLOWED_DEPTH = 24; // 24bit RGB (8bit per channel)

Display *dpy;
Window w_root, w;
XEvent ev;
int screen;
XWindowAttributes winfo = {.width = 800, .height = 600};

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

// TODO: maybe the visual info and the shifts should be public
pixel get_color(unsigned char r, unsigned char g, unsigned char b) {
  return 0; // not implemented
}

void draw_scene() {}

int main() {
  dpy = XOpenDisplay(NULL);
  screen = DefaultScreen(dpy);

  XVisualInfo visual_info;
  Status found =
      XMatchVisualInfo(dpy, screen, ALLOWED_DEPTH, TrueColor, &visual_info);
  if (!found || visual_info.bits_per_rgb != 8) {
    // TODO: maybe implement a default fallback dialog window
    puts("This game is not implemented for non 24bit-TrueColor screens");
    return 1;
  }

  // Bit shifts of each mask
  struct shifts {
    unsigned int r, g, b;
  };
  struct shifts shifts;
  int i = 0;
  while (i <= visual_info.bits_per_rgb && !(visual_info.red_mask & (1 << i)))
    i++;
  shifts.r = i;
  while (i < visual_info.bits_per_rgb && !(visual_info.green_mask & (1 << i)))
    i++;
  shifts.g = i;
  while (i < visual_info.bits_per_rgb && !(visual_info.blue_mask & (1 << i)))
    i++;
  shifts.b = i;

  // TODO: make background color based on visual info
  // Make a blue/cyan sky color
  XSetWindowAttributes wset_attrs = {
      .background_pixel = BlackPixel(dpy, screen),
      .event_mask = StructureNotifyMask | ResizeRedirectMask | ExposureMask |
                    KeyPressMask};

  // TODO: Make a green pixel based on visual
  XGCValues terrain_values = {.foreground = WhitePixel(dpy, screen)};

  w_root = DefaultRootWindow(dpy);
  w = XCreateWindow(dpy, w_root, 0, 0, winfo.width, winfo.height, 0,
                    ALLOWED_DEPTH, InputOutput, visual_info.visual,
                    CWBackPixel | CWEventMask, &wset_attrs);

  KeySym ks;
  Bool done = False;
  XMapWindow(dpy, w);
  XSync(dpy, 0);
  GC terrain_gc = XCreateGC(dpy, w, GCForeground, &terrain_values);

  while (!done) {
    XNextEvent(dpy, &ev);
    XClearWindow(dpy, w);

    switch (ev.type) {
    case ResizeRequest:
      winfo.width = ev.xresizerequest.width;
      winfo.height = ev.xresizerequest.height;
      break;
    case ConfigureNotify:
      reconfig_window(&ev.xconfigure);
      break;
    case DestroyNotify:
      XCloseDisplay(dpy);
      return 0;
    case MapNotify:
      // TODO: make loading screen
      break;
    case ReparentNotify:
      break;
    case UnmapNotify:
      // TODO: cleanup before window gets destroyed
      puts("Unmap event");
      break;
    case KeyPress:
      ks = XLookupKeysym(&ev.xkey, 0);
      if (ks == XK_q || ks == XK_Escape) {
        done = True;
      }
      break;
    }

    draw_scene();
    XFlush(dpy);
  }

  XDestroyWindow(dpy, w);
  XCloseDisplay(dpy);
  return 0;
}
