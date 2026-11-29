// Unit 0x7F1FA970-0x7F1FB0D0 (was game/Unk7F1FA970.cpp): ACrystalFire
// (include/game/ACrystalFire.h).

#include <new>
// Nothing here uses it, but the original's .rodata has its strings after
// "bad_alloc", so the file includes it or a header that does.
#include "toshi/TTextureFactory.h"
#include "game/ACrystalFire.h"
#include "game/ARandom.h"
#include "game/TUnk8019599C.h"
#include "toshi/TMatrix44.h"

extern const TFLOAT g_fHalfPi __asm__("lbl_801984CC");
extern const TFLOAT g_fTwoPi __asm__("lbl_801984D0");
extern const TFLOAT g_fUnk0 __asm__("lbl_80198460");

TDEFINE_CLASS(ACrystalFire, ACrystal, 0x10000, 16);

ACrystalFire::ACrystalFire()
    : ACrystal()
{
    m_pUnk1D0 = 0;

    m_oUnk100.Unk7F1E4F90(8.0f, 1.0f);
    m_oUnk100.Unk7F1E4F90(-2.67f, 0.0f);
    m_oUnk144.Unk7F1E4F90(-0.4f, 0.9f);
    m_oUnk144.Unk7F1E4F90(-3.6f, 0.0f);
}

void ACrystalFire::Unk7F1FA050()
{
    ACrystal::Unk7F1FA050();
    Unk7F082B04(TVector4(0.4f, 0.3f, 0.4f, 1.0f));
}

void ACrystalFire::Unk7F1FAB30(const TVector4 &a_rcVec, const TVector4 &a_rcDirection, const TVector4 &a_rcUp,
                               AParticle *a_pParticle)
{
    TVector4 vPosition(a_rcVec);
    TMatrix44 oTransform;

    vPosition.y += -0.02f;
    oTransform.GetTranslation() = vPosition;
    oTransform.Unk7F2933F8(a_rcDirection, a_rcUp);
    oTransform.Unk7F293218(-g_fHalfPi);

    Unk7F083FF4(oTransform);
    Unk7F1FA0E4();

    m_pUnk1D0 = a_pParticle;
    a_pParticle->m_vUnk10 = vPosition;
    m_oUnk190.Unk7F2933F8(a_rcDirection, TVector4::VEC_POSX);
    const TFLOAT fTwoPi = g_fTwoPi;
    TRandom *pRandom = &ARandom::GetSingleton()->m_oRandom;
    m_oUnk190.Unk7F293358(fTwoPi * pRandom->GetFloat());
    m_oUnk190.GetTranslation() = vPosition;
    a_pParticle->m_pUnk6C = &m_oUnk190;

    TUnk8019599CInner *pUnk34 = TUnk8019599C::ms_pSingleton->m_pUnk34;
    TFLOAT fMin = pUnk34->m_fUnkEC;
    TFLOAT fMax = pUnk34->m_fUnkF0;
    m_fUnk1D4 = fMin + (fMax - fMin) * ARandom::GetSingleton()->m_oRandom.GetFloat();
}

void ACrystalFire::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    if (m_iUnk188) {
        TUnk7F1E4F50 *pUnk144 = &m_oUnk144;

        pUnk144->Unk7F1E504C(a_fDeltaTime);
        TFLOAT fValue = pUnk144->m_fUnk38;
        if (!(fValue > 0.0f)) {
            m_iUnk188 = 0;
            Unk7F08461C(0);
            AParticle *pParticle = m_pUnk1D0;
            pParticle->Reset();
            m_pUnk1D0 = 0;
        } else {
            m_oUnkD0.m_fUnk28 = fValue;
            AParticle *pParticle = m_pUnk1D0;

            TUINT32 uiColour = pParticle->m_uiColour;
            TINT iR = (TUINT8)(uiColour >> 24);
            TINT iG = (TUINT8)(uiColour >> 16);
            TINT iB = (TUINT8)(uiColour >> 8);

            pParticle->m_uiColour = (TUINT32)TINT(TFLOAT(iR) * (1.0f / 255.0f) * 255.0f) << 24 |
                                    (TUINT32)TINT(TFLOAT(iG) * (1.0f / 255.0f) * 255.0f) << 16 |
                                    (TUINT32)TINT(TFLOAT(iB) * (1.0f / 255.0f) * 255.0f) << 8 |
                                    (TUINT32)TINT(fValue * 255.0f);

            pUnk144->Unk7F1E504C(a_fDeltaTime);
            TFLOAT fColour = pUnk144->m_fUnk38 * m_fUnk1D4;
            if (!(g_fUnk0 <= fColour))
                fColour = g_fUnk0;
            m_oUnkD0.m_vUnk10.Set(fColour, fColour, fColour, 1.0f);
            pParticle->m_fUnk5C = fColour;
        }
        ANTWorldEntity::Unk7F082B5C(a_fDeltaTime);
    }
}
