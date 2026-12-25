// The ghost rat's settings. The original has a file without code for them: only "bad_alloc" and
// the file's name in .rodata, and these. The file's name is a guess.
#include <new>
#include "game/AGhostRatData.h"

TTRB *g_pGhostRatDataTRB = TNULL;
AGhostRatData *g_pGhostRatData = TNULL;
const TCHAR *g_szGhostRatDataFile = "data/Enemies/GhostRatData.trb";
