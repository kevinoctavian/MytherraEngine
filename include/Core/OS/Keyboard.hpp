#pragma once

namespace Mytherra
{

  enum class Key
  {
    None,
    Special = (1 << 22),
    Escape = Special | 0x01,
  };

  enum class KeyModifierMask
  {
    CodeMask = ((1 << 23) - 1),
    ModifierMask = (0x7f << 24),
    CmdOrCtrl = (1 << 24),
    Shift = (1 << 25),
    Alt = (1 << 26),
    Meta = (1 << 27),
    Ctrl = (1 << 28),
    Kpad = (1 << 29),
    GroupSwitch = (1 << 30),
  };

}