// Constants of the characters' movement and the AI's network that other files use.
// A file without code: only "bad_alloc" and these (Volcano Island has the same one). The
// file's name is a guess, and so is which of two such lone "bad_alloc"s is this file's.
#include <new>
#include "toshi/Defines.h"

extern const TFLOAT g_fNetworkGridSize = 4.0f;
extern const TFLOAT g_fNearbyNodeRangeSq = 16.0f;
extern const TFLOAT g_fDestinationNodeRange = 4.0f;
extern const TFLOAT g_fSkipWaypointRangeSq = 16.0f;
extern const TFLOAT g_fPlaceNodeRange = 1.25f;
extern const TFLOAT g_fProbeGroundCos = 0.64278764f; // of 50 degrees
extern const TFLOAT g_fProbeSkin = 0.05f;
