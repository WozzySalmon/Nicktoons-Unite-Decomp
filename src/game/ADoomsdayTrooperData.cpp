// The Doomsday trooper's settings. The original has a file without code for them: only "bad_alloc" and
// the file's name in .rodata, and these. The file's name is a guess.
#include <new>
#include "game/ADoomsdayTrooperData.h"

TTRB *g_pDoomsdayTrooperDataTRB = TNULL;
ADoomsdayTrooperData *g_pDoomsdayTrooperData = TNULL;
const TCHAR *g_szDoomsdayTrooperDataFile = "data/Enemies/DoomsdayTrooperData.trb";
