#pragma once

namespace MytherraEngine
{
  class MainLoop
  {
  public:
    MainLoop() {}
    virtual ~MainLoop() {}

    virtual void Initialize();
    virtual void IterationPrepare() {};
    virtual bool PhysicsProcess(double dt);
    virtual void IterationEnd();
    virtual bool Process(double dt);
    virtual void Shutdown();
  };
}