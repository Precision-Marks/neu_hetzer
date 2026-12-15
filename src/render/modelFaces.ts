// Faces of the models, for hidden line removal (src/render/hiddenLine.ts).
//
// The original stores only vertices and edges, so these faces are an addition, written
// by hand from the model shapes (not extracted from the executable). Each face is a loop
// of vertex indices that must be planar and convex; non-planar sides are split into
// triangles. A face may have sides that are not drawn edges (e.g. the bottom of LINX).
// Faces act as opaque, two-sided occluders, so their winding does not matter.
//
// Models without an entry (shells, debris) have no faces: their lines can be hidden by
// other objects, but they hide nothing.

export const MODEL_FACES: Record<string, number[][]> = {
  // Box.
  obstacle: [
    [0, 1, 2, 3], [4, 5, 6, 7],
    [0, 1, 5, 4], [1, 2, 6, 5], [2, 3, 7, 6], [3, 0, 4, 7],
  ],
  // Truncated pyramid.
  hq_base: [
    [0, 1, 2, 3], [4, 5, 6, 7],
    [0, 1, 5, 4], [1, 2, 6, 5], [2, 3, 7, 6], [3, 0, 4, 7],
  ],
  // Octahedron (a square with an apex above and below).
  hq_antenna: [
    [0, 1, 4], [1, 2, 4], [2, 3, 4], [3, 0, 4],
    [0, 1, 5], [1, 2, 5], [2, 3, 5], [3, 0, 5],
  ],
  blitz: [
    // Hull: a ridged roof (0-1) over the waist (2-3-5-4), tapering to the bottom (6-7-9-8).
    [0, 1, 3, 2], [0, 1, 5, 4], [0, 2, 4], [1, 3, 5],
    [2, 3, 7, 6], [4, 5, 9, 8], [2, 4, 8, 6], [3, 5, 9, 7], [6, 7, 9, 8],
    // Turret: a tetrahedron standing on the front slope.
    [10, 11, 12], [10, 11, 13], [10, 12, 13], [11, 12, 13],
  ],
  linx: [
    // Hull. The original edge 4-5 across the bottom is fixed to 4-6 (data.ts EDGE_FIXES).
    [0, 1, 2], [0, 1, 3], [0, 2, 4], [1, 3, 5], [2, 4, 6], [1, 2, 6, 5], [0, 3, 5, 6, 4],
    // Turret: a tetrahedron lying on the top face.
    [7, 8, 9], [7, 8, 10], [7, 9, 10], [8, 9, 10],
    // Skids: flat triangles on the ground.
    [11, 12, 13], [14, 15, 16],
  ],
  pike_hull: [
    // Lower box.
    [0, 1, 3, 2], [2, 3, 11, 10], [10, 11, 13, 12], [0, 2, 10, 12], [1, 3, 11, 13],
    // Deck bands from the front (0-1) over the cabin (4-5-7-6-8-9) to the rear (12-13).
    [0, 1, 5, 4], [4, 5, 7, 6], [6, 7, 9, 8], [8, 9, 13, 12],
    // Deck sides (non-planar pentagons 0-4-6-8-12 and 1-5-7-9-13, split).
    [4, 6, 8], [0, 4, 12], [4, 8, 12],
    [5, 7, 9], [1, 5, 13], [5, 9, 13],
  ],
  pike_turret: [
    // Hexagonal prism.
    [0, 4, 8, 10, 6, 2], [1, 5, 9, 11, 7, 3],
    [0, 1, 5, 4], [4, 5, 9, 8], [8, 9, 11, 10], [10, 11, 7, 6], [6, 7, 3, 2], [2, 3, 1, 0],
    // Gun: a tetrahedron on the front face.
    [12, 13, 14], [12, 14, 15], [12, 15, 13], [13, 14, 15],
  ],
  // The helicopter is a shell, open below and on the inner sides of its two pods.
  heli: [
    // Cockpit pyramid on the deck.
    [0, 1, 2], [1, 4, 2], [4, 3, 2], [3, 0, 2], [0, 1, 4, 3],
    // Deck.
    [1, 15, 16, 3],
    // Pods: upper and lower outer panels, and the fin on top.
    [1, 5, 13, 15], [5, 7, 11, 13], [1, 9, 15],
    [3, 6, 14, 16], [6, 8, 12, 14], [3, 10, 16],
  ],
};
