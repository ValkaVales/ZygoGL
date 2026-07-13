#pragma once

// Mouse handler interface.


namespace zygo {
namespace gl {

enum class MouseButton
{
  Left,
  Middle,
  Right
};

// Default implementations do nothing, so a handler overrides only what it needs.
// Button states during onMove: left/middle/rightButtonPressed() in mouse.h.
class IMouseHandler
{
public:
  virtual ~IMouseHandler() {}

  virtual void onDown ( int x, int y, MouseButton button ) = 0;
  virtual void onUp   ( int x, int y, MouseButton button ) = 0;
  virtual void onMove ( int x, int y ) = 0; // , bool left_button_pressed
  virtual void onWheel( int x, int y, int direction ) = 0;
};

} // namespace gl
} // namespace zygo
