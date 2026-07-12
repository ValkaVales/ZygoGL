#pragma once

// Mouse: only broadcasts events to subscribers.
// Camera control is separate, in camera/camera_controller.h.

#include <zygogl/input/i_mouse_handler.h>


namespace zygo {
namespace gl {

// There can be multiple subscribers (for example, CameraController + its own).
// Events are sent in the order they are registered.
void addMouseHandler   ( IMouseHandler * handler );
void removeMouseHandler( IMouseHandler * handler );

bool leftButtonPressed();


// Modifiers at the time of the LAST mouse event (glutGetModifiers can only be called inside callbacks, so we cache them).
bool ctrlActive ();
bool shiftActive();
bool altActive  ();


namespace detail
{
  // Called from gl::init(), no need to call it manually.
  void installMouseCallbacks();
}

} // namespace gl
} // namespace zygo
