#include "Platform/Linux/X11/GLManagerX11.hpp"

#include "Core/OS/OS.hpp"
#include "Platform/Linux/X11/DisplayManagerX11.hpp"

#include <stdexcept>

typedef void (*PFNGLXSWAPINTERVALEXT)(Display *, GLXDrawable, int);

PFNGLXSWAPINTERVALEXT mytherra_glxSwapIntervalEXT = nullptr;
GLXContext mytherra_glxCreateContext = nullptr;

using namespace MytherraEngine;

int GLManagerX11::CreateContext(GLWindow &win)
{
  int contextAttr[] = {
      GLX_CONTEXT_MAJOR_VERSION_ARB, 3,
      GLX_CONTEXT_MINOR_VERSION_ARB, 3,
      GLX_CONTEXT_PROFILE_MASK_ARB, GLX_CONTEXT_CORE_PROFILE_BIT_ARB,
      None};

  GLXContext context = glXCreateContextAttribsARB(m_display, m_fbConfig, 0, True, contextAttr);
  if (!context)
  {
    OS::GetInstance()->PrintErr("GLX: failed to Create new Context");
    return -1;
  }
  win.ctx = context;

  glXMakeCurrent(m_display, win.win, context);

  return 0;
}

GLManagerX11::GLManagerX11() : m_vsyncEnabled(false)
{
  DisplayManagerX11 *ds = static_cast<DisplayManagerX11 *>(DisplayManagerX11::GetInstance());
  if (!ds)
  {
    throw std::runtime_error("Display manager is null");
  }
  m_display = ds->GetDisplay();
  m_screenId = ds->GetScreenId();

  int glxVersion = gladLoaderLoadGLX(m_display, m_screenId);
  if (!glxVersion)
  {
    OS::GetInstance()->PrintErr("GLX: gladLoadGLX failid to load!\n");
    OS::GetInstance()->SetExitCode(-1);
    return;
  }

  OS::GetInstance()->Print("Mytherra: Loaded GLX %d.%d\n", GLAD_VERSION_MAJOR(glxVersion), GLAD_VERSION_MINOR(glxVersion));
}

GLManagerX11::~GLManagerX11()
{
}

XVisualInfo *GLManagerX11::GetVisualInfo()
{
  if (m_visualInfo)
    return m_visualInfo;

  int glxAttr[] = {
      GLX_X_RENDERABLE, true,
      GLX_DRAWABLE_TYPE, GLX_WINDOW_BIT,
      GLX_RENDER_TYPE, GLX_RGBA_BIT,
      GLX_X_VISUAL_TYPE, GLX_TRUE_COLOR,
      GLX_RED_SIZE, 8,
      GLX_GREEN_SIZE, 8,
      GLX_BLUE_SIZE, 8,
      GLX_ALPHA_SIZE, 8,
      GLX_DEPTH_SIZE, 24,
      GLX_STENCIL_SIZE, 8,
      GLX_DOUBLEBUFFER, true,
      0};

  int fbCount = 0;
  GLXFBConfig *fbConfigs = glXChooseFBConfig(m_display, m_screenId, glxAttr, &fbCount);
  if (!fbConfigs)
  {
    OS::GetInstance()->PrintErr("Could not retrive a GLX framebuffer config.");
    return nullptr;
  }

  int bestFbConfig = -1, worstFbConfig = -1,
      bestSampleCount = -1, worstSampleCount = -1;
  for (int i = 0; i < fbCount; i++)
  {
    XVisualInfo *vi = glXGetVisualFromFBConfig(m_display, fbConfigs[i]);
    if (vi)
    {
      int sampleBuffer, samples;
      glXGetFBConfigAttrib(m_display, fbConfigs[i], GLX_SAMPLE_BUFFERS, &sampleBuffer);
      glXGetFBConfigAttrib(m_display, fbConfigs[i], GLX_SAMPLES, &samples);

      if (bestFbConfig < 0 || (sampleBuffer && samples > bestFbConfig))
      {
        bestFbConfig = i;
        bestSampleCount = samples;
      }

      if (worstFbConfig < 0 || !sampleBuffer || samples < worstSampleCount)
      {
        worstFbConfig = i;
      }
      worstSampleCount = samples;
    }
    XFree(vi);
  }

  GLXFBConfig bestFbc = fbConfigs[bestFbConfig];
  XFree(fbConfigs);

  XVisualInfo *visual = glXGetVisualFromFBConfig(m_display, bestFbc);
  if (!visual)
  {
    OS::GetInstance()->PrintErr("X11: Could not get the correct visual info for the window.");
    XCloseDisplay(m_display);
    return nullptr;
  }

  if (m_screenId != visual->screen)
  {
    OS::GetInstance()->PrintErr("Screen_id (%i) does not match that of viual->screen (%i)", m_screenId, visual->screen);
    XCloseDisplay(m_display);
    return nullptr;
  }

  m_fbConfig = bestFbc;
  m_visualInfo = visual;
  return visual;
}

uint8_t GLManagerX11::CreateWindow(Window win)
{
  GLWindow *window = new GLWindow;
  window->id = 0;
  window->win = win;

  int err = CreateContext(*window);
  if (err < 0)
  {
    return -1;
  }

  m_activeWindow = window;
  return m_activeWindow->id;
}

void GLManagerX11::DestroyWindow(uint8_t winId)
{
  if (!m_activeWindow)
    return;

  if (m_activeWindow->id == winId)
  {
    glXMakeCurrent(m_display, 0, 0);
    glXDestroyContext(m_display, m_activeWindow->ctx);
    delete m_activeWindow;
    m_activeWindow = nullptr;
  }
}

void GLManagerX11::SetActiveWindow(uint8_t winId)
{
  if (winId == (uint8_t)-1)
    return;

  GLWindow *win = m_activeWindow;

  if (!glXMakeCurrent(m_display, win->win, win->ctx))
  {
    OS::GetInstance()->PrintErr("Could not make the new Window glx context current.");
    return;
  }
}

void GLManagerX11::ReleaseActiveWindow()
{
  if (!m_activeWindow)
    return;

  DestroyWindow(m_activeWindow->win);
}

bool GLManagerX11::IsVsyncEnabled() const
{
  return m_vsyncEnabled;
}

void GLManagerX11::SetVsyncEnabled(bool enabled)
{
  m_vsyncEnabled = enabled;
  GLXDrawable drawable = glXGetCurrentDrawable();
  if (drawable)
  {
    glXSwapIntervalEXT(m_display, drawable, static_cast<int>(m_vsyncEnabled));
  }
}

int GLManagerX11::Initalize()
{
  if (!gladLoadGL((GLADloadfunc)glXGetProcAddressARB))
  {
    OS::GetInstance()->PrintErr("Failed to initialize OpenGL\n");
    return -1;
  }
  return 0;
}

void GLManagerX11::Shutdown()
{
  ReleaseActiveWindow();
  XFree(m_visualInfo);
  m_visualInfo = nullptr;
}

void GLManagerX11::SwapBuffers()
{
  if (m_activeWindow)
    glXSwapBuffers(m_display, m_activeWindow->win);
}

void GLManagerX11::ResizeViewport(uint16_t width, uint16_t height) const
{
  if (!m_activeWindow || height == 0)
    return;

  glViewport(0, 0, static_cast<GLsizei>(width), static_cast<GLsizei>(height));
}