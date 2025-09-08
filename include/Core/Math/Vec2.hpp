#pragma once

namespace Mytherra::Math
{
  struct Vec2
  {
    union
    {
      struct
      {
        float x;
        float y;
      };

      struct
      {
        float width;
        float height;
      };

      float data[2];
    };
  };
}