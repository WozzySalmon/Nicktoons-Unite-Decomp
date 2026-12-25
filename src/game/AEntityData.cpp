// Unit 0x7F07496C-0x7F074A30: loads data/EntityData.trb at start-up and
// resolves its "Main" symbol into AGameplayData::ms_pSingleton.

#include <new>
#include "toshi/TMemory.h"
#include "toshi/TTRB.h"
#include "game/AGameplayData.h"
#include "game/AGameplayDataFile.h"

TTRB *AGameplayDataFile::ms_pTRB = TNULL;
AGameplayData *AGameplayData::ms_pSingleton = TNULL;

void LoadEntityData();
void LoadEntityData()
{
    AGameplayDataFile::ms_pTRB = new TTRB;
    if (AGameplayDataFile::ms_pTRB->Load("data/EntityData.trb", 0) != TTRB::ERROR_OK) {
        if (AGameplayDataFile::ms_pTRB)
            delete AGameplayDataFile::ms_pTRB;
        AGameplayDataFile::ms_pTRB = TNULL;
    } else {
        AGameplayData::ms_pSingleton = (AGameplayData *)AGameplayDataFile::ms_pTRB->GetSymbolAddress("Main");
    }
}

void UnloadEntityData();
void UnloadEntityData()
{
    if (AGameplayDataFile::ms_pTRB)
        delete AGameplayDataFile::ms_pTRB;
    AGameplayDataFile::ms_pTRB = TNULL;
    AGameplayData::ms_pSingleton = TNULL;
}
