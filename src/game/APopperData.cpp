// The popper's settings. The original has a file without code for them: only "bad_alloc" and
// the file's name in .rodata, and these. The file's name is a guess.
#include <new>
#include "game/APopperData.h"

TTRB *g_pPopperDataTRB = TNULL;
APopperData *APopperData::ms_pSingleton = TNULL;
const TCHAR *g_szPopperDataFile = "data/Enemies/PopperData.trb";
