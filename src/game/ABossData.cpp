// The bosses' settings. The original has a file without code for them: only "bad_alloc" and
// the file's name in .rodata, and these. The file's name is a guess.
#include <new>
#include "game/ABossData.h"

TTRB *g_pBossDataTRB = TNULL;
ABossData *ABossData::ms_pSingleton = TNULL;
const TCHAR *g_szEnemyBossDataFile = "data/Enemies/EnemyBossData.trb";
