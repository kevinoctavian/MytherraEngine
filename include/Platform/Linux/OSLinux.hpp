#pragma once

#include "Core/OS/OS.hpp"

namespace MytherraEngine
{
  class OSLinux : public OS
  {
  public:
    OSLinux();
    ~OSLinux();

    void Alert(const char *message, const char *title) override;

    void Print(const char *message, ...) override;
    //  void PrintError(const char *file, const char *function, int line, const char *err_msg, const char *extra_msg = "", ErrorType type = ERROR_ERR) override;
    void PrintErr(const char *message, ...) override;

    uint64_t GetCurrentTimeUSec() override;
    double GetOsRunningTime() override;

    void Initialize() override;
    void Run() override;
    void Shutdown() override;
  };
}