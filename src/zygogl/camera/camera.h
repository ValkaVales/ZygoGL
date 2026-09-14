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
    D2_HUD,       // static pixel ortho, (0,0) at the top-left corner, Y down. Debug text, diagrams, HUD. Never pans or zooms.
    D2_CENTERED,  // pixel ortho, (0,0) at the screen center, Y up. 2D worlds and plots; pannable and zoomable with the mouse.
    D3            // perspective; full mouse control (orbit / pan / dolly / zoom)
  };

private:
  Mode        mode;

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

  // World scale (3D only).
  // Applied ONCE at the view-matrix level (glScaled in updateCameraPos), so it stays correct for rotated bodies too.
  // GL_NORMALIZE is enabled in gl::init(), so GL fixes the normals.
  Vector3 world_scale;

  Real view_distance;
  Real min_view_distance;
  Real max_view_distance;

  // D2_CENTERED view state: the world point at the screen center and the zoom
  // (world units per pixel: 1 = pixel-perfect, bigger = zoomed out).
  // Identity by default, so an untouched D2_CENTERED behaves like a plain centered ortho.
  // Changed only while D2_CENTERED is the current mode (pan2D / zoomToCursor / zoom guard it).
  Vector2 view_2d_center;
  Real    view_2d_zoom;

public:
  Camera();

  void setInitialVectors( Vector3 const & initial_pos, Vector3 const & initial_view, Vector3 const & initial_up, Real view_distance, Real min_view_distance, Real max_view_distance );
  void setFov( Real fov );

  void setMode( Mode new_mode );
  Mode getMode() const { return mode; }

  void setWorldScale( Real x_scale, Real y_scale, Real z_scale );
  Vector3 const & worldScale() const { return world_scale; }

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

  // The point the camera orbits around (D3).
  Vector3 viewPoint() const;
  void setViewPoint( Vector3 const& view_point );

  // D2_CENTERED view state.
  Vector2 const & center2D() const { return view_2d_center; }
  Real            zoom2D  () const { return view_2d_zoom  ; }

  // Program the D2_CENTERED view directly (e.g. to frame a plot).
  // Takes effect immediately if D2_CENTERED is the current mode, otherwise on the next switch to it.
  void set2DView( Vector2 const & center, Real zoom );

  // Window pixel (GLUT coords, origin top-left) -> world point of the current 2D mode.
  // D2_HUD: identity (world == screen). D2_CENTERED: applies center and zoom, Y up.
  // Do not call in D3 mode (asserts; use depth-based picking there).
  Vector2 screenToWorld2D( int x, int y ) const;

  void resetPosition();
  void reshape( int width, int height );

  // Mouse control.
  // D3: orbit around the view point. D2 modes: do nothing.
  void rotateHorizontal( Real angle );
  void rotateVertical  ( Real angle );

  // Pan of the 2D world by a mouse drag in pixels.
  // D2_CENTERED only (D2_HUD and D3 do nothing); the content follows the cursor.
  void pan2D( int dx, int dy );

  // Zoom toward the point under the given window pixel (GLUT coords, origin top-left),
  // keeping that point fixed on screen. delta > 0 zooms out.
  // D3: via the depth buffer (requires a frame to have been drawn); falls back to zoom()
  //     when there is no geometry under the cursor.
  // D2_CENTERED: analytic. D2_HUD: does nothing.
  void zoomToCursor( int x, int y, Real delta );

  // Zoom toward the screen center. delta > 0 zooms out. D2_HUD does nothing.
  void zoom         ( Real delta );
  
  // Movement along the view basis. D3 only (2D modes do nothing); pan the 2D world with pan2D().
  void moveLeft     ( Real delta );
  void moveRight    ( Real delta );
  void moveUp       ( Real delta );
  void moveDown     ( Real delta );
  void moveForward  ( Real delta );
  void moveBackward ( Real delta );

  // Sets the view matrix (gluLookAt + world scale).
  // Call at the start of every frame in 3D mode. In 2D modes, does nothing.
  void updateCameraPos();

  // Re-applies the projection of the current mode.
  // Called automatically from setMode/reshape/pan/zoom; call manually after resetPosition() at runtime.
  void updateScreen();

  // Screen ortho projection: pixels, (0,0) at the top-left, Y down.
  // Permanent in D2_HUD mode; for temporary overlays (text, diagrams, HUD over other modes)
  // use the ScopedHUD class (see core/state.h), it guarantees push/pop pairing.
  void pushScreenOrtho(); // save matrices and switch on the screen ortho projection.
  void popScreenOrtho();  // restore (strictly paired with pushScreenOrtho).

private:
  void setPerspective();
  void setOrthoCentered();
  void applyScreenOrtho(); // switch on the screen ortho projection WITHOUT saving matrices

  inline bool isMode2D() const { return mode == Mode::D2_HUD || mode == Mode::D2_CENTERED; }

  // World point under a window pixel via depth read + unproject (D3).
  // Returns false when the pixel shows background (far plane).
  //bool worldPointUnderCursor( int x, int y, Vector3 & out ) const;

  // Unit world-space ray through a window pixel (D3).
  Vector3 cursorRayDirection( int x, int y ) const;

  //
  void restorePos( Vector3 const& view_point );
};

} // namespace gl
} // namespace zygo
