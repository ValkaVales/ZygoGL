#pragma once

// Standard keys for simulations:
//    Space     — pause
//    S / s     — step one step
//    Esc       — exit (requestExit)
//    Shift+2   — D2_NORMAL camera mode
//    Shift+3   — D3 camera mode


namespace zygo {
namespace gl {

class ISimControl // TODO: use SimClock
{
public:
  virtual ~ISimControl() {}

  virtual void togglePaused() = 0;
  virtual void oneStep()      = 0;
};


// Binds via addKeyProcessor (any can be overwritten by user).
// sim == nullptr is acceptable: then only Esc and camera modes work.
void installStandardSimKeys( ISimControl * sim );

} // namespace gl
} // namespace zygo
