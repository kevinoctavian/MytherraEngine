#pragma once

namespace MytherraEngine
{
  class Main
  {
  public:
    static void SetShouldClose(bool value);

    static int Setup(int argc, char **argv);
    static int Start();

    static bool Iteration();
    static void Shutdown();
  };
}