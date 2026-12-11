// Unit 0x7F1AB5C4-0x7F1ABBCC: AWaypointEntity (include/game/AWaypointEntity.h).

#include <new>
#include "game/TUnk7F20EFA4.h"
#include "game/AWaypointEntity.h"
#include "game/TUnk7F069E78.h"
#include "toshi/TStringManager.h"
#include "toshi/TUtil.h"

TDEFINE_CLASS(AWaypointEntity, ANTWorldEntity, 0x10000, 16);

AWaypointEntity::AWaypointEntity()
{
    m_pUnkD0 = TNULL;
    m_iUnkD4 = 0;
    m_pUnkD8 = TNULL;
    m_pUnkDC = TNULL;
}

AWaypointEntity::~AWaypointEntity()
{
}

void AWaypointEntity::Unk7F0828CC(TUnk7F069E78 *a_pProperties)
{
    ANTWorldEntity::Unk7F0828CC(a_pProperties);
    m_iUnkD4 = 0;
    a_pProperties->Unk7F069CC4(m_iUnkD4, "Loop");
    a_pProperties->Unk7F069ED8(m_szUnkD8, "NextWaypoint");
    a_pProperties->Unk7F069ED8(m_szUnkDC, "TriggerTarget");
}

void AWaypointEntity::Unk7F084654()
{
    TINT i;
    const TCHAR *szName;
    {
        TPString8 oName;
        oName = m_strUnkB4;
        i = oName.GetString8().Length();
    }
    {
        TPString8 oName;
        oName = m_strUnkB4;
        szName = oName.GetString8().m_pBuffer;
    }

    TCHAR acName[0x100];

    TINT iLast = -1;

    for (; i > 1; i--) {
        TUINT8 c = szName[i];
        if ((TUINT)(c - '1') <= 8)
            break;
        if (c != '0')
            continue;
        if ((TUINT)((TUINT8)szName[i - 1] - '1') > 8) {
            iLast = i;
            continue;
        }
        break;
    }

    TStringManager::Unk80007FF0(acName, "%s", szName + i);
    TINT iNumber = TStringManager::String8ToInt(acName);
    TUtil::MemCopy(acName, szName, i + 1);

    if (iNumber + 1 > 9 && iLast != -1)
        i--;

    TStringManager::Unk80007FF0(acName + i, "%d", iNumber + 1);

    m_pUnkD0 = static_cast<AWaypointEntity *>(ANTWorldEntity::Unk7F0835F0(TPString8::Create(TUnk80196050::GetTPString8Pool(), acName, 0)));
    m_pUnkD8 = ANTWorldEntity::Unk7F0835F0(TPString8::Create(TUnk80196050::GetTPString8Pool(), m_szUnkD8, 0));

    if (!m_pUnkD8) {
        if (m_pUnkD0) {
            m_pUnkD8 = m_pUnkD0;
        } else if (m_iUnkD4 == 1) {
            TStringManager::Unk80007FF0(acName + i, "1");
            m_pUnkD8 = ANTWorldEntity::Unk7F0835F0(TPString8::Create(TUnk80196050::GetTPString8Pool(), acName, 0));
        }
    }

    Unk7F0823C4(0);

    if (m_pUnkDC)
        m_pUnkDC = ANTWorldEntity::Unk7F0835F0(TPString8::Create(TUnk80196050::GetTPString8Pool(), m_szUnkDC, 0));
}
