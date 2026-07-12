#pragma once

// Keyboard: modifier/arrow key states and callbacks.
// There is NO application logic here: pause/step/exit/camera modes are handled via debug/sim_keys.h (or their own callbacks).

#include <zygo/core/types.h>


namespace zygo {
namespace gl {

class KeyCallback
{
public:
  virtual ~KeyCallback() {}
  virtual void onKey( uchar ch ) = 0;
};


bool ctrlPressed ();
bool altPressed  ();
bool shiftPressed();

bool leftPressed ();
bool rightPressed();
bool upPressed   ();
bool downPressed ();

bool pageUpPressed  ();
bool pageDownPressed();


// One callback per key; re-registration OVERWRITES the previous one.
void addKeyProcessor   ( uchar ch, KeyCallback * callback );
void removeKeyProcessor( uchar ch );


namespace detail
{
  // Called from gl::init(), no need to call it manually.
  void installKeyboardCallbacks();
}

} // namespace gl
} // namespace zygo
