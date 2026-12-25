#include <new>
#include "game/AShieldPopper.h"
#include "game/ACameraCollisionEdge.h"
#include "game/AAnimatableObject.h"
#include "game/AModelInstance.h"
#include "game/AEnemy.h"
#include "toshi/TString8.h"
#include "toshi/TRef.h"

TDEFINE_CLASS_NORUNTIME(AShieldPopper, AShield, 0x10000, 1);

// The pooled name of all the popper shields (an sdata TPString8) and the
// sdata2 constants the original loads by address.
extern TPString8 g_strFxVladshield __asm__("g_strFxVladshield");
extern const TFLOAT g_fShieldHeight __asm__("_20APropShieldGenerator.ms_fShieldHeight");
extern const TFLOAT g_fShieldRaisedOpacity __asm__("g_fShieldRaisedOpacity");

AShieldPopper::AShieldPopper(void *a_pOwner)
    : AShield(g_strFxVladshield, "fx_vladshieldglow", a_pOwner, 1.4f)
{
    for (TINT i = 0; i < 3; i++)
        m_apEffects[i] = new APopperShieldEffect();
    m_iHumCue = 0xA0;
}

AShieldPopper::~AShieldPopper()
{
    AShieldEffect **pp = m_apEffects;
    TINT i = 3;
    do {
        AShieldEffect *p = *pp++;
        if (p)
            delete p;
    } while (--i);
}

void AShieldPopper::Raise()
{
    AShield::Raise();
    m_iShieldUp = 1;
    SetVisible(1);
    m_pCollision->m_iFlags = 0x80;

    {
        TRef<AModelInstance> oRef(m_pAnimatable->GetModelRef());
        oRef->SetOpacity(g_fShieldRaisedOpacity);
    }

    TVector4 oVec;
    ((APlayerEntity *)m_pProtected)->GetPosition(oVec);
    SetPosition(oVec);
    m_pModel168->SetVisible(1);
    SetInHash(1);
}

void AShieldPopper::Lower()
{
    if (m_iShieldUp != 0)
        AShield::Lower();
}

void AShieldPopper::HandleMessage(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    if (m_iShieldUp == 0)
        return;

    AEnemy *pOwner = (AEnemy *)((char *)m_pProtected - 0x10);
    if (pOwner->Stun((TINT)a_pUnk, a_iUnk, (TINT)a_pOut, 0) != 0) {
        Lower();
        return;
    }
    if (HasEffectFor(a_pUnk) != 0)
        return;
    AShieldEffect *pEffect = FindFreeEffect();
    if (pEffect) {
        TVector4 oVec = m_vTranslation;
        oVec.y += g_fShieldHeight * 1.4f;
        pEffect->Start(oVec, a_pOut, a_pUnk);
    }
}

void AShieldPopper::Tick(TFLOAT a_fDeltaTime)
{
    if (m_iShieldUp != 0)
        AShield::Tick(a_fDeltaTime);
}

void AShieldPopper::SetPosition(const TVector4 &a_rcPosition)
{
    AShield::SetPosition(a_rcPosition);
}

TFLOAT AShieldPopper::UnkStrippedNegativeOne()
{
    return -1.0f;
}
