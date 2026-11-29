// Unit 0x7F12F818-0x7F12FBC8 (was game/Unk7F12F818.cpp): APropGlowStatic
// (include/game/APropGlowStatic.h).

#include <new>
// Nothing here uses it, but the original's .rodata has its
// "[ERROR] %s is to long..." after "bad_alloc", so the file includes it or a
// header that does.
#include "toshi/TRenderName.h"
#include "game/APropGlowStatic.h"
#include "game/TUnk7F069E78.h"
#include "game/TUnk7F059C10.h"
#include "game/ACameraCollisionEdge.h"
#include "toshi/TMath.h"

TDEFINE_CLASS(APropGlowStatic, AWorldPropStatic, 0x10000, 16);

APropGlowStatic::APropGlowStatic()
{
}

APropGlowStatic::~APropGlowStatic()
{
}

void APropGlowStatic::Unk7F0828CC(TUnk7F069E78 *a_pProperties)
{
    AWorldPropStatic::Unk7F0828CC(a_pProperties);

    if (m_pUnk20->m_iUnk38 != 0)
        m_pUnk20->m_iUnk38 |= 0x10;

    TFLOAT fMin;
    TFLOAT fMax;
    TFLOAT fChangeAcc;

    a_pProperties->Unk7F069E78(fMin, "MinGlow");
    TUnk7F1E6CA0 *pGlow = &m_oUnk110;
    a_pProperties->Unk7F069E78(fMax, "MaxGlow");
    m_fUnk128 = (fMin + fMax) * 0.5f;
    a_pProperties->Unk7F069E78(fChangeAcc, "GlowChangeAcc");
    pGlow->Unk7F1E6CB4((fMax - fMin) * 0.5f, fChangeAcc, 30.0f);

    TFLOAT fGlow = m_fUnk128 + pGlow->m_fUnk8;
    TMath::Unk7F28FC74(fGlow, 0.05f, 1.0f);
    m_oUnkD0.Unk7F059D54(fGlow);
}

void APropGlowStatic::Unk7F082B5C(TFLOAT a_fDelta)
{
    TUnk7F1E6CA0 *pGlow = &m_oUnk110;
    pGlow->Unk7F1E6DA4(a_fDelta);

    TFLOAT fGlow = m_fUnk128 + pGlow->m_fUnk8;
    TMath::Unk7F28FC74(fGlow, 0.05f, 1.0f);
    m_oUnkD0.Unk7F059D94(fGlow);
    AWorldPropStatic::Unk7F082B5C(a_fDelta);
}

TSTRIPPED TFLOAT APropGlowStatic::UnkStripped() { return -1.0f; }
