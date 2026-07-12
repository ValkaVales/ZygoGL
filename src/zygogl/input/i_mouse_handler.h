#pragma once

// Mouse handler interface.


namespace zygo {
namespace gl {

class IMouseHandler
{
public:
  virtual ~IMouseHandler() {}

  virtual void onDown ( int x, int y ) = 0;
  virtual void onUp   ( int x, int y ) = 0;
  virtual void onMove ( int x, int y, bool left_button_pressed ) = 0;
  virtual void onWheel( int x, int y, int direction ) = 0;
};

} // namespace gl
} // namespace zygo
