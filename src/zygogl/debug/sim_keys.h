#pragma once

// Standard keys for simulations:
//    Space     — pause
//    S / s     — step one step
//    R / r     - reset camera to initial position
//    Esc       — exit (requestExit)
//    Shift+2   — camera mode D2_NORMAL
//    Shift+3   — camera mode D3

#include <zygo/app/sim_clock.h>


namespace zygo {
namespace gl {

// Binds via addKeyProcessor (any can be overwritten by user).
// sim == nullptr is acceptable: then only Esc and camera modes work.
void installStandardSimKeys( SimClock* sim );

} // namespace gl
} // namespace zygo
