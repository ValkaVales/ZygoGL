#pragma once

// Standard keys for simulations:
//    Space         — pause
//    S / s         — step one step
//    Shift + `/~   - reset camera to initial position (3D pose and 2D view)
//    Esc           — exit (requestExit)
//    Shift+1       — camera mode D2_HUD
//    Shift+2       — camera mode D2_CENTERED
//    Shift+3       — camera mode D3
//
// NOTE: GLUT reports the translated character, so the Shift+digit hotkeys expect
// the EN layout ('!', '@', '#'); other layouts may produce different characters.

#include <zygo/app/sim_clock.h>


namespace zygo {
namespace gl {

// Binds via addKeyProcessor (any can be overwritten by user).
// sim == nullptr is acceptable: then only Esc, `/~ and camera modes work.
void installStandardSimKeys( SimClock* sim );

} // namespace gl
} // namespace zygo
