#pragma once

// Planes, meshes, heightmaps (in the XY plane, height is Z).
// The fill is offset by depth using glPolygonOffset, so the mesh/wireframe above it doesn't flicker without any z-epsilons.
//
// heights is an nx * ny array, order: heights[ iy * nx + ix ].

#include <zygo/core/types.h>
#include <vector>


namespace zygo {
namespace gl {

void drawPlaneXY(
  Real z,
  Real x_min,
  Real x_max,
  Real y_min,
  Real y_max,
  uint color
);

void drawGridXY(
  Real z,
  Real x_min,
  Real x_max,
  Real y_min,
  Real y_max,
  Real step,
  uint color
);

// Draws only a rectangular PATCH of the field, given in node indices.
//
// A 24 x 24 m field at a 4 cm cell is 601 x 601 nodes - 720 000 triangles, submitted through
// immediate mode, every frame. That is a slideshow. A robot only ever stands on a few metres of
// it, so an application can draw the patch around the camera and leave the rest alone.
//
// The range is clamped to the field, so out-of-range indices are harmless.
void drawHeightFieldPatchXY(
  Real origin_x,
  Real origin_y,
  Real cell,
  int  nx,
  int  ny,
  Real const * heights,
  int  ix0,
  int  iy0,
  int  patch_nx,
  int  patch_ny,
  uint color,
  bool smooth_normals = true
);

void drawHeightFieldPatchWireXY(
  Real origin_x,
  Real origin_y,
  Real cell,
  int  nx,
  int  ny,
  Real const * heights,
  int  ix0,
  int  iy0,
  int  patch_nx,
  int  patch_ny,
  uint color,
  Real z_offset = REAL_ZERO
);

void drawHeightFieldXY(
  Real origin_x,
  Real origin_y,
  Real cell,
  int  nx,
  int  ny,
  Real const * heights,
  uint color,
  bool smooth_normals = true
);

void drawHeightFieldWireXY(
  Real origin_x,
  Real origin_y,
  Real cell,
  int  nx,
  int  ny,
  Real const * heights,
  uint color,
  Real z_offset = REAL_ZERO
);

void drawHeightFieldXY(
  Real origin_x,
  Real origin_y,
  Real cell,
  int  nx,
  int  ny,
  std::vector<Real> const & heights,
  uint color,
  bool smooth_normals = true
);

void drawHeightFieldWireXY(
  Real origin_x,
  Real origin_y,
  Real cell,
  int  nx,
  int  ny,
  std::vector<Real> const & heights,
  uint color,
  Real z_offset = REAL_ZERO
);

} // namespace gl
} // namespace zygo
