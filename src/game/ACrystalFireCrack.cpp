// Unit 0x7F1FB0D0-0x7F1FB584 (was game/Unk7F1FB0D0.cpp):
// ACrystalFireCrack (include/game/ACrystalFireCrack.h).
// It is a crystal that builds up and collapses: two keyframed values drive
// its scale/fade, and it asks its owner to spawn crack effects.

#include <new>
// Nothing here uses it, but the original's .rodata has its strings after
// "bad_alloc", so the file includes it or a header that does.
#include "toshi/TTextureFactory.h"
#include "game/ACrystalFireCrack.h"
#include "toshi/TMatrix44.h"
#include "game/AModelInstance.h"

extern const TFLOAT g_fHalfPi __asm__("lbl_801984CC");

TDEFINE_CLASS(ACrystalFireCrack, ACrystal, 0x10000, 16);

ACrystalFireCrack::ACrystalFireCrack()
    : ACrystal(0.0f, 1.0f)
{
    m_oUnk100.Unk7F1E4F90(8.0f, 1.0f);
    m_oUnk100.Unk7F1E4F90(-0.75f, 0.0f);
    m_oUnk144.Unk7F1E4F90(-1.0f, 0.0f);
}

void ACrystalFireCrack::Unk7F1FA050(const TString8 &a_rModelName)
{
    ACrystal::Unk7F1FA050(a_rModelName);
    Unk7F082B04(TVector4(0.4f, 0.3f, 0.4f, 1.0f));
}

void ACrystalFireCrack::Unk7F1FB274(const TVector4 &a_rcVec, const TVector4 &a_rcDirection, const TVector4 &a_rcUp)
{
    TUnk7F059C10 *pMesh = &m_oUnkD0;
    TVector4 vPosition(a_rcVec);
    TMatrix44 oTransform;

    vPosition.y += -0.03f;
    oTransform.GetTranslation() = vPosition;
    oTransform.Unk7F2933F8(a_rcDirection, a_rcUp);
    oTransform.Unk7F293218(-g_fHalfPi);

    Unk7F083FF4(oTransform);
    pMesh->m_pUnk2C->Unk7F05CFAC(0.0f, 0, 0.0f, 0);
    pMesh->m_pUnk2C->Unk7F05CFAC(0.5f, 0, 0.0f, 0);
    Unk7F1FA0E4();
}

void ACrystalFireCrack::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    if (m_iUnk188) {
        TUnk7F1E4F50 *pUnk144 = &m_oUnk144;
        TUnk7F1E4F50 *pUnk100 = &m_oUnk100;

        pUnk144->Unk7F1E504C(a_fDeltaTime);
        m_oUnkD0.m_fUnk28 = pUnk144->m_fUnk38;

        pUnk100->Unk7F1E504C(a_fDeltaTime);
        TFLOAT fValue = pUnk100->m_fUnk38;
        if (!(fValue > 0.0f)) {
            m_iUnk188 = 0;
            Unk7F08461C(0);
        } else {
            m_oUnkD0.m_vUnk10.Set(fValue, 1.0f, 1.0f, 1.0f);
        }
        ANTWorldEntity::Unk7F082B5C(a_fDeltaTime);
    }
}
