// Unit 0x7F1AB5C4-0x7F1ABBCC: AWaypointEntity (include/game/AWaypointEntity.h).

#include <new>
#include "game/AGUIMenu.h"
#include "game/AWaypointEntity.h"
#include "game/AEntityParams.h"
#include "toshi/TStringManager.h"
#include "toshi/TUtil.h"

TDEFINE_CLASS(AWaypointEntity, ANTWorldEntity, 0x10000, 16);

AWaypointEntity::AWaypointEntity()
{
    m_pNextInPath = TNULL;
    m_iLoop = 0;
    m_pNextWaypoint = TNULL;
    m_pTriggerTarget = TNULL;
}

AWaypointEntity::~AWaypointEntity()
{
}

void AWaypointEntity::ProcessParams(AEntityParams *a_pProperties)
{
    ANTWorldEntity::ProcessParams(a_pProperties);
    m_iLoop = 0;
    a_pProperties->GetIntAsBool(m_iLoop, "Loop");
    a_pProperties->GetString(m_szNextWaypoint, "NextWaypoint");
    a_pProperties->GetString(m_szTriggerTarget, "TriggerTarget");
}

static inline TPString8 GetWaypointName(const ANTWorldEntity &a_rEntity)
{
    return a_rEntity.m_strEntityName;
}

void AWaypointEntity::PostCreate()
{
    TINT iLength = GetWaypointName(*this).GetString8().Length();
    const TCHAR *szName = GetWaypointName(*this).GetString();

    TCHAR acName[0x100];

    TINT iLast = -1;

    TINT i = iLength;
    for (; i > 1; i--) {
        TUINT8 c = szName[i];
        if ((TUINT)(c - '1') <= 8)
            break;
        if (c == '0') {
            if ((TUINT)((TUINT8)szName[i - 1] - '1') <= 8)
                break;
            iLast = i;
        }
    }

    TStringManager::Unk80007FF0(acName, "%s", szName + i);
    TINT iNumber = TStringManager::String8ToInt(acName);
    TUtil::MemCopy(acName, szName, i + 1);

    if (iNumber + 1 > 9 && iLast != -1)
        i--;

    TStringManager::Unk80007FF0(acName + i, "%d", iNumber + 1);

    m_pNextInPath = static_cast<AWaypointEntity *>(ANTWorldEntity::FindEntity(TPString8::Create(TStringPools::GetTPString8Pool(), acName, 0)));
    m_pNextWaypoint = ANTWorldEntity::FindEntity(TPString8::Create(TStringPools::GetTPString8Pool(), m_szNextWaypoint, 0));

    if (!m_pNextWaypoint) {
        if (m_pNextInPath) {
            m_pNextWaypoint = m_pNextInPath;
        } else if (m_iLoop == 1) {
            TStringManager::Unk80007FF0(acName + i, "1");
            m_pNextWaypoint = ANTWorldEntity::FindEntity(TPString8::Create(TStringPools::GetTPString8Pool(), acName, 0));
        }
    }

    SetInHash(0);

    if (m_pTriggerTarget)
        m_pTriggerTarget = ANTWorldEntity::FindEntity(TPString8::Create(TStringPools::GetTPString8Pool(), m_szTriggerTarget, 0));
}
