#pragma once

// Camera: perspective/ortho, orbital control, world scale.

#include <zygo/core/types.h>
#include <zygo/math/vector/vec2.h>
#include <zygo/math/vector/vec3.h>
#include <zygo/math/quaternion/quaternion.h>

namespace zygo {
namespace gl {

class Camera
{
public:
  enum class Mode
  {
    D2_NORMAL,    // pixel ortho projection, (0,0) at the top-left corner, Y down
    D2_CENTERED,  // ortho projection with (0,0) at the screen center
    D3            // perspective
  };

  struct ShiftZoom2D
  {
    Real x_shift;
    Real y_shift;

    Real zoom;

    ShiftZoom2D();
  };

private:
  Mode        mode;
  ShiftZoom2D shift_zoom_2d;

  Real fov;
  Real z_far_clip;

  int screen_width;
  int screen_height;

  Vector3 initial_pos;
  Vector3 initial_view;
  Vector3 initial_up;

  Vector3 pos;
  Vector3 view;
  Vector3 up;

  // World scale.
  // Applied ONCE at the view-matrix level (glScaled in updateCameraPos), so it stays correct for rotated bodies too.
  // GL_NORMALIZE is enabled in gl::init(), so GL fixes the normals.
  Vector3 world_scale;

  Real view_distance;
  Real min_view_distance;
  Real max_view_distance;

  Real zoom_2d_speed_coeff;

public:
  Camera();

  void setInitialVectors( Vector3 const & initial_pos, Vector3 const & initial_view, Vector3 const & initial_up, Real view_distance, Real min_view_distance, Real max_view_distance );
  void setFov( Real fov );

  void setMode( Mode new_mode );
  Mode getMode() const { return mode; }

  void setWorldScale( Real x_scale, Real y_scale, Real z_scale );
  Vector3 const & worldScale() const { return world_scale; }

  ShiftZoom2D shiftZoom2D() const { return shift_zoom_2d; }

  int screenW() const { return screen_width; }
  int screenH() const { return screen_height; }

  int minScreenX() const { return -screen_width  / 2; }
  int maxScreenX() const { return  screen_width  / 2; }
  int minScreenY() const { return -screen_height / 2; }
  int maxScreenY() const { return  screen_height / 2; }

  inline Vector3 const & getPos () const { return pos ; }
  inline Vector3 const & getView() const { return view; }
  inline Vector3 const & getUp  () const { return up  ; }

  Real viewDistance() const { return view_distance; }

  void resetPosition();
  void reshape( int width, int height );

  void setPerspective();
  void setOrthoCentered();
  void setOrthoTopLeft();

  void rotateHorizontal( Real angle, bool left_mouse_button_pressed );
  void rotateVertical  ( Real angle, bool left_mouse_button_pressed );

  // Zoom toward the world point under the given window pixel (GLUT coords, origin top-left).
  // Keeps that point fixed on screen.
  // Falls back to zoom() toward the view point when there is no geometry under the cursor.
  // Requires a frame to have been drawn (reads the depth buffer).
  void zoomToCursor ( int x, int y, Real delta );
  void zoom         ( Real delta );
  
  void moveLeft     ( Real delta );
  void moveRight    ( Real delta );
  void moveUp       ( Real delta );
  void moveDown     ( Real delta );
  void moveForward  ( Real delta );
  void moveBackward ( Real delta );

  // Sets the view matrix (gluLookAt + world scale).
  // Call at the start of every frame in 3D mode.
  void updateCameraPos();

  // Text ortho-projection (for overlays: text, diagrams).
  // Externally, use the ScopedTextOrtho class (see draw/text.h), it guarantees push/pop pairing.
  //bool isTextOrthoPermanent() const { return mode == Mode::D2_NORMAL; }

  void pushTextOrtho(); // save matrices and switch on the text ortho projection.
  void popTextOrtho();  // restore (strictly paired with pushTextOrtho).

private:
  void applyTextOrtho( bool apply_shift_zoom ); // switch on the text ortho projection WITHOUT saving matrices
  void updateScreen();

  bool isMode2D() const;

  // World point under a window pixel via depth read + unproject.
  // Returns false when the pixel shows background (far plane).
  bool worldPointUnderCursor( int x, int y, Vector3 & out ) const;

  Vector3 viewPoint() const { return pos + view * view_distance; }
  void restorePos( Vector3 const & view_point ) { pos = view_point - view * view_distance; }
};

} // namespace gl
} // namespace zygo
