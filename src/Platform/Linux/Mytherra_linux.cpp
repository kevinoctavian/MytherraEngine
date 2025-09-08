#include "Platform/Linux/OSLinux.hpp"
#include "Main/Main.hpp"

using namespace MytherraEngine;

int main(int argc, char **argv)
{
  OSLinux os;

  int err = Main::Setup(argc, argv);
  if (err != 0)
    return err;

  if (Main::Start() == 0)
  {
    os.Run();
  }
  else
  {
    return 1;
  }
  Main::Shutdown();

  return os.GetExitCode();
}