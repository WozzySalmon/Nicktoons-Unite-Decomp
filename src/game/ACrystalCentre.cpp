// Unit 0x7F1FA3A8-0x7F1FA970 (was game/Unk7F1FA3A8.cpp): ACrystalCentre
// (include/game/ACrystalCentre.h).

#include <new>
// Nothing here uses it, but the original's .rodata has its strings after
// "bad_alloc", so the file includes it or a header that does.
#include "toshi/TTextureFactory.h"
#include "game/ACrystalCentre.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "game/ARandom.h"
#include "game/AParticle.h"
#include "toshi/TMath.h"

// Pooled string (a TPString8Initialiser table fills it in).
extern TPString8 lbl_80196FFC __asm__("lbl_80196FFC");
extern const TFLOAT lbl_80198460 __asm__("lbl_80198460");
extern const TFLOAT lbl_801984D0 __asm__("lbl_801984D0");

TDEFINE_CLASS(ACrystalCentre, ACrystalIce, 0x10000, 16);

// The two words are cleared together: the effect pointer is written first,
// then the timer (as in the original constructor).
static inline void ClearEffect(TINT &a_riTimer, AParticleEmitter *&a_rpEffect)
{
    a_riTimer = 0;
    a_rpEffect = TNULL;
}

ACrystalCentre::ACrystalCentre()
{
    ClearEffect(m_iUnk1E0, m_pUnk1E4);
}

void ACrystalCentre::Unk7F1FA494(const TString8 &a_rModelName, TFLOAT a_fTime)
{
    ACrystalIce::Unk7F1FA050(a_rModelName);
    m_fUnk190 = a_fTime;
}

void ACrystalCentre::Unk7F1FB784(const TVector4 &a_rUnk1, const TVector4 &a_rUnk2)
{
    ACrystalIce::Unk7F1FB784(a_rUnk1, a_rUnk2);

    AParticleSystemGeneric *pEffect = TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(
        lbl_80196FFC, TVector4::VEC_ZERO, TVector4::VEC_NEGY, 1);
    if (pEffect != 0) {
        m_pUnk1E4 = pEffect->GetEmitter(lbl_80196FFC);
        AParticle *pObj = m_pUnk1E4->Unk7F233D80();
        if (pObj != 0) {
            TVector4 v = a_rUnk1;
            v.y += -0.02f;
            pObj->m_vUnk10 = v;

            m_mtx1A0.Unk7F2933F8(a_rUnk2, TVector4::VEC_POSX);
            TFLOAT fScale = lbl_801984D0;
            m_mtx1A0.Unk7F293358(fScale * ARandom::GetSingleton()->m_oRandom.GetFloat());
            m_mtx1A0.SetTranslation(v);
            pObj->m_pUnk6C = &m_mtx1A0;
        }
    }
    m_iUnk1E0 = 1;
}

void ACrystalCentre::Unk7F1FA680()
{
    Unk7F08461C(0);
    m_iUnk188 = 0;
    m_iUnk1E0 = 0;
    if (m_pUnk1E4 != 0) {
        m_pUnk1E4->m_pUnkC->m_pUnk0->Unk7F22CF78();
        m_pUnk1E4 = 0;
    }
}

void ACrystalCentre::Unk7F082B5C(TFLOAT a_fTime)
{
    if (m_iUnk188 == 0)
        return;

    if (m_iUnk1E0 == 2) {
        if (m_pUnk1E4 != 0 && m_pUnk1E4->Unk7F233E20() != 0)
            return;
        m_iUnk188 = 0;
        m_iUnk1E0 = 0;
        if (m_pUnk1E4 != 0) {
            m_pUnk1E4->m_pUnkC->m_pUnk0->Unk7F22CF48(0, 1);
            m_pUnk1E4 = 0;
        }
        return;
    }

    TUnk7F1E4F50 *pObj144 = &m_oUnk144;
    pObj144->Unk7F1E504C(a_fTime);
    TFLOAT fValue = pObj144->m_fUnk38;
    if (!(fValue > 0.0f)) {
        Unk7F08461C(0);
        m_iUnk1E0 = 2;
    } else {
        m_oUnkD0.m_fUnk28 = fValue;
        TUnk7F1E4F50 *pObj100 = &m_oUnk100;
        pObj100->Unk7F1E504C(a_fTime);
        TFLOAT fScaled = pObj100->m_fUnk38;
        TMath::Clip(fScaled, lbl_80198460, 1.0f);
        fScaled *= m_fUnk190;
        m_oUnkD0.m_vUnk10.Set(fScaled, fScaled, fScaled, 1.0f);
    }
    ANTWorldEntity::Unk7F082B5C(a_fTime);
}
