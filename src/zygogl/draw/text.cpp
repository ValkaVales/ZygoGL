#include <zygogl/draw/text.h>
#include <zygogl/core/glut_include.h>
#include <zygogl/core/window.h>


namespace zygo {
namespace gl {

namespace
{
  // print2: in 2D modes text is drawn in the current projection (see ScopedScreenOrtho).
  //const bool ONLY_IN_3D = true;

  void * bitmapFontPtr( Font font )
  {
    switch ( font )
    {
    case Font::Bitmap8x13:   return GLUT_BITMAP_8_BY_13;
    case Font::Bitmap9x15:   return GLUT_BITMAP_9_BY_15;
    case Font::Helvetica10:  return GLUT_BITMAP_HELVETICA_10;
    case Font::Helvetica12:  return GLUT_BITMAP_HELVETICA_12;
    case Font::Helvetica18:  return GLUT_BITMAP_HELVETICA_18;
    case Font::TimesRoman10: return GLUT_BITMAP_TIMES_ROMAN_10;
    case Font::TimesRoman24: return GLUT_BITMAP_TIMES_ROMAN_24;
    case Font::Stroke:       break; // stroke is drawn by printStroke()
    }

    return GLUT_BITMAP_9_BY_15;
  }

  void printChars( char const * text, void * font )
  {
    for ( char const * c = text; *c; ++c )
      glutBitmapCharacter( font, *c );
  }
}


// ------------------------------------------------------------------------------------ 'print' text methods
void printHUD( Real x, Real y, char const * text, Font font, Align align )
{
  if ( !text )
    return;

  ScopedScreenOrtho screen;
  //ScopedScreenOrtho screen( ONLY_IN_3D );

  if ( align == Align::Right )
    x -= textWidth( text, font );

  glRasterPos2d( x, y );
  printChars( text, bitmapFontPtr( font ) );
}

void printHUD( Vector2 const & pos, char const * text, Font font, Align align )
{
  printHUD( pos.x, pos.y, text, font, align );
}


void printWorld2( Real x, Real y, char const* text, Font font, Align align )
{
  if ( !text )
    return;

  if ( align == Align::Right )
    x -= textWidth( text, font ) * camera().zoom2D();

  glRasterPos2d( x, y );
  printChars( text, bitmapFontPtr( font ) );
}

void printWorld2( Vector2 const& pos, char const* text, Font font, Align align )
{
  printWorld2( pos.x, pos.y, text, font, align );
}


void print3( Vector3 const & pos, char const * text, Font font )
{
  if ( !text )
    return;

  glRasterPos3d( pos.x, pos.y, pos.z );
  printChars( text, bitmapFontPtr( font ) );
}

int textWidth( char const * text, Font font )
{
  if ( !text )
    return 0;

  if ( font == Font::Stroke )
    return glutStrokeLength( GLUT_STROKE_ROMAN, (unsigned char const *)text );

  return glutBitmapLength( bitmapFontPtr( font ), (unsigned char const *)text );
}

void printStroke( Vector3 const & pos, char const * text, Real scale )
{
  if ( !text )
    return;

  ScopedNoLighting no_lighting; // depth remains active: stroke text lives in the 3D world

  glPushMatrix();

    glTranslated( pos.x, pos.y, pos.z );
    glScaled( scale, scale, scale );

    // Orientation: the text "stands" in a vertical plane.
    glRotated(  90.0, 1.0, 0.0, 0.0 );
    glRotated( 180.0, 0.0, 1.0, 0.0 );

    for ( char const * c = text; *c; ++c )
      glutStrokeCharacter( GLUT_STROKE_ROMAN, *c );

  glPopMatrix();
}

} // namespace gl
} // namespace zygo
