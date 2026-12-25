// Goddard ISD's settings. The original has a file without code for them: only "bad_alloc" and
// the file's name in .rodata, and these. The file's name is a guess.
#include <new>
#include "game/AGoddardISDData.h"

TTRB *g_pGoddardISDDataTRB = TNULL;
AGoddardISDTables *g_pGoddardISDData = TNULL;
const TCHAR *g_szGoddardISDDataFile = "data/Enemies/GoddardISDData.trb";
