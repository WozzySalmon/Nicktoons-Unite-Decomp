// The zombie's settings. The original has a file without code for them: only "bad_alloc" and
// the file's name in .rodata, and these. The file's name is a guess.
#include <new>
#include "game/AZombieData.h"

TTRB *g_pZombieDataTRB = TNULL;
AZombieData *AZombieData::ms_pSingleton = TNULL;
const TCHAR *g_szZombieDataFile = "data/Enemies/ZombieData.trb";
