#pragma once

// Standard mouse camera control:
//    LMB drag          - orbit around the view point
//    MMB (wheel) drag  - pan
//    Ctrl + any drag   - pan (legacy binding, kept)
//    RMB drag (vert.)  - dolly: drag down - zoom out, drag up - zoom in
//    wheel             - zoom (x10 faster with Ctrl)

#include <zygo/core/types.h>
#include <zygogl/input/i_mouse_handler.h>


namespace zygo {
namespace gl {

class Camera;


class CameraController : public IMouseHandler
{
private:
  Camera* camera;

  int  last_x;
  int  last_y;
  bool registered;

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
  Real zoom_speed   = (Real)2.0;             // wheel: view-distance units per notch
  Real pan_speed    = (Real)(1.0 / 1200.0);  // scaled by viewDistance()
  Real dolly_speed  = (Real)0.01;            // RMB drag: fraction of viewDistance() per pixel; 0 disables

  // IMouseHandler:
  void onDown ( int x, int y, MouseButton button ) override;
  void onUp   ( int x, int y, MouseButton button ) override;
  void onMove ( int x, int y ) override; // , bool left_button_pressed
  void onWheel( int x, int y, int direction ) override;

private:
  void orbit( int dx, int dy );
  void pan  ( int dx, int dy );
  void dolly( int dy );
};

} // namespace gl
} // namespace zygo
