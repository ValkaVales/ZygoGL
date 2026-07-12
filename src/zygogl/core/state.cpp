#include <zygo/core/assert.h>
#include <zygogl/core/state.h>
#include <zygogl/core/window.h>
#include <zygogl/core/glut_include.h>


namespace zygo {
namespace gl {

namespace
{
  bool g_light_enabled      = false;
  int  g_no_lighting_depth  = 0;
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
  : was_enabled( g_light_enabled )
{
  ZgAssert( g_no_lighting_depth >= 0 );

  if ( was_enabled && g_no_lighting_depth == 0 )
    glDisable( GL_LIGHTING );

  ++g_no_lighting_depth;
}

ScopedNoLighting::~ScopedNoLighting()
{
  --g_no_lighting_depth;
  ZgAssert( g_no_lighting_depth >= 0 );

  if ( was_enabled && g_no_lighting_depth == 0 )
    glEnable( GL_LIGHTING );
}

} // namespace gl
} // namespace zygo
