// Unit 0x7F1AB218-0x7F1AB5C4 (was game/Unk7F1AB218.cpp): ATeleporterHelper
// (include/game/ATeleporterHelper.h).

#include <new>
#include "toshi/TPString8.h"
#include "toshi/TStringManager.h"
#include "game/ATeleporterHelper.h"
#include "game/AEntityParams.h"

TDEFINE_CLASS(ATeleporterHelper, ANTWorldEntity, 0, 16);

// Stand-in for the constant of a removed inline member, not for code: these
// four zero bytes are the gap between "bad_alloc" and "TargetEntity" in the
// original's .rodata. TSTRIPPED keeps the function itself out of the link.
TFLOAT ATeleporterHelper::UnkStripped()
{
    return 0.0f;
}

ATeleporterHelper::ATeleporterHelper()
    : m_pTargetEntity(TNULL), m_pDestinationEntity(TNULL)
{
}

ATeleporterHelper::~ATeleporterHelper()
{
}

void ATeleporterHelper::Unk7F0828CC(AEntityParams *a_pProperties)
{
    ANTWorldEntity::Unk7F0828CC(a_pProperties);
    a_pProperties->Unk7F06A0F4(m_szTargetEntity, "TargetEntity");
    a_pProperties->Unk7F06A0F4(m_szDestinationEntity, "DestinationEntity");
}

void ATeleporterHelper::Unk7F084654()
{
    Unk7F0823C4(TFALSE);

    ANTWorldEntity *pUnk;
    pUnk = ANTWorldEntity::Unk7F0835F0(TPString8::Create(TUnk80196050::GetTPString8Pool(), m_szDestinationEntity));
    m_pDestinationEntity = pUnk;
    pUnk = ANTWorldEntity::Unk7F0835F0(TPString8::Create(TUnk80196050::GetTPString8Pool(), m_szTargetEntity));
    m_pTargetEntity = pUnk;
}

void ATeleporterHelper::Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2)
{
    if (m_pTargetEntity && m_pDestinationEntity) {
        TUnk7F1AB474 oUnk;
        oUnk.m_iUnk0 = 2;
        oUnk.m_pUnk4 = m_pDestinationEntity;
        m_pTargetEntity->Unk7F08467C(this, &oUnk);
    }
}
