#include <zygogl/camera/camera_controller.h>
#include <zygogl/camera/camera.h>
#include <zygogl/input/mouse.h>


namespace zygo {
namespace gl {

CameraController::CameraController( Camera * camera, bool auto_register )
  : camera     ( camera )
  , last_x     ( 0 )
  , last_y     ( 0 )
  , registered ( auto_register )
{
  if ( auto_register )
    addMouseHandler( this );
}

CameraController::~CameraController()
{
  if ( registered )
    removeMouseHandler( this );
}

void CameraController::onDown( int x, int y )
{
  last_x = x;
  last_y = y;
}

void CameraController::onUp( int /*x*/, int /*y*/ )
{
}

void CameraController::onMove( int x, int y, bool left_button_pressed )
{
  int dx = x - last_x;
  int dy = y - last_y;

  last_x = x;
  last_y = y;

  if ( ctrlActive() )
  {
    // Panning: Speed ​​is tied to the distance to the point of view, so that the scene "follows the cursor" at any zoom level.
    Real k = camera->viewDistance() * pan_speed;

    camera->moveLeft( dx * k );
    camera->moveUp  ( dy * k );
  } else
  {
    camera->rotateHorizontal( -rotate_speed * dx, left_button_pressed );
    camera->rotateVertical  (  rotate_speed * dy, left_button_pressed );
  }

  camera->updateCameraPos();
}

void CameraController::onWheel( int /*x*/, int /*y*/, int direction )
{
  Real speed = zoom_speed;

  if ( ctrlActive() )
    speed *= (Real)10.0;

  camera->zoom( direction > 0 ? -speed : speed );
  camera->updateCameraPos();
}

} // namespace gl
} // namespace zygo
