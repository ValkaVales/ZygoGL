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

  virtual void onDown ( int /*x*/, int /*y*/, MouseButton /*button*/ ) {}
  virtual void onUp   ( int /*x*/, int /*y*/, MouseButton /*button*/ ) {}
  virtual void onMove ( int /*x*/, int /*y*/ ) {}
  virtual void onWheel( int /*x*/, int /*y*/, int /*direction*/ ) {}
};

} // namespace gl
} // namespace zygo
