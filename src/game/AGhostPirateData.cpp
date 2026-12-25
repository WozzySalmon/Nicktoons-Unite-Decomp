// The ghost pirate's settings. The original has a file without code for them: only "bad_alloc" and
// the file's name in .rodata, and these. The file's name is a guess.
#include <new>
#include "game/AGhostPirateData.h"

TTRB *g_pGhostPirateDataTRB = TNULL;
AGhostPirateData *AGhostPirateData::ms_pSingleton = TNULL;
const TCHAR *g_szGhostPirateDataFile = "data/Enemies/GhostPirateData.trb";
