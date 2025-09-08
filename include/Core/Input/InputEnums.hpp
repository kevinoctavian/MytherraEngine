#pragma once

enum class InputEventType
{
  Invalid = -1,
  Keyboard,
  MouseButton,
  MouseMotion,
  /// @todo: add joystick event type
  /// JoyButton, JoyMotion

  /// @todo: add touch screen event type

  /// @brief Max of Input Event Type
  Max,
};

enum class MouseButton
{
  NONE = 0,
  LEFT,
  RIGHT,
  MIDDLE,
  WHEEL_UP,
  WHEEL_DOWN,
  WHEEL_LEFT,
  WHEEL_RIGHT,
  MB_XBUTTON1, // "XBUTTON1" is a reserved word on Windows.
  MB_XBUTTON2, // "XBUTTON2" is a reserved word on Windows.
};

enum class MouseButtonMask
{
  NONE = 0,
  LEFT = (1 << (int(MouseButton::LEFT) - 1)),
  RIGHT = (1 << (int(MouseButton::RIGHT) - 1)),
  MIDDLE = (1 << (int(MouseButton::MIDDLE) - 1)),
  MB_XBUTTON1 = (1 << (int(MouseButton::MB_XBUTTON1) - 1)),
  MB_XBUTTON2 = (1 << (int(MouseButton::MB_XBUTTON2) - 1)),
};

inline MouseButtonMask mouse_button_to_mask(MouseButton button)
{
  if (button == MouseButton::NONE)
  {
    return MouseButtonMask::NONE;
  }

  return MouseButtonMask(1 << ((int)button - 1));
}

constexpr MouseButtonMask operator|(MouseButtonMask p_a, MouseButtonMask p_b)
{
  return static_cast<MouseButtonMask>(static_cast<int>(p_a) | static_cast<int>(p_b));
}

constexpr MouseButtonMask &operator|=(MouseButtonMask &p_a, MouseButtonMask p_b)
{
  return p_a = p_a | p_b;
}