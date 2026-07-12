#pragma once

// The only connection point for GLUT.
// Used ONLY in ZygoGL .cpp files.
// No GLUT leaks into the library's public headers.

#include <stdlib.h>              // should come before freeglut.h (MSVC: conflict with exit)
#include <thirdparty/freeglut/freeglut.h>
