#include <zygogl/core/check.h>
#include <zygogl/core/glut_include.h>
#include <stdio.h>


namespace zygo {
namespace gl {

bool checkGlError( char const * context )
{
  bool ok = true;

  for ( GLenum err = glGetError();  err != GL_NO_ERROR;  err = glGetError() )
  {
    ok = false;

    if ( context && *context )
      fprintf( stderr, "OpenGL error 0x%04x in %s\n", (unsigned)err, context );
    else
      fprintf( stderr, "OpenGL error 0x%04x\n", (unsigned)err );
  }

  return ok;
}

} // namespace gl
} // namespace zygo
