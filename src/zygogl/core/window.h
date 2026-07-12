#pragma once

// Window and application lifecycle.
// Basics needed for simulation.

#include <zygogl/camera/camera.h>


namespace zygo {
namespace gl {

struct WindowParams
{
  char const * title       = "ZygoGL";
  int          width       = 0;        // 0 = camera default
  int          height      = 0;        // 0 = camera default
  int          pos_x       = 0;
  int          pos_y       = 0;
  uint         clear_color = 0x000000; // 0xRRGGBB
  bool         fullscreen  = false;
};

typedef void (*DrawFunc)();
typedef void (*IdleFunc)();

// Creates a window, sets up GL, connects the keyboard and mouse.
void init( int argc, char ** argv, WindowParams const & params, Camera::Mode mode );

void setDrawFunc( DrawFunc f );
void setIdleFunc( IdleFunc f );


void run();          // main loop (does not return with default settings)
void requestExit();  // polite exit from the main loop (glutLeaveMainLoop)

void clearFrame();   // clearing color and depth buffers
void swapBuffers();
void postRedisplay();


Camera & camera();


// FPS counter: Call EXACTLY once per rendered frame.
int fps();

// Milliseconds since launch.
int timeMs();


} // namespace gl
} // namespace zygo
