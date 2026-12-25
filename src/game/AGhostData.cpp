// The ghost's settings. The original has a file without code for them: only "bad_alloc" and
// the file's name in .rodata, and these. The file's name is a guess.
#include <new>
#include "game/AGhostData.h"

TTRB *g_pGhostDataTRB = TNULL;
AGhostData *AGhostData::ms_pSingleton = TNULL;
const TCHAR *g_szGhostDataFile = "data/Enemies/GhostData.trb";
