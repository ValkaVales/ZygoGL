#pragma once

// Standard mouse camera control:
//    Drag          — rotate around the viewpoint
//    Ctrl + drag   — pan
//    Wheel         — zoom (10x faster with Ctrl)

#include <zygo/core/types.h>
#include <zygogl/input/i_mouse_handler.h>


namespace zygo {
namespace gl {

class Camera;


class CameraController : public IMouseHandler
{
public:
  // auto_register = true:  automatically subscribes to mouse events in the constructor and unsubscribes in the destructor.
  // 
  // One line in main is enough:
  // gl::CameraController camera_controller( &gl::camera() );
  explicit CameraController( Camera* camera, bool auto_register = true );
  ~CameraController();

  CameraController( CameraController const& ) = delete;
  CameraController& operator=( CameraController const& ) = delete;

  Real rotate_speed = (Real)0.001;
  Real zoom_speed   = (Real)10.0;
  Real pan_speed    = (Real)(1.0 / 1200.0);

  // IMouseHandler:
  void onDown ( int x, int y ) override;
  void onUp   ( int x, int y ) override;
  void onMove ( int x, int y, bool left_button_pressed ) override;
  void onWheel( int x, int y, int direction ) override;

private:
  Camera* camera;

  int  last_x;
  int  last_y;
  bool registered;
};

} // namespace gl
} // namespace zygo
