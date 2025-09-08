#pragma once
#include <cstdint>

namespace MytherraEngine
{
  class OS
  {
  protected:
    static OS *m_instance;

    uint8_t m_exitCode = 0;
    uint64_t m_timerFrequency = 0;
    uint64_t m_timerOffset = 0;

  public:
    OS();

    static OS *GetInstance();

    uint8_t GetExitCode() const;
    void SetExitCode(uint8_t exitCode);

    uint64_t GetTimerFrequency() const { return m_timerFrequency; }

    virtual void Alert(const char *message, const char *title) = 0;

    virtual void Print(const char *message, ...) = 0;
    // virtual void PrintError(const char *file, const char *function, int line, const char *err_msg, const char *extra_msg = "", ErrorType type = ERROR_ERR) = 0;
    virtual void PrintErr(const char *message, ...) = 0;

    virtual uint64_t GetCurrentTimeUSec() = 0;
    virtual double GetOsRunningTime() = 0;

    virtual void Initialize() = 0;
    virtual void Run() = 0;
    virtual void Shutdown() = 0;

    enum SystemDir
    {
      SYSTEM_DIR_DESKTOP,
      SYSTEM_DIR_DCIM,
      SYSTEM_DIR_DOCUMENTS,
      SYSTEM_DIR_DOWNLOADS,
      SYSTEM_DIR_MOVIES,
      SYSTEM_DIR_MUSIC,
      SYSTEM_DIR_PICTURES,
      SYSTEM_DIR_RINGTONES,
    };
  };
}