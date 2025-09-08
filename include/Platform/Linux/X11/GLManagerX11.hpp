#pragma once

#include <X11/Xlib.h>
#include <X11/Xutil.h>

#include <glad/glx.h>
#include <glad/gl.h>

// #include <glad/glx.h>

namespace MytherraEngine
{
  class GLManagerX11
  {
  private:
    struct GLWindow
    {
      uint8_t id;

      Window win;
      GLXContext ctx;
    };

    Display *m_display = nullptr;
    int m_screenId = 0;
    GLXFBConfig m_fbConfig = nullptr;
    XVisualInfo *m_visualInfo = nullptr;
    GLWindow *m_activeWindow = nullptr;
    bool m_vsyncEnabled = true;

  private:
    int CreateContext(GLWindow &win);

  public:
    GLManagerX11();
    ~GLManagerX11();

    XVisualInfo *GetVisualInfo();

    uint8_t CreateWindow(Window win);
    void DestroyWindow(uint8_t winId);

    void SetActiveWindow(uint8_t winId);
    void ReleaseActiveWindow();

    bool IsVsyncEnabled() const;
    void SetVsyncEnabled(bool enabled);

    int Initalize();
    void Shutdown();
    void SwapBuffers();

    void ResizeViewport(uint16_t width, uint16_t height) const;
  };
}