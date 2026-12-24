#ifndef GAME_AGAMEPLAYDATAFILE_H
#define GAME_AGAMEPLAYDATAFILE_H

#include "toshi/TTRB.h"

// The TRB file loaded at start-up by the first source file of this unit, and
// the "Main" symbol resolved into g_pGameplayData. Its name is its pointer's.
class AGameplayDataFile {
public:
    static TTRB *ms_pTRB;
};

#endif
