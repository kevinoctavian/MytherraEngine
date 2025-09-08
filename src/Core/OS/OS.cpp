#include "Core/OS/OS.hpp"

namespace MytherraEngine
{
  OS *OS::m_instance = nullptr;

  OS *OS::GetInstance()
  {
    return m_instance;
  }

  OS::OS()
  {
    m_instance = this;
  }

  uint8_t OS::GetExitCode() const
  {
    return m_exitCode;
  }

  void OS::SetExitCode(uint8_t exitCode)
  {
    m_exitCode = exitCode;
  }
}