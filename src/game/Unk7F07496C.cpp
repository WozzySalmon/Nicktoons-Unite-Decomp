// Unit 0x7F07496C-0x7F074A30: loads data/EntityData.trb at start-up and
// resolves its "Main" symbol into AGameplayData::ms_pSingleton.

#include <new>
#include "toshi/TMemory.h"
#include "toshi/TTRB.h"
#include "game/AGameplayData.h"
#include "game/TUnk80195998.h"

TTRB *TUnk80195998::ms_pTRB = TNULL;

void LoadEntityData();
void LoadEntityData()
{
    TUnk80195998::ms_pTRB = new TTRB;
    if (TUnk80195998::ms_pTRB->Load("data/EntityData.trb", 0) != TTRB::ERROR_OK) {
        if (TUnk80195998::ms_pTRB)
            delete TUnk80195998::ms_pTRB;
        TUnk80195998::ms_pTRB = TNULL;
    } else {
        AGameplayData::ms_pSingleton = (AGameplayData *)TUnk80195998::ms_pTRB->GetSymbolAddress("Main");
    }
}

void UnloadEntityData();
void UnloadEntityData()
{
    if (TUnk80195998::ms_pTRB)
        delete TUnk80195998::ms_pTRB;
    TUnk80195998::ms_pTRB = TNULL;
    AGameplayData::ms_pSingleton = TNULL;
}
