// The Syndicate grunt's settings. The original has a file without code for them: only "bad_alloc" and
// the file's name in .rodata, and these. The file's name is a guess.
#include <new>
#include "game/ASyndicateGruntData.h"

TTRB *g_pGruntDataTRB = TNULL;
ASyndicateGruntData *g_pGruntData = TNULL;
const TCHAR *g_szGruntDataFile = "data/Enemies/GruntData.trb";
