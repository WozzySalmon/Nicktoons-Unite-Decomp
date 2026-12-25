// Unit 0x7F1AB218-0x7F1AB5C4 (was game/ATeleporterHelper.cpp): ATeleporterHelper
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

void ATeleporterHelper::ProcessParams(AEntityParams *a_pProperties)
{
    ANTWorldEntity::ProcessParams(a_pProperties);
    a_pProperties->GetValue(m_szTargetEntity, "TargetEntity");
    a_pProperties->GetValue(m_szDestinationEntity, "DestinationEntity");
}

void ATeleporterHelper::PostCreate()
{
    SetInHash(TFALSE);

    ANTWorldEntity *pUnk;
    pUnk = ANTWorldEntity::FindEntity(TPString8::Create(TStringPools::GetTPString8Pool(), m_szDestinationEntity));
    m_pDestinationEntity = pUnk;
    pUnk = ANTWorldEntity::FindEntity(TPString8::Create(TStringPools::GetTPString8Pool(), m_szTargetEntity));
    m_pTargetEntity = pUnk;
}

void ATeleporterHelper::OnTriggered(ANTWorldEntity *a_pActivator, void *a_pData)
{
    if (m_pTargetEntity && m_pDestinationEntity) {
        ATeleportMessage oUnk;
        oUnk.m_iCommand = 2;
        oUnk.m_pDestination = m_pDestinationEntity;
        m_pTargetEntity->OnTriggered(this, &oUnk);
    }
}
