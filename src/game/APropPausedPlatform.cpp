// Unit 0x7F14E008-0x7F14E698 (will be game/APropPausedPlatform.cpp):
// APropPausedPlatform (include/game/APropPausedPlatform.h).

#include <new>
// The original's .rodata has this header's message after "bad_alloc".
#include "toshi/TRenderName.h"
#include "game/APropPausedPlatform.h"

TDEFINE_CLASS(APropPausedPlatform, APropLift, 0x10000, 16);

APropPausedPlatform::APropPausedPlatform()
{
    m_iUnk1D0 = 1;
}

APropPausedPlatform::~APropPausedPlatform()
{
}

void APropPausedPlatform::Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2)
{
    m_iUnk170 = 1;
}

void APropPausedPlatform::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    APropPlatform::Unk7F082B5C(a_fDeltaTime);

    TUnk7F0D5074 *pEntries;
    TINT iState = m_iUnk170;
    if (iState != 1)
        return;

    TINT iUnk198 = m_iUnk198;
    pEntries = &m_oEntries;
    if (iUnk198 == 0) {
        if (m_iUnk260 == 0) {
            if (m_iUnk194 >= pEntries->Unk7F0D5074() - 1)
                m_iUnk260 = iState;
        } else if (m_iUnk260 == 1 && m_iUnk194 <= 0) {
            m_iUnk260 = iUnk198;
        }
        if (m_iUnk260 == 0) {
            if (m_iUnk194 < pEntries->Unk7F0D5074() - 1) {
                TUnk7F14E150 *pEntry = &pEntries->m_pEntries[m_iUnk194];
                m_oUnk1B0 = pEntry->m_oUnk10;
                m_iUnk194++;
                TUnk7F14E150 *pNext = &pEntries->m_pEntries[m_iUnk194];
                m_oUnk1C0 = pNext->m_oUnk10;
                Unk7F15000C(m_oUnk1B0, m_oUnk1C0, &m_vUnk1E0, pEntry->m_af20[4]);
            }
        } else if (m_iUnk260 == 1) {
            if (m_iUnk194 > 0) {
                TUnk7F14E150 *pEntry = &pEntries->m_pEntries[m_iUnk194];
                m_oUnk1B0 = pEntry->m_oUnk10;
                m_iUnk194--;
                TUnk7F14E150 *pNext = &pEntries->m_pEntries[m_iUnk194];
                m_oUnk1C0 = pNext->m_oUnk10;
                Unk7F15000C(m_oUnk1B0, m_oUnk1C0, &m_vUnk1E0, pEntry->m_af20[4]);
            }
        }
    }

    Unk7F14F90C(m_oUnk1B0, m_oUnk1C0, a_fDeltaTime);

    TUnk7F14E150 *pEntry = &pEntries->m_pEntries[m_iUnk194];
    Unk7F14FDE4(*pEntry, a_fDeltaTime);
    if (m_iUnk224 == 0)
        Unk7F14FC98(*pEntry, a_fDeltaTime);

    if (m_iUnk198 == 0) {
        if (Unk7F13F218() != TNULL) {
            ANTWorldEntity *pEntity = Unk7F13F218();
            pEntity->Unk7F08467C(this, 0);
            m_iUnk170 = 0;
        }
    }
}
