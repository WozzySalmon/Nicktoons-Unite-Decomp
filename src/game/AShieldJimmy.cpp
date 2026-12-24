// game/AShieldJimmy.cpp (0x7F1EDFF8-0x7F1EE4F8, was game/Unk7F1EDFF8.cpp):
// AShieldJimmy (include/game/AShieldJimmy.h). The effect classes before it
// are game/AShieldEffect.cpp and game/AJimmyShieldImpact.cpp.

#include <new>
// The original has TRenderName's "" and "[ERROR] ..." and the two HAL names
// from TTextureFactory.h after "bad_alloc".
#include "toshi/TTextureFactory.h"
#include "toshi/TMemory.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AShieldJimmy.h"
#include "game/ASoundManager.h"
#include "game/ACameraCollisionEdge.h"
#include "game/AModelManager.h"
#include "game/AWeaponWaterSprayImpl.h"

// The effect base's vtable also doubles as its empty model name.
extern TPString8 g_strFxJnshield __asm__("g_strFxJnshield");
extern TPString8 g_strShieldBreakJimmy __asm__("g_strShieldBreakJimmy");
extern AModelManager *lbl_801958A0 __asm__("lbl_801958A0");
extern const TFLOAT lbl_80198384 __asm__("lbl_80198384");
extern const TFLOAT lbl_801984C8 __asm__("lbl_801984C8");


TDEFINE_CLASS_NORUNTIME(AShieldJimmy, AShield, 0x10000, 1);

AShieldJimmy::AShieldJimmy(void *a_pUnk, TFLOAT a_fUnk)
    : AShield(g_strFxJnshield, TString8("fx_jnshieldglow", TNULL), a_pUnk, a_fUnk)
{
    for (TINT i = 0; i < 3; i++)
        m_apEffects[i] = new AJimmyShieldImpact();

    for (TINT i = 0; i < 3; i++)
        m_aTurningEffects[i].SetPhase(i);

    m_iUnk170 = 0x40;
}

AShieldJimmy::~AShieldJimmy()
{
    AShieldEffect **pp = m_apEffects;
    TINT i = 3;
    do {
        AShieldEffect *p = *pp++;
        if (p)
            delete p;
    } while (--i);
}

void AShieldJimmy::Raise()
{
    AShield::Raise();
    TVector4 v = m_vTranslation;
    v.y += lbl_80198384;
    for (TINT i = 0; i < 3; i++)
        m_aTurningEffects[i].Start(v);
}

void AShieldJimmy::Lower()
{
    if (m_iShieldUp) {
        AShield::Lower();
        for (TINT i = 0; i < 3; i++)
            m_aTurningEffects[i].Stop();
    }
}

void AShieldJimmy::Tick(TFLOAT a_fDeltaTime)
{
    if (m_iShieldUp) {
        AShield::Tick(a_fDeltaTime);
        for (TINT i = 0; i < 3; i++)
            m_aTurningEffects[i].Update(a_fDeltaTime);
    }
}

void AShieldJimmy::SetPosition(const TVector4 &a_rcPosition)
{
    AShield::SetPosition(a_rcPosition);
    TVector4 v = a_rcPosition;
    v.y += lbl_80198384;
    for (TINT i = 0; i < 3; i++)
        m_aTurningEffects[i].SetPosition(v);
}

void AShieldJimmy::OnShieldBroken(const TVector4 &a_rcPosition, const TVector4 &a_rcDirection)
{
    AShield::OnShieldBroken(a_rcPosition, a_rcDirection);
    void *pEffect = AParticleManager::ms_pSingleton->StartEffect(g_strShieldBreakJimmy, a_rcPosition,
                                                              a_rcDirection, TTRUE);
    if (pEffect) {
        AParticleEmitter *pObj = ((AParticleSystemGeneric *)pEffect)->GetEmitter(g_strShieldBreakJimmy);
        pObj->EmitCount(pObj->m_pData->m_pType->m_iNumToPreEmit);
    }
}
