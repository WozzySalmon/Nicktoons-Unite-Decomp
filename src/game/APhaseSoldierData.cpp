// The phase soldier's settings. The original has a file without code for them: only "bad_alloc" and
// the file's name in .rodata, and these. The file's name is a guess.
#include <new>
#include "game/APhaseSoldierData.h"

TTRB *g_pPhaseSoldierDataTRB = TNULL;
APhaseSoldierData *g_pPhaseSoldierData = TNULL;
const TCHAR *g_szPhaseSoldierDataFile = "data/Enemies/PhaseSoldierData.trb";
