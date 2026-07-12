#pragma once

// OpenGL error checking.


// In the debug build, there is a check with the name of the current function; in the release build, there is nothing.
#ifndef NDEBUG
#define ZY_GL_CHECK() ::zygo::gl::checkGlError( __FUNCTION__ )
#else
#define ZY_GL_CHECK() ((void)0)
#endif


namespace zygo {
namespace gl {

// Prints all accumulated OpenGL errors (if any) to stderr.
// Returns true if there were no errors.
bool checkGlError( char const * context = "" );

} // namespace gl
} // namespace zygo
