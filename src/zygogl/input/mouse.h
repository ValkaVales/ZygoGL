#pragma once

// Mouse: only broadcasts events to subscribers.
// Camera control lives separately in camera/camera_controller.h.

#include <zygogl/input/i_mouse_handler.h>


namespace zygo {
namespace gl {

// Several subscribers are allowed (for example, CameraController + your own).
// Events are dispatched in the order they are registered.
void addMouseHandler   ( IMouseHandler * handler );
void removeMouseHandler( IMouseHandler * handler );

bool leftButtonPressed  ();
bool middleButtonPressed();
bool rightButtonPressed ();


// Modifiers at the moment of the LAST mouse event (glutGetModifiers is only valid inside callbacks, so we cache them).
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
