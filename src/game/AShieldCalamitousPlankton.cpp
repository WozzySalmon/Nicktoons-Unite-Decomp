// Unit 0x7F1F3E1C-0x7F1F429C: AShieldCalamitousPlankton
// (include/game/AShieldCalamitousPlankton.h).

#include <new>
// Nothing here uses it, but the original's .rodata has its
// "[ERROR] %s is to long..." after "bad_alloc" (as in AShieldCalamitousCrocker).
#include "toshi/TRenderName.h"
#include "game/AShieldCalamitousPlankton.h"
#include "game/ACalamitous.h"
#include "game/ACameraCollisionEdge.h"
#include "game/ACrockerShieldEffect.h"
#include "game/AShieldEffect.h"

TDEFINE_CLASS_NORUNTIME(AShieldCalamitousPlankton, AShield, 0x10000, 1);

extern TPString8 g_strFxPlanktonshield __asm__("g_strFxPlanktonshield");
extern const TFLOAT g_fShieldHeight __asm__("_20APropShieldGenerator.ms_fShieldHeight");

AShieldCalamitousPlankton::AShieldCalamitousPlankton(void *a_pUnk, const TVector4 &a_rcUnk)
    : AShield(g_strFxPlanktonshield, TString8("fx_planktonshieldglow", TNULL), a_pUnk, 1.0f)
{
    UpdateRadius();
    for (TINT i = 0; i < 3; i++)
        m_apEffects[i] = new ACrockerShieldEffect();
    m_vOffset = a_rcUnk;
    m_iHumCue = -1;
}

AShieldCalamitousPlankton::~AShieldCalamitousPlankton()
{
    AShieldEffect **pp = m_apEffects;
    TINT i = 3;
    do {
        AShieldEffect *p = *pp++;
        if (p)
            delete p;
    } while (--i);
}

void AShieldCalamitousPlankton::Raise()
{
    AShield::Raise();
    m_pCollision->m_iFlags = 0x80;
}

void AShieldCalamitousPlankton::Lower()
{
    AShield::Lower();
}

void AShieldCalamitousPlankton::Tick(TFLOAT a_fDeltaTime)
{
    if (m_iShieldUp == 1)
        AShield::Tick(a_fDeltaTime);
}

void AShieldCalamitousPlankton::SetPosition(const TVector4 &a_rcPosition)
{
    // The shield sits at the position plus its offset at 0x180.
    TVector4 vPosition = a_rcPosition;
    vPosition.Add(m_vOffset);
    AShield::SetPosition(vPosition);
}

void AShieldCalamitousPlankton::HandleMessage(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    if (m_iShieldUp == 0)
        return;
    const TClass *pClass = &ACalamitous::ms_oClass;
    if (((TObject *)a_pUnk)->GetClass()->IsA(pClass))
        return;
    if (HasEffectFor(a_pUnk))
        return;
    AShieldEffect *p = FindFreeEffect();
    if (!p)
        return;
    TVector4 v = m_vTranslation;
    v.y = m_fSize * g_fShieldHeight + v.y;
    p->Start(v, a_pOut, a_pUnk);
}

TFLOAT AShieldCalamitousPlankton::UnkStrippedNegOne() { return -1.0f; }
TFLOAT AShieldCalamitousPlankton::UnkStrippedZero() { return 0.0f; }
