#include "Platform/Linux/X11/DisplayManagerX11.hpp"

#include "Core/OS/OS.hpp"
#include "Main/Main.hpp"
#include <X11/Xlib.h>
#include <X11/Xutil.h>

using namespace MytherraEngine;

DisplayManagerX11::DisplayManagerX11() : m_display(nullptr), m_screen(nullptr), m_screenId(-1), m_glManager(nullptr), m_window(nullptr)
{
  m_display = XOpenDisplay(nullptr);
  if (m_display == nullptr)
  {
    OS::GetInstance()->PrintErr("Failed to open X display\n");
    return;
  }

  m_screen = DefaultScreenOfDisplay(m_display);
  m_screenId = DefaultScreen(m_display);

  m_glManager = new GLManagerX11;

  CreateWindow(0, 0, 100, 100, "MytherraEngine Window");
  if (m_glManager->Initalize() < 0)
  {
    OS::GetInstance()->PrintErr("Failed to initialize GLManagerX11\n");
    return;
  }
}

DisplayManagerX11::~DisplayManagerX11()
{
  delete m_glManager;
  m_glManager = nullptr;
}

uint8_t DisplayManagerX11::CreateWindow(uint16_t x, uint16_t y, uint16_t width, uint16_t height, const char *title)
{
  XVisualInfo *visual = nullptr;
  if (m_glManager)
  {
    visual = m_glManager->GetVisualInfo();
  }

  int eventMask = KeyPressMask | KeyReleaseMask | KeymapStateMask |
                  ButtonPressMask | ButtonReleaseMask | PointerMotionMask |
                  EnterWindowMask | LeaveWindowMask | ExposureMask | StructureNotifyMask;

  int valueMask = CWBackPixel | CWColormap | CWBorderPixel | CWEventMask;

  XSetWindowAttributes windowAttr;
  windowAttr.border_pixel = BlackPixel(m_display, m_screenId);
  windowAttr.background_pixel = WhitePixel(m_display, m_screenId);
  windowAttr.override_redirect = true;
  windowAttr.colormap = XCreateColormap(m_display, RootWindow(m_display, m_screenId), visual->visual, AllocNone);
  windowAttr.event_mask = eventMask;

  Window win = XCreateWindow(
      m_display,
      RootWindow(m_display, m_screenId),
      x, y, width, height,
      0,
      visual->depth,
      InputOutput,
      visual->visual,
      valueMask,
      &windowAttr);

  WindowData *newWindow = new WindowData;
  newWindow->x = x;
  newWindow->y = y;
  newWindow->width = width;
  newWindow->height = height;
  newWindow->windowAttributes = windowAttr;

  Atom wmDeleteMessage = XInternAtom(m_display, "WM_DELETE_WINDOW", true);
  XSetWMProtocols(m_display, win, &wmDeleteMessage, 1);
  newWindow->wmDeleteMessage = wmDeleteMessage;

  XStoreName(m_display, win, title);

  XClearWindow(m_display, win);
  XMapRaised(m_display, win);
  newWindow->window = win;

  if (m_glManager)
  {
    uint8_t id = m_glManager->CreateWindow(newWindow->window);
    if (id == (uint8_t)-1)
    {
      delete m_glManager;
      m_glManager = nullptr;
      return -1;
    }
    newWindow->id = id;
  }

  m_window = newWindow;
  return m_window->id;
}

void DisplayManagerX11::DestroyWindow(uint8_t windowId)
{
  if (!m_window)
    return;

  if (m_window->id == windowId)
  {
    if (m_glManager)
    {
      m_glManager->DestroyWindow(windowId);
    }
    XFreeColormap(m_display, m_window->windowAttributes.colormap);
    XDestroyWindow(m_display, m_window->window);
    delete m_window;
    m_window = nullptr;
  }
}

void DisplayManagerX11::ProcessEvents()
{
  if (!m_display)
    return;

  XEvent event;
  while (XPending(m_display))
  {
    XNextEvent(m_display, &event);

    switch (event.type)
    {
    case ConfigureNotify:
    {
      XConfigureEvent configureEvent = event.xconfigure;

      m_window->x = configureEvent.x;
      m_window->y = configureEvent.y;
      m_window->width = configureEvent.width;
      m_window->height = configureEvent.height;
      /// @todo notify resize custom event
      break;
    }
    case Expose:
    {
      XExposeEvent exposeEvent = event.xexpose;
      if (m_glManager)
      {
        m_glManager->ResizeViewport(exposeEvent.width, exposeEvent.height);
      }
      break;
    }
    case ClientMessage:
    {
      if (event.xclient.data.l[0] == m_window->wmDeleteMessage)
      {
        // @TODO: Notify callback say if window is closed
        OS::GetInstance()->SetExitCode(0);
        Main::SetShouldClose(true);
      }
    }
    break;
    case DestroyNotify:
    {
      // @TODO: Notify callback say if window is closed
      OS::GetInstance()->SetExitCode(0);
      Main::SetShouldClose(true);
    }
    break;

    // Keyboard event handler
    case KeyPress:
      break;
    case KeyRelease:
      break;
    case KeymapNotify:
      break;

    // mouse/trackpad event hander
    case MotionNotify:
      break;
    case ButtonPress:
      break;
    case ButtonRelease:
      break;
    }
  }
}

void DisplayManagerX11::SwapBuffers()
{
  if (m_glManager)
  {
    m_glManager->SwapBuffers();
  }
}

void DisplayManagerX11::Shutdown()
{
  if (m_window)
    DestroyWindow(m_window->id);

  if (m_glManager)
    m_glManager->Shutdown();

  if (m_display)
    XCloseDisplay(m_display);
}
