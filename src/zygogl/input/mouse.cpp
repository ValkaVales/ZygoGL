#include <zygogl/input/mouse.h>
#include <zygogl/core/glut_include.h>
#include <vector>
#include <algorithm>


namespace zygo {
namespace gl {

namespace
{
  std::vector<IMouseHandler*> g_handlers;

  bool g_left_button_pressed = false;
  int  g_modifiers           = 0;


  void processMouse( int button, int state, int x, int y )
  {
    g_modifiers = glutGetModifiers();

    if ( state == GLUT_DOWN && button == GLUT_LEFT_BUTTON )
    {
      g_left_button_pressed = true;
      for ( size_t i = 0; i < g_handlers.size(); ++i )
        g_handlers[i]->onDown( x, y );
      return;
    }

    if ( state == GLUT_UP && button == GLUT_LEFT_BUTTON )
    {
      g_left_button_pressed = false;
      for ( size_t i = 0; i < g_handlers.size(); ++i )
        g_handlers[i]->onUp( x, y );
      return;
    }
  }

  void processActiveMotion( int x, int y )
  {
    g_modifiers = glutGetModifiers();
    for ( size_t i = 0; i < g_handlers.size(); ++i )
      g_handlers[i]->onMove( x, y, g_left_button_pressed );
  }

  void processWheel( int /*button*/, int dir, int x, int y )
  {
    g_modifiers = glutGetModifiers();
    for ( size_t i = 0; i < g_handlers.size(); ++i )
      g_handlers[i]->onWheel( x, y, dir );
  }
} // namespace


void addMouseHandler( IMouseHandler * handler )
{
  if ( handler )
    g_handlers.push_back( handler );
}

void removeMouseHandler( IMouseHandler * handler )
{
  std::vector<IMouseHandler*>::iterator it =
    std::find( g_handlers.begin(), g_handlers.end(), handler );

  if ( it != g_handlers.end() )
    g_handlers.erase( it );
}

bool leftButtonPressed()
{
  return g_left_button_pressed;
}


bool ctrlActive () { return ( g_modifiers & GLUT_ACTIVE_CTRL  ) != 0; }
bool shiftActive() { return ( g_modifiers & GLUT_ACTIVE_SHIFT ) != 0; }
bool altActive  () { return ( g_modifiers & GLUT_ACTIVE_ALT   ) != 0; }


namespace detail
{
  void installMouseCallbacks()
  {
    glutMouseFunc      ( processMouse );
    glutMotionFunc     ( processActiveMotion );
    glutMouseWheelFunc ( processWheel );
  }
}

} // namespace gl
} // namespace zygo
