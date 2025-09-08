#include "Core/OS/DisplayManager.hpp"

namespace MytherraEngine
{
  DisplayManager *DisplayManager::m_instance = nullptr;

  DisplayManager *DisplayManager::GetInstance()
  {
    return m_instance;
  }

  DisplayManager::DisplayManager()
  {
    m_instance = this;
  }

  void DisplayManager::_NotificationCallback(WindowNotification notification, uint8_t windowId)
  {
    switch (notification)
    {
    case NOTIFICATION_WM_WINDOW_CLOSE:
      m_instance->DestroyWindow(windowId);
      break;
    default:
      break;
    }
  }
}