#include <zygo/core/assert.h>
#include <zygogl/core/state.h>
#include <zygogl/core/window.h>
#include <zygogl/core/glut_include.h>


namespace zygo {
namespace gl {

namespace
{
  bool g_light_enabled    = false;
  int  g_screen_ortho_depth  = 0;
}


// ------------------------------------------------------------------------------------ Color
void setColor( uint rgb )
{
  GLdouble r = ((rgb >> 16) & 0xff) / 255.0;
  GLdouble g = ((rgb >>  8) & 0xff) / 255.0;
  GLdouble b = ( rgb        & 0xff) / 255.0;

  glColor3d( r, g, b );

  GLfloat mat_color[] = { (GLfloat)r, (GLfloat)g, (GLfloat)b, 1.0f };
  glMaterialfv( GL_FRONT, GL_DIFFUSE, mat_color );
}


// ------------------------------------------------------------------------------------ Lighting
void enableLighting()
{
  g_light_enabled = true;

  glShadeModel( GL_SMOOTH );

  // glLightfv reads 4 components (RGBA) - the alpha must be present.
  GLfloat ambient[]        = { 0.1f, 0.1f, 0.1f, 1.0f };
  GLfloat diffuse[]        = { 1.0f, 1.0f, 1.0f, 1.0f };
  GLfloat light_position[] = { 1.0f, 0.0f, 1.0f, 0.0f };

  glLightfv( GL_LIGHT0, GL_POSITION, light_position );
  glLightfv( GL_LIGHT0, GL_AMBIENT,  ambient );
  glLightfv( GL_LIGHT0, GL_DIFFUSE,  diffuse );

  glEnable( GL_LIGHTING );
  glEnable( GL_LIGHT0 );
}

void setLightDirection( Vector3 const & world_dir )
{
  // w = 0 makes it directional; GL wants the direction TOWARDS the light, hence the minus.
  GLfloat light_position[] =
  {
      (GLfloat)-world_dir.x
    , (GLfloat)-world_dir.y
    , (GLfloat)-world_dir.z
    , 0.0f
  };

  glLightfv( GL_LIGHT0, GL_POSITION, light_position );
}

void disableLighting()
{
  g_light_enabled = false;
  glDisable( GL_LIGHTING );
}

bool isLightingEnabled()
{
  return g_light_enabled;
}


// ------------------------------------------------------------------------------------ setScale
void setScale( Real x_scale, Real y_scale, Real z_scale )
{
  camera().setWorldScale( x_scale, y_scale, z_scale );
}


// ------------------------------------------------------------------------------------ ScopedNoLighting
ScopedNoLighting::ScopedNoLighting()
  : lighting_was_enabled   ( false )
{
  lighting_was_enabled =
    glIsEnabled( GL_LIGHTING ) == GL_TRUE;

  glDisable( GL_LIGHTING );
}

ScopedNoLighting::~ScopedNoLighting()
{
  if ( lighting_was_enabled )
    glEnable( GL_LIGHTING );
  else
    glDisable( GL_LIGHTING );
}


// ------------------------------------------------------------------------------------ ScopedNoDepth
ScopedNoDepth::ScopedNoDepth()
  : depth_test_was_enabled ( false )
  , depth_write_was_enabled( false )
{
  depth_test_was_enabled =
    glIsEnabled( GL_DEPTH_TEST ) == GL_TRUE;

  GLboolean depth_write = GL_TRUE;
  glGetBooleanv( GL_DEPTH_WRITEMASK, &depth_write );

  depth_write_was_enabled =
    depth_write == GL_TRUE;

  glDisable( GL_DEPTH_TEST );
  glDepthMask( GL_FALSE );
}

ScopedNoDepth::~ScopedNoDepth()
{
  glDepthMask(
    depth_write_was_enabled
    ? GL_TRUE
    : GL_FALSE
  );

  if ( depth_test_was_enabled )
    glEnable( GL_DEPTH_TEST );
  else
    glDisable( GL_DEPTH_TEST );
}


// ------------------------------------------------------------------------------------ ScopedHUD
ScopedHUD::ScopedHUD()
  : entered              ( false )
  , pushed               ( false )
  , previous_matrix_mode ( GL_MODELVIEW )
  , previous_viewport    { 0, 0, 0, 0 }
{
  ZgAssert( g_screen_ortho_depth >= 0 );

  entered = true;

  // Only the outermost guard switches the projection.
  if ( g_screen_ortho_depth++ > 0 )
    return;

  // In D2_HUD, the permanent projection is already the screen one.
  if ( camera().getMode() == Camera::Mode::D2_HUD )
    return;

  GLint matrix_mode = GL_MODELVIEW;
  glGetIntegerv( GL_MATRIX_MODE, &matrix_mode );
  previous_matrix_mode = (int)matrix_mode;

  GLint viewport[4] = {};
  glGetIntegerv( GL_VIEWPORT, viewport );

  for ( int i = 0; i < 4; ++i )
    previous_viewport[i] = (int)viewport[i];

  camera().pushScreenOrtho();
  pushed = true;
}

ScopedHUD::~ScopedHUD()
{
  if ( !entered )
    return;

  ZgAssert( g_screen_ortho_depth > 0 );
  --g_screen_ortho_depth;

  if ( !pushed )
    return;

  camera().popScreenOrtho();

  glViewport(
    previous_viewport[0],
    previous_viewport[1],
    previous_viewport[2],
    previous_viewport[3]
  );

  glMatrixMode( previous_matrix_mode );
}

} // namespace gl
} // namespace zygo
