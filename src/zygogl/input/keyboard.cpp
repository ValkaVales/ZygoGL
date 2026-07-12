#include <zygogl/input/keyboard.h>
#include <zygogl/core/glut_include.h>
#include <map>


namespace zygo {
namespace gl {

namespace
{
  bool g_ctrl_pressed  = false;
  bool g_alt_pressed   = false;
  bool g_shift_pressed = false;

  bool g_left_pressed  = false;
  bool g_right_pressed = false;
  bool g_up_pressed    = false;
  bool g_down_pressed  = false;

  bool g_page_up_pressed   = false;
  bool g_page_down_pressed = false;

  std::map<uchar, KeyCallback*> g_callbacks;


  void processNormalKeys( uchar key, int /*x*/, int /*y*/ )
  {
    std::map<uchar, KeyCallback*>::const_iterator it = g_callbacks.find( key );
    if ( it != g_callbacks.end() && it->second )
      it->second->onKey( key );
  }

  void pressKey( int key, int /*x*/, int /*y*/ )
  {
    switch ( key )
    {
    case GLUT_KEY_CTRL_L:
    case GLUT_KEY_CTRL_R:
      g_ctrl_pressed = true;
      break;
    case GLUT_KEY_ALT_L:
    case GLUT_KEY_ALT_R:
      g_alt_pressed = true;
      break;
    case GLUT_KEY_SHIFT_L:
    case GLUT_KEY_SHIFT_R:
      g_shift_pressed = true;
      break;

    case GLUT_KEY_PAGE_DOWN : g_page_down_pressed = true;   break;
    case GLUT_KEY_PAGE_UP   : g_page_up_pressed   = true;   break;

    case GLUT_KEY_LEFT  :   g_left_pressed  = true;   break;
    case GLUT_KEY_RIGHT :   g_right_pressed = true;   break;
    case GLUT_KEY_UP    :   g_up_pressed    = true;   break;
    case GLUT_KEY_DOWN  :   g_down_pressed  = true;   break;
    }
  }

  void releaseKey( int key, int /*x*/, int /*y*/ )
  {
    switch ( key )
    {
    case GLUT_KEY_CTRL_L:
    case GLUT_KEY_CTRL_R:
      g_ctrl_pressed = false;
      break;
    case GLUT_KEY_ALT_L:
    case GLUT_KEY_ALT_R:
      g_alt_pressed = false;
      break;
    case GLUT_KEY_SHIFT_L:
    case GLUT_KEY_SHIFT_R:
      g_shift_pressed = false;
      break;

    case GLUT_KEY_PAGE_DOWN : g_page_down_pressed = false;   break;
    case GLUT_KEY_PAGE_UP   : g_page_up_pressed   = false;   break;

    case GLUT_KEY_LEFT  :   g_left_pressed  = false;  break;
    case GLUT_KEY_RIGHT :   g_right_pressed = false;  break;
    case GLUT_KEY_UP    :   g_up_pressed    = false;  break;
    case GLUT_KEY_DOWN  :   g_down_pressed  = false;  break;
    }
  }
} // namespace


bool ctrlPressed () { return g_ctrl_pressed ; }
bool altPressed  () { return g_alt_pressed  ; }
bool shiftPressed() { return g_shift_pressed; }

bool leftPressed () { return g_left_pressed ; }
bool rightPressed() { return g_right_pressed; }
bool upPressed   () { return g_up_pressed   ; }
bool downPressed () { return g_down_pressed ; }

bool pageUpPressed  () { return g_page_up_pressed  ; }
bool pageDownPressed() { return g_page_down_pressed; }


void addKeyProcessor( uchar ch, KeyCallback * callback )
{
  g_callbacks[ch] = callback;
}

void removeKeyProcessor( uchar ch )
{
  g_callbacks.erase( ch );
}


namespace detail
{
  void installKeyboardCallbacks()
  {
    glutKeyboardFunc    ( processNormalKeys );
    glutIgnoreKeyRepeat ( 1 );

    glutSpecialFunc     ( pressKey );
    glutSpecialUpFunc   ( releaseKey );
  }
}

} // namespace gl
} // namespace zygo
