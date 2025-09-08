#pragma once

#include <cstdint>

namespace MytherraEngine
{
  class DisplayManager
  {
  protected:
    static DisplayManager *m_instance;

  public:
    static DisplayManager *GetInstance();

    const uint8_t INVALID_WINDOW_ID = -1;

    enum WindowNotification
    {
      NOTIFICATION_WM_WINDOW_CLOSE,
      NOTIFICATION_WM_WINDOW_ENTER,
      NOTIFICATION_WM_WINDOW_LEAVE
    };

    static void _NotificationCallback(WindowNotification notification, uint8_t windowId);

    virtual uint8_t CreateWindow(uint16_t x, uint16_t y, uint16_t width, uint16_t height, const char *title) = 0;
    virtual void DestroyWindow(uint8_t windowId) = 0;

    virtual void ProcessEvents() = 0;
    virtual void SwapBuffers() = 0;

    virtual void Shutdown() = 0;

    DisplayManager();
  };
}