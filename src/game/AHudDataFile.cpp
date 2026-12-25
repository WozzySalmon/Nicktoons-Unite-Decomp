// Unit 0x7F015224-0x7F0152E8: loads the HUD's data file (data/huddata.trb)
// and finds its symbol "Main". AApplication::InitApp calls the loader and
// AApplication's shutdown the unloader; many units read the two pointers.
// Their names are unknown.

#include <new>
#include "toshi/TTRB.h"
#include "toshi/TMemory.h"
#include "game/AHudData.h"

TTRB *g_pHudDataTRB = TNULL;
AHudData *AHudData::ms_pSingleton = TNULL;

extern "C" void LoadHudData()
{
    g_pHudDataTRB = new TTRB;
    if (g_pHudDataTRB->Load("data/huddata.trb", 0) != TTRB::ERROR_OK) {
        if (g_pHudDataTRB)
            delete g_pHudDataTRB;
        g_pHudDataTRB = TNULL;
    } else {
        AHudData::ms_pSingleton = (AHudData *)g_pHudDataTRB->GetSymbolAddress("Main");
    }
}

extern "C" void FreeHudData()
{
    if (g_pHudDataTRB)
        delete g_pHudDataTRB;
    g_pHudDataTRB = TNULL;
    AHudData::ms_pSingleton = TNULL;
}
