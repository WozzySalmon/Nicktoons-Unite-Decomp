// Unit 0x7F147AEC-0x7F1483B4: APickupSolid (include/game/APickupSolid.h).
// A solid pickup that counts down a short-lived ribbon-particle effect on its
// owner; its slot-11 update starts and stops the effect.

#include <new>
// Nothing here uses them, but the original's .rodata has these strings after
// "bad_alloc", so the file includes it or a header that does.
#include "toshi/TTextureFactory.h"
#include "toshi/TMath.h"
#include "game/APickupSolid.h"
#include "game/ACollisionManager2.h"
#include "game/TUnk800A6170.h"

inline const TCHAR *TUnk800A6170::UnkStripped1() { return "ribbon_particles"; }
inline const TCHAR *TUnk800A6170::UnkStripped2() { return "interp_ribbon_particles"; }

#include "game/AAnimationBreakpointParticles.h"
#include "game/TUnk8019599C.h"
#include "game/TUnk80195D40.h"

TDEFINE_CLASS(APickupSolid, APickup2, 0x10000, 16);

APickupSolid::APickupSolid(TINT a_iUnk160, const TString8 &a_rName, TFLOAT a_fUnk110)
    : APickup2(a_iUnk160, a_rName, 0, a_fUnk110)
    , m_pUnk180(TNULL)
    , m_iUnk184(0)
    , m_iUnk188(1)
    , m_fUnk18C(3.0f)
    , m_fUnk190(0.0f)
    , m_fUnk194(0.0f)
    , m_iUnk198(5)
{
    TUnk80195D40::ms_pSingleton->Unk7F1D947C(this, 0.5f);
}

void APickupSolid::Unk7F142384()
{
    m_pUnk180 = TNULL;
    m_iUnk184 = 0;
    m_iUnk188 = 1;
    m_fUnk18C = 3.0f;
    m_fUnk190 = 0.0f;
    m_fUnk194 = 0.0f;
    m_iUnk198 = 5;
    if (m_oUnkD0.Unk2C())
        m_oUnkD0.m_fUnk28 = 1.0f;
    APickup2::Unk7F142384();
}

void APickupSolid::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    if (m_iUnk158 != 0)
        return;

    ANTWorldEntity::Unk7F082B5C(a_fDeltaTime);
    if ((m_ucUnkB8 & 0x10) != 0 || m_iUnk130 == 2) {
        TMatrix44 oTransform = Unk7F083F24();
        oTransform.Unk7F2932B8(a_fDeltaTime);
        Unk7F083FF4(oTransform);
        APickup2::Unk7F082B5C(a_fDeltaTime);
    }
    if (m_iUnk184 == 1) {
        m_fUnk190 -= a_fDeltaTime;
        if (m_fUnk190 <= 0.0f) {
            switch (m_iUnk130) {
            case 0:
                m_iUnk130 = 3;
                break;
            case 3:
                Unk7F147EC4(a_fDeltaTime);
                break;
            }
        }
    }
    Unk7F148004();
}

void APickupSolid::Unk7F1429D8(ACollisionManager2 *a_pUnk, const TVector4 &a_rOffset)
{
    APickup2::Unk7F1429D8(a_pUnk, a_rOffset);
    Unk7F148100();
}

void APickupSolid::Unk7F1428AC()
{
    APickup2::Unk7F1428AC();
    Unk7F148220();
}

void APickupSolid::Unk7F142F50()
{
    Unk7F148220();
}

void APickupSolid::Unk7F147E90()
{
    TUnk8019599CEntry *pUnk2C = TUnk8019599C::ms_pSingleton->m_pUnk2C;
    TINT iUnk184 = 1;
    m_iUnk184 = iUnk184;
    TFLOAT fUnk08 = pUnk2C->m_fUnk08;
    m_fUnk18C = fUnk08;
    m_fUnk190 = fUnk08;
    m_iUnk198 = pUnk2C->m_iUnk0C;
    m_fUnk194 = 0.1f;
}

void APickupSolid::Unk7F147EC4(TFLOAT a_fDeltaTime)
{
    if (m_iUnk198 > 0) {
        m_fUnk194 -= a_fDeltaTime;
        if (m_iUnk188 != 0) {
            if (m_oUnkD0.Unk2C())
                m_oUnkD0.m_fUnk28 = 1.0f;
            if (m_fUnk194 <= 0.0f) {
                m_iUnk188 = 0;
                m_fUnk194 = 0.1f;
            }
        } else {
            if (m_oUnkD0.Unk2C())
                m_oUnkD0.m_fUnk28 = 0.1f;
            if (m_fUnk194 <= 0.0f) {
                m_iUnk188 = 1;
                m_fUnk194 = 0.1f;
                m_iUnk198--;
            }
        }
    } else {
        Unk7F08461C(0);
        Unk7F0823C4(TFALSE);
        Unk7F1423E4();
    }
}

void APickupSolid::Unk7F148004()
{
    if (m_pUnk180 == TNULL)
        return;

    TFLOAT fScale = m_vUnk120.Magnitude() * 0.1f;
    m_pUnk180->Unk7F22BE9C(TMath::Min(fScale, 1.0f));

    TVector4 vPos = Unk7F0847A8();
    m_pUnk180->m_vUnk10 = vPos;
    TMatrix44 oTransform = Unk7F083F24();
    m_pUnk180->m_vUnk90 = oTransform.AsBasisVector4(BASISVECTOR_RIGHT);
}

void APickupSolid::Unk7F148100()
{
    TUnk800A6170Effect *pEffect = (TUnk800A6170Effect *)TUnk7F21D4E8::ms_pSingleton->Unk7F21D3C0("interp_ribbon_particles", TFALSE);
    if (pEffect == TNULL)
        return;

    pEffect->Unk7F2218E0(TUnk7F21D4E8::ms_pSingleton->Unk7F21D230("ghost_guard_batton"));
    pEffect->Unk7F22A928(0x64);
    pEffect->Unk7F22B778(1, TTRUE);
    TUnk8019599C *pSingleton = TUnk8019599C::ms_pSingleton;
    pEffect->m_fUnk60 = 1.0f / pSingleton->m_pUnk34->m_fUnk18C;
    Unk7F0827A0();
    TFLOAT fRadius = m_fUnk80 * 1.6f;
        pEffect->m_fUnk64 = fRadius * 0.5f;
    pEffect->Unk7F229B7C(1.0f / 60.0f);
    pEffect->m_uUnk74 = 7;
    pEffect->m_uUnk76 = 5;
    pEffect->m_uUnk7C = 0xF4E92BFF;
    m_pUnk180 = pEffect;
    Unk7F148004();
}

void APickupSolid::Unk7F148220()
{
    if (m_pUnk180 != TNULL) {
        m_pUnk180->Unk7F229B44();
        m_pUnk180 = TNULL;
    }
}
