#include <zygo/core/assert.h>
#include <zygogl/core/state.h>
#include <zygogl/core/window.h>
#include <zygogl/core/glut_include.h>


namespace zygo {
namespace gl {

namespace
{
  bool g_light_enabled    = false;
  //int  g_no_lighting_depth  = 0;
  int  g_text_ortho_depth = 0;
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

  GLfloat ambient[]        = { 0.1f, 0.1f, 0.1f };
  GLfloat diffuse[]        = { 1.0f, 1.0f, 1.0f };
  GLfloat light_position[] = { 1.0f, 0.0f, 1.0f, 0.0f };

  glLightfv( GL_LIGHT0, GL_POSITION, light_position );
  glLightfv( GL_LIGHT0, GL_AMBIENT,  ambient );
  glLightfv( GL_LIGHT0, GL_DIFFUSE,  diffuse );

  glEnable( GL_LIGHTING );
  glEnable( GL_LIGHT0 );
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
  : owns_state             ( g_text_ortho_depth == 0 )
  , matrices_pushed        ( false )
  , lighting_was_enabled   ( false )
  , depth_test_was_enabled ( false )
  , depth_write_was_enabled( false )
  , previous_matrix_mode   ( GL_MODELVIEW )
  , previous_viewport      { 0, 0, 0, 0 }
{
  ZgAssert( g_text_ortho_depth >= 0 );
  ++g_text_ortho_depth;

  // Nested guards do not touch OpenGL state.
  if ( !owns_state )
    return;

  GLint matrix_mode = GL_MODELVIEW;
  glGetIntegerv( GL_MATRIX_MODE, &matrix_mode );
  previous_matrix_mode = (int)matrix_mode;

  GLint viewport[4] = {};
  glGetIntegerv( GL_VIEWPORT, viewport );

  for ( int i = 0; i < 4; ++i )
    previous_viewport[i] = (int)viewport[i];

  lighting_was_enabled =
    glIsEnabled( GL_LIGHTING ) == GL_TRUE;

  depth_test_was_enabled =
    glIsEnabled( GL_DEPTH_TEST ) == GL_TRUE;

  GLboolean depth_write = GL_TRUE;
  glGetBooleanv( GL_DEPTH_WRITEMASK, &depth_write );

  depth_write_was_enabled =
    depth_write == GL_TRUE;

  camera().pushTextOrtho();
  matrices_pushed = true;

  glDisable( GL_LIGHTING );
  glDisable( GL_DEPTH_TEST );
  glDepthMask( GL_FALSE );
}

ScopedNoLighting::~ScopedNoLighting()
{
  ZgAssert( g_text_ortho_depth > 0 );

  --g_text_ortho_depth;

  if ( !owns_state )
    return;

  if ( matrices_pushed )
    camera().popTextOrtho();

  glViewport(
    previous_viewport[0],
    previous_viewport[1],
    previous_viewport[2],
    previous_viewport[3]
  );

  glDepthMask(
    depth_write_was_enabled
    ? GL_TRUE
    : GL_FALSE
  );

  if ( depth_test_was_enabled )
    glEnable( GL_DEPTH_TEST );
  else
    glDisable( GL_DEPTH_TEST );

  if ( lighting_was_enabled )
    glEnable( GL_LIGHTING );
  else
    glDisable( GL_LIGHTING );

  glMatrixMode( previous_matrix_mode );
}

} // namespace gl
} // namespace zygo
