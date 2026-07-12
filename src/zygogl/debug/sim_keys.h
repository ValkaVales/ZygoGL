#pragma once

// Standard keys for simulations:
//    Space     — pause
//    S / s     — step one step
//    Esc       — exit (requestExit)
//    Shift+2   — D2_NORMAL camera mode
//    Shift+3   — D3 camera mode

#include <zygo/app/sim_clock.h>


namespace zygo {
namespace gl {

// Binds via addKeyProcessor (any can be overwritten by user).
// sim == nullptr is acceptable: then only Esc and camera modes work.
void installStandardSimKeys( SimClock* sim );

} // namespace gl
} // namespace zygo
