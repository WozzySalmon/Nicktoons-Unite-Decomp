// Unit 0x7F1F1F3C-0x7F1F2734: AShieldVlad (include/game/AShieldVlad.h).
// The other three shield-glow handles and the impact effect AShieldVlad
// allocates are in game/AShieldGhostEffect.cpp; AShieldBob's impact effect is the
// unit before this one (game/ABobShieldImpact.cpp).

#include <new>
// AShieldVlad.h's stripped inline writes the empty string just after
// "bad_alloc", as in the original's .rodata.
#include "game/AShieldVlad.h"
#include "toshi/TRenderName.h" // its unused inline SetName writes "[ERROR] ..."
#include "game/ACameraCollisionEdge.h"
#include "game/AParticleManager.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "game/AParticle.h"
#include "game/AShieldEffect.h"
#include "game/AShieldImpactEffect.h"
#include "game/ABobShieldImpact.h"

TDEFINE_CLASS_NORUNTIME(AShieldVlad, AShield, 0x10000, 1);

AShieldVlad::AShieldVlad(TINT a_iUnk, TFLOAT a_fLevel)
    : AShield(g_strFxVladshield, TString8("fx_vladshieldglow", TNULL), (void *)a_iUnk, a_fLevel)
{
    AShieldGhostEffect *pGhost0 = m_aGhostEffects;
    AShieldGhostEffect *pGhost1 = m_aGhostEffects + 1;
    AShieldGhostEffect *pGhost2 = m_aGhostEffects + 2;
    AShieldEffect **pp = m_apEffects;
    AShieldEffect **ppEnd = m_apEffects + 2;
    do {
        *pp = new AShieldImpactEffect(a_fLevel);
        pp++;
    } while ((TINT)pp <= (TINT)ppEnd);

    TMatrix44 m;
    m = TMatrix44::IDENTITY;
    pGhost0->SetModel(TString8("fx_vladshieldghost", TNULL));
    pGhost0->SetUp(m, 0.0f, a_fLevel);

    m = TMatrix44::IDENTITY;
    m.RotateZ2(g_fPi * 0.33333334f);
    m.RotateX2(2.0f * g_fPi * 0.33333334f);
    pGhost1->SetModel(TString8("fx_vladshieldghost", TNULL));
    pGhost1->SetUp(m, 0.33333334f, a_fLevel);

    m = TMatrix44::IDENTITY;
    m.RotateZ2(2.0f * g_fPi * 0.33333334f);
    m.RotateX2(g_fPi * -0.66666669f);
    pGhost2->SetModel(TString8("fx_vladshieldghost", TNULL));
    pGhost2->SetUp(m, 0.66666669f, a_fLevel);
    m_iHumCue = 0x43;
}

AShieldVlad::~AShieldVlad()
{
    AShieldEffect **pp = m_apEffects;
    TINT i = 3;
    do {
        AShieldEffect *p = *pp++;
        if (p)
            delete p;
    } while (--i);
}

void AShieldVlad::Raise()
{
    AShield::Raise();
    m_pCollision->m_iFlags = 0x80;
    TVector4 v = m_vTranslation;
    v.y += m_fSize * APropShieldGenerator::ms_fShieldHeight;
    for (TINT i = 3; i; i--)
        m_aGhostEffects[3 - i].Start(v);
}

void AShieldVlad::Lower()
{
    if (m_iShieldUp != 0) {
        AShield::Lower();
        for (TINT i = 3; i; i--)
            m_aGhostEffects[3 - i].Stop();
    }
}

void AShieldVlad::HandleMessage(void *a_pSender, TINT a_iMessage, TVector4 *a_pPosition)
{
    if (m_iShieldUp != 0 && !HasEffectFor(a_pSender)) {
        AShieldEffect *pEffect = FindFreeEffect();
        if (pEffect != TNULL) {
            TVector4 v = m_vTranslation;
            v.y += m_fSize * APropShieldGenerator::ms_fShieldHeight;
            pEffect->m_iHitSound = ((TUINT32)(a_iMessage - 0x1D) <= 2) ? 0xAB : 0x44;
            pEffect->Start(v, a_pPosition, a_pSender);
        }
    }
}

void AShieldVlad::Tick(TFLOAT a_fDeltaTime)
{
    if (m_iShieldUp != 0) {
        AShield::Tick(a_fDeltaTime);
        for (TINT i = 3; i; i--)
            m_aGhostEffects[3 - i].Update(a_fDeltaTime);
    }
}

void AShieldVlad::SetPosition(const TVector4 &a_rcPosition)
{
    AShield::SetPosition(a_rcPosition);
    TVector4 v = a_rcPosition;
    v.y += m_fSize * APropShieldGenerator::ms_fShieldHeight;
    for (TINT i = 3; i; i--)
        m_aGhostEffects[3 - i].SetPosition(v);
}

void AShieldVlad::OnShieldBroken(const TVector4 &a_rPosition, const TVector4 &a_rDirection)
{
}

TFLOAT AShieldVlad::UnkStripped2()
{
    return -1.0f;
}
