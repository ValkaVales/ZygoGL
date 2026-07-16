#include <zygo/core/assert.h>
#include <zygogl/input/mouse.h>
#include <zygogl/core/glut_include.h>
#include <vector>
#include <algorithm>


namespace zygo {
namespace gl {

namespace
{
  std::vector<IMouseHandler*> g_handlers;

  bool g_button_pressed[3] = { false, false, false }; // indexed by MouseButton
  int  g_modifiers = 0;


  bool toMouseButton( int glut_button, MouseButton & out )
  {
    switch ( glut_button )
    {
    case GLUT_LEFT_BUTTON:   out = MouseButton::Left;   return true;
    case GLUT_MIDDLE_BUTTON: out = MouseButton::Middle; return true;
    case GLUT_RIGHT_BUTTON:  out = MouseButton::Right;  return true;
    }

    return false; // extra buttons / X11 wheel pseudo-buttons are ignored
  }

  void processMouse( int button, int state, int x, int y )
  {
    g_modifiers = glutGetModifiers();

    MouseButton mouse_button;
    if ( !toMouseButton( button, mouse_button ) )
      return;

    bool pressed = ( state == GLUT_DOWN );
    g_button_pressed[(int)mouse_button] = pressed;

    for ( size_t i = 0; i < g_handlers.size(); ++i )
    {
      if ( pressed )
        g_handlers[i]->onDown( x, y, mouse_button );
      else
        g_handlers[i]->onUp( x, y, mouse_button );
    }
  }

  void processActiveMotion( int x, int y )
  {
    g_modifiers = glutGetModifiers();
    for ( size_t i = 0; i < g_handlers.size(); ++i )
      g_handlers[i]->onMove( x, y );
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
  ZgAssert( handler != nullptr );
  if ( handler == nullptr )
    return;

  bool const already_registered = (g_handlers.end() != std::find( g_handlers.begin(), g_handlers.end(), handler ));
  ZgAssert( !already_registered );
  if ( already_registered )
    return;

  g_handlers.push_back( handler );
}

void removeMouseHandler( IMouseHandler * handler )
{
  std::vector<IMouseHandler*>::iterator it =
    std::find( g_handlers.begin(), g_handlers.end(), handler );

  if ( it != g_handlers.end() )
    g_handlers.erase( it );
}

bool leftButtonPressed  () { return g_button_pressed[(int)MouseButton::Left  ]; }
bool middleButtonPressed() { return g_button_pressed[(int)MouseButton::Middle]; }
bool rightButtonPressed () { return g_button_pressed[(int)MouseButton::Right ]; }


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
