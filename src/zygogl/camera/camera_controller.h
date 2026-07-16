#pragma once

// Standard mouse camera control.
//
// D3 mode:
//    LMB drag                  - orbit around the view point
//    Shift + MMB (wheel) drag  - orbit around the view point
//    MMB (wheel) drag          - pan
//    Ctrl + LBM drag           - pan
//    RMB drag (vert.)          - dolly: drag down - zoom out, drag up - zoom in
//    wheel                     - zoom toward the cursor (x5 faster with Ctrl)
//
// D2_CENTERED mode:
//    LMB / MMB drag    - pan (the content follows the cursor)
//    wheel             - zoom toward the cursor
//
// D2_HUD mode: does nothing (the HUD never pans or zooms).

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
  Real zoom_speed   = (Real)2.0;             // wheel, D3: view-distance units per notch (D2_CENTERED uses only the sign)
  Real pan_speed    = (Real)(1.0 / 1200.0);  // D3: scaled by viewDistance()
  Real dolly_speed  = (Real)0.01;            // RMB drag: fraction of viewDistance() per pixel; 0 disables

  // IMouseHandler:
  void onDown ( int x, int y, MouseButton button ) override;
  void onMove ( int x, int y ) override;
  void onWheel( int x, int y, int direction ) override;

private:
  void orbit( int dx, int dy );
  void pan  ( int dx, int dy );
  void dolly( int dy );
};

} // namespace gl
} // namespace zygo
