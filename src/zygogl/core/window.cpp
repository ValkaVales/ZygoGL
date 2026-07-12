#include <zygogl/core/window.h>
#include <zygogl/core/check.h>
#include <zygogl/core/glut_include.h>
#include <zygogl/input/keyboard.h>
#include <zygogl/input/mouse.h>


namespace zygo {
namespace gl {

namespace
{
  Camera g_camera;

  int g_frame_idx        = 0;
  int g_time_since_start = 0;
  int g_fps              = 0;

  void reshapeCallback( int width, int height )
  {
    g_camera.reshape( width, height );
  }
}


void init( int argc, char ** argv, WindowParams const & params, Camera::Mode mode )
{
  int window_w = params.width  ? params.width  : g_camera.screenW();
  int window_h = params.height ? params.height : g_camera.screenH();

  glutInit( &argc, argv );
  glutInitDisplayMode( GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH );
  glutInitWindowPosition( params.pos_x, params.pos_y );
  glutInitWindowSize( window_w, window_h );
  glutCreateWindow( params.title );

  if ( params.fullscreen )
    glutFullScreen();

  // setMode() applies the correct projection for the selected mode;
  // GLUT will additionally call reshape before the first frame.
  g_camera.setMode( mode );

  glutReshapeFunc( reshapeCallback );

  GLfloat cr = (( params.clear_color >> 16 ) & 0xff) / 255.0f;
  GLfloat cg = (( params.clear_color >>  8 ) & 0xff) / 255.0f;
  GLfloat cb = (( params.clear_color       ) & 0xff) / 255.0f;
  glClearColor( cr, cg, cb, 0.0f );

  glEnable( GL_DEPTH_TEST );

  // The world scale is applied at the view matrix level (glScaled), so we delegate the renormalization of normals to GL itself:
  glEnable( GL_NORMALIZE );

  detail::installKeyboardCallbacks();
  detail::installMouseCallbacks();

  checkGlError( "zygo::gl::init" );
}


void setDrawFunc( DrawFunc f )  { glutDisplayFunc( f ); }
void setIdleFunc( IdleFunc f )  { glutIdleFunc( f ); }


void run()          { glutMainLoop(); }
void requestExit()  { glutLeaveMainLoop(); }

void clearFrame()   { glClear( GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT ); }
void swapBuffers()  { glutSwapBuffers(); }
void postRedisplay(){ glutPostRedisplay(); }


Camera & camera()
{
  return g_camera;
}


int fps()
{
  g_frame_idx++;

  int new_time_since_start = timeMs();
  int delta_time = new_time_since_start - g_time_since_start;

  if ( delta_time > 1000 )
  {
    g_fps = (int)(g_frame_idx * 1000.0 / delta_time);
    g_time_since_start = new_time_since_start;
    g_frame_idx = 0;
  }

  return g_fps;
}

int timeMs()
{
  return glutGet( GLUT_ELAPSED_TIME );
}

} // namespace gl
} // namespace zygo
