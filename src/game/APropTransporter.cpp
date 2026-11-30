// Unit 0x7F139F50-0x7F13A40C (was game/Unk7F139F50.cpp): APropTransporter
// (include/game/APropTransporter.h).

#include <new>
// The original's .rodata has TRenderName.h's "[ERROR]" message after
// "bad_alloc"; no function here uses it.
#include "toshi/TRenderName.h"
#include "game/APropTransporter.h"
#include "game/TUnk801958E8.h"
#include "game/ANTEntityManager.h"
#include "toshi/TPString8Pool.h"
#include "toshi/TStringManager.h"
#include "toshi/Defines.h"

TDEFINE_CLASS(APropTransporter, ANTWorldEntity, 0x10000, 16);

APropTransporter::APropTransporter()
{
    m_vDestination = TVector4(0.0f, 0.0f, 0.0f);
    m_fUnkF0 = 0.0f;
}

APropTransporter::~APropTransporter()
{
}

void APropTransporter::Unk7F0828CC(TUnk7F069E78 *a_pProperties)
{
    ANTWorldEntity::Unk7F0828CC(a_pProperties);
    TUnk7F13ED24::Unk7F0828CC(a_pProperties);

    const TUnk7F0699C0 *pPoint = a_pProperties->Unk7F0699C0("DestinationPoint");
    if (pPoint && pPoint->m_iUnk08 == 7) {
        const TFLOAT *pValues = (const TFLOAT *)pPoint->m_pUnk10;
        TVector4 vPoint(pValues[0], pValues[1], pValues[2], 1.0f);
        m_fUnkF0 = 0.0f;
        m_vDestination = vPoint;
    }
}

void APropTransporter::Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2)
{
    ANTEntityManager *pSingleton = ANTEntityManager::ms_pSingleton;
    TPString8Pool *pPool = TUnk80196050::GetTPString8Pool();
    TUnk7F13ED24 *pList = this;

    TString8 sName = pList->Unk7F13EF18(0);
    {
        TPString8 oName = TPString8::Create(pPool, sName);
        pList->Unk7F13F020(pSingleton->Unk7F081A3C(oName), 0);
    }

    ANTWorldEntity *pEntity = pList->Unk7F13F218();
    Unk7F13A280(pEntity, &m_vDestination);
}

TBOOL APropTransporter::Unk7F13A280(ANTWorldEntity *a_pEntity, TVector4 *a_pVector)
{
    if (TUnk801958E8::ms_pSingleton->Unk7F062DA0(*a_pVector, a_pEntity->Unk7F084640(),
                                                  a_pEntity->m_pUnk20, TNULL, 0, -0x41, 0x27) != 0)
        return TFALSE;
    a_pEntity->Unk7F084118(*a_pVector);
    return TTRUE;
}

TFLOAT APropTransporter::UnkStripped1()
{
    return -1.0f;
}
