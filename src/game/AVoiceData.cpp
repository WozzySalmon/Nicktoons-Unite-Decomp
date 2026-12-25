// The characters' voice settings. The original has a file without code for them: only "bad_alloc" and
// the file's name in .rodata, and these. The file's name is a guess.
#include <new>
#include "game/AVoiceData.h"

TTRB *g_pVoiceDataTRB = TNULL;
AVoiceData *AVoiceData::ms_pSingleton = TNULL;
const TCHAR *g_szVoiceDataFile = "data/Sound/SoundData.trb";
