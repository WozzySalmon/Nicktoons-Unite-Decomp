// The mini fleabot's settings. The original has a file without code for them: only "bad_alloc" and
// the file's name in .rodata, and these. The file's name is a guess.
#include <new>
#include "game/AMiniFleabotData.h"

TTRB *g_pMiniFleabotDataTRB = TNULL;
AMiniFleabotData *g_pMiniFleabotData = TNULL;
const TCHAR *g_szMiniFleabotDataFile = "data/Enemies/MiniFleabotData.trb";
