#include "Platform/Linux/OSLinux.hpp"

#include <cstdarg>

#if _POSIX_C_SOURCE >= 199309L
#include <time.h>
#else
#include <sys/time.h>
#endif

#include <cstdio>

#include "Main/Main.hpp"
#include "Platform/Linux/X11/DisplayManagerX11.hpp"

using namespace MytherraEngine;

static DisplayManager *displayManager = nullptr;

OSLinux::OSLinux()
{
  /// @todo Create choose between X11 or wayland depent's user system
  displayManager = new DisplayManagerX11();
}

OSLinux::~OSLinux()
{
}

void OSLinux::Alert(const char *message, const char *title)
{
  OS::GetInstance()->PrintErr("ALERT: %s - %s\n", title, message);
}

void OSLinux::Print(const char *message, ...)
{
  va_list args;
  va_start(args, message);
  vprintf(message, args);
  va_end(args);
}

void OSLinux::PrintErr(const char *message, ...)
{
  va_list args;
  va_start(args, message);
  vprintf(message, args);
  va_end(args);
}

uint64_t OSLinux::GetCurrentTimeUSec()
{
  timespec t;
  clock_gettime(CLOCK_MONOTONIC, &t);
  return (uint64_t)(t.tv_nsec / 1000) + t.tv_sec * 1000000;
}

double OSLinux::GetOsRunningTime()
{
  return (double)(GetCurrentTimeUSec() - m_timerOffset) / 1000000.0;
}

void OSLinux::Initialize()
{
  timespec t;
  clock_gettime(CLOCK_MONOTONIC, &t);
  m_timerFrequency = t.tv_nsec * 1000000000;
  m_timerOffset = GetCurrentTimeUSec();
}

void OSLinux::Run()
{
  while (1)
  {
    displayManager->ProcessEvents();
    if (Main::Iteration())
      break;
  }
}

void OSLinux::Shutdown()
{
  displayManager->Shutdown();
}