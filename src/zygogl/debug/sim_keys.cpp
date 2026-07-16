#include <zygogl/debug/sim_keys.h>
#include <zygogl/input/keyboard.h>
#include <zygogl/core/window.h>


namespace zygo {
namespace gl {

namespace
{
  SimClock* g_sim = nullptr;

  class StandardKeys : public KeyCallback
  {
  public:
    void onKey( uchar ch ) override
    {
      switch ( ch )
      {
      case 27: // Esc
        requestExit();
        break;

      case ' ':
        if ( g_sim )
          g_sim->togglePause();
        break;

      case 's':
      case 'S':
        if ( g_sim )
          g_sim->pauseOrStepOnce();
        break;

      case '~':
      case '`':
        if ( shiftPressed() || ctrlPressed() )
        {
          camera().resetPosition();
          camera().updateScreen();    // re-applies the projection: D2_CENTERED view is part of the reset
          camera().updateCameraPos();
          postRedisplay();
        }
        break;

      case '1':
      case '!':
        if ( ch == '!' || shiftPressed() )
        {
          camera().setMode( Camera::Mode::D2_HUD );
          postRedisplay();
        }
        break;

      case '2':
      case '@':
        if ( ch == '@' || shiftPressed() )
        {
          camera().setMode( Camera::Mode::D2_CENTERED );
          postRedisplay();
        }
        break;

      case '3':
      case '#':
        if ( ch == '#' || shiftPressed() )
        {
          camera().setMode( Camera::Mode::D3 );
          postRedisplay();
        }
        break;
      }
    }
  };

  StandardKeys g_standard_keys;
}


void installStandardSimKeys( SimClock* sim )
{
  g_sim = sim;

  addKeyProcessor( 27,  &g_standard_keys );
  addKeyProcessor( ' ', &g_standard_keys );
  addKeyProcessor( 's', &g_standard_keys );
  addKeyProcessor( 'S', &g_standard_keys );

  addKeyProcessor( '`', &g_standard_keys );
  addKeyProcessor( '~', &g_standard_keys );

  addKeyProcessor( '1', &g_standard_keys );
  addKeyProcessor( '!', &g_standard_keys );

  addKeyProcessor( '2', &g_standard_keys );
  addKeyProcessor( '@', &g_standard_keys );

  addKeyProcessor( '3', &g_standard_keys );
  addKeyProcessor( '#', &g_standard_keys );
}

} // namespace gl
} // namespace zygo
