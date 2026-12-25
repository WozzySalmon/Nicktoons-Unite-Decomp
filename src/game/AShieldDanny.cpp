// Unit 0x7F1F0074-0x7F1F0768: AShieldDanny (include/game/AShieldDanny.h).
// The small shield effects it creates live in the AShieldBob unit just after
// this one (AShieldGhostEffect::AShieldGhostEffect and AShieldImpactEffect::AShieldImpactEffect).

#include <new>
#include "game/AShieldDanny.h"
#include "game/AShieldImpactEffect.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AWeaponWaterSprayImpl.h"
// The original unit has the two inline TRenderName strings from this header.
#include "toshi/TTextureFactory.h"
#include "toshi/TMatrix44.h"

extern const TFLOAT g_fShieldHeight __asm__("_20APropShieldGenerator.ms_fShieldHeight");
extern const TFLOAT g_fPi;
// The shield's pooled name, passed to AShield's constructor.
extern TPString8 g_strFxDpshield __asm__("g_strFxDpshield");
// The pooled name of the effect OnShieldBroken starts.
extern TPString8 g_strShieldBreakDanny __asm__("g_strShieldBreakDanny");

TDEFINE_CLASS_NORUNTIME(AShieldDanny, AShield, 0x10000, 1);

AShieldDanny::AShieldDanny(void *a_pUnk)
    : AShield(g_strFxDpshield, TString8("fx_dpshieldglow", TNULL), a_pUnk, 1.0f)
{
    AShieldGhostEffect *p0 = &m_aGhost[0];
    AShieldGhostEffect *p1 = &m_aGhost[1];
    AShieldGhostEffect *p2 = &m_aGhost[2];
    AShieldEffect **pp = m_apEffects;
    AShieldEffect **ppEnd = pp + 2;
    do {
        *pp = new AShieldImpactEffect(1.0f);
        pp++;
    } while ((TINT)pp <= (TINT)ppEnd);


    TMatrix44 oMatrix = TMatrix44::IDENTITY;
    p0->SetUp(oMatrix, 0.0f, 1.0f);
    oMatrix = TMatrix44::IDENTITY;
    oMatrix.RotateZ2(g_fPi * (1.0f / 3.0f));
    oMatrix.RotateX2(2.0f * g_fPi * (1.0f / 3.0f));
    p1->SetUp(oMatrix, 1.0f / 3.0f, 1.0f);
    oMatrix = TMatrix44::IDENTITY;
    oMatrix.RotateZ2(2.0f * g_fPi * (1.0f / 3.0f));
    oMatrix.RotateX2(g_fPi * (-2.0f / 3.0f));
    p2->SetUp(oMatrix, 2.0f / 3.0f, 1.0f);
    m_iHumCue = 0x43;
}

AShieldDanny::~AShieldDanny()
{
    AShieldEffect **pp = m_apEffects;
    TINT i = 3;
    do {
        AShieldEffect *p = *pp++;
        if (p)
            delete p;
    } while (--i);
}

void AShieldDanny::Raise()
{
    AShield::Raise();
    TVector4 oVec = m_vTranslation;
    oVec.y += g_fShieldHeight;
    for (TINT i = 0; i < 3; i++)
        m_aGhost[i].Start(oVec);
}

void AShieldDanny::Lower()
{
    if (m_iShieldUp != 0) {
        AShield::Lower();
        for (TINT i = 0; i < 3; i++)
            m_aGhost[i].Stop();
    }
}

void AShieldDanny::Tick(TFLOAT a_fDeltaTime)
{
    if (m_iShieldUp != 0) {
        AShield::Tick(a_fDeltaTime);
        for (TINT i = 0; i < 3; i++)
            m_aGhost[i].Update(a_fDeltaTime);
    }
}

void AShieldDanny::SetPosition(const TVector4 &a_rcPosition)
{
    AShield::SetPosition(a_rcPosition);
    TVector4 oVec = a_rcPosition;
    oVec.y += g_fShieldHeight;
    for (TINT i = 0; i < 3; i++)
        m_aGhost[i].SetPosition(oVec);
}

void AShieldDanny::OnShieldBroken(const TVector4 &a_rPosition, const TVector4 &a_rDirection)
{
    AShield::OnShieldBroken(a_rPosition, a_rDirection);
    void *pEffect = AParticleManager::ms_pSingleton->StartEffect(g_strShieldBreakDanny, a_rPosition,
                                                              a_rDirection, TTRUE);
    if (pEffect) {
        AParticleEmitter *pObj = ((AParticleSystemGeneric *)pEffect)->GetEmitter(g_strShieldBreakDanny);
        pObj->EmitCount(pObj->m_pData->m_pType->m_iNumToPreEmit);
    }
}
