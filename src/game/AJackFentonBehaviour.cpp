// Unit 0x7F0FA87C-0x7F0FAB60 (was game/AJackFentonBehaviour.cpp): AJackFentonBehaviour
// (include/game/AJackFentonBehaviour.h).

#include <new>
// The original's .rodata has this header's "[ERROR] %s is to long..."
// between "bad_alloc" and the constructor's floats (its "" hides in the
// padding), so the file includes it or a header that does.
#include "toshi/TRenderName.h"
#include "game/AJackFentonBehaviour.h"
#include "game/ARandom.h"
#include "game/AEnemySchedule.h"
#include "game/ANTWorldEntity.h"

// Written out instead of TDEFINE_CLASS: the original has the constructor
// and destructor between the create functions and the initialise functions.
TClass *AJackFentonBehaviour::GetClass() const { return &ms_oClass; }
TObject *AJackFentonBehaviour::CreateTObject() { return new AJackFentonBehaviour(); }
TObject *AJackFentonBehaviour::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AJackFentonBehaviour(); }

AJackFentonBehaviour::AJackFentonBehaviour()
{
    m_fNearDistance = 4.0f;
    m_fThinkDelay = 0.0f;
}

AJackFentonBehaviour::~AJackFentonBehaviour() {}

void AJackFentonBehaviour::InitialiseClass() {}
void AJackFentonBehaviour::DeinitialiseClass() {}

TClass AJackFentonBehaviour::ms_oClass("AJackFentonBehaviour", &AEnemyBehaviour::ms_oClass,
                                       AJackFentonBehaviour::CreateTObject,
                                       AJackFentonBehaviour::CreateTObjectInPlace,
                                       AJackFentonBehaviour::InitialiseClass,
                                       AJackFentonBehaviour::DeinitialiseClass, 0x10000,
                                       sizeof(AJackFentonBehaviour), 16);

void AJackFentonBehaviour::SelectSchedule()
{
    TBOOL bFlag = ARandom::GetSingleton()->m_oRandom.GetInt(10) == 1;
    ((ANTWorldEntity *)m_pOwner)->FindComponent<AEnemySchedule>()->StartSchedule(bFlag);
}

TFLOAT AJackFentonBehaviour::UnkStripped() { return -1.0f; }
