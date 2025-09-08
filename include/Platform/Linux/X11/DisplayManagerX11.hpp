#pragma once

#include <X11/Xlib.h>

#include "GLManagerX11.hpp"
#include "Core/OS/DisplayManager.hpp"

namespace MytherraEngine
{
  class DisplayManagerX11 : public DisplayManager
  {
  private:
    Display *m_display;
    Screen *m_screen;
    int m_screenId;

    GLManagerX11 *m_glManager;
    struct WindowData
    {
      uint8_t id;
      Window window;
      XSetWindowAttributes windowAttributes;
      Atom wmDeleteMessage;
      uint16_t x, y, width, height;
    };
    WindowData *m_window;

  public:
    DisplayManagerX11();
    ~DisplayManagerX11();

    Display *GetDisplay() const { return m_display; }
    Screen *GetScreen() const { return m_screen; }
    int GetScreenId() const { return m_screenId; }

    uint8_t CreateWindow(uint16_t x, uint16_t y, uint16_t width, uint16_t height, const char *title) override;
    void DestroyWindow(uint8_t windowId) override;

    void ProcessEvents() override;
    void SwapBuffers() override;

    void Shutdown() override;
  };
}