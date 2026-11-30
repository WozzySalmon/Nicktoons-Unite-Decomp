// Unit 0x7F1483B4-0x7F14934C: APickupSphere (include/game/APickupSphere.h).
// The parent of the small and mega pickups: it follows a moving translation,
// spins and scales two named models and runs a shared particle effect.

#include <new>
// Nothing here uses them, but the original's .rodata has these strings after
// "bad_alloc", so the file includes it or a header that does.
#include "toshi/TTextureFactory.h"
#include "game/APickupSphere.h"
#include "game/AWeaponGhostPhaseableImpl.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "game/AParticle.h"

TDEFINE_CLASS_NORUNTIME(APickupSphere, APickup2, 0x10000, 1);

// The effect and its users are shared by all the spheres in the game.
extern TUnk7F22CE88Obj *lbl_80195BC8 __asm__("lbl_80195BC8");
extern TINT lbl_80195BCC __asm__("lbl_80195BCC");
extern TPString8 lbl_80196F40 __asm__("lbl_80196F40");

// A free helper in game/Unk7F0CDF68.cpp: the word at a_pUnk differs from
// a_iUnk. The pickup passes the address of each model pointer.

APickupSphere::APickupSphere(TINT a_iUnk160, const TString8 &a_rName, const TString8 &a_rName2,
                             const TString8 &a_rName3, const TVector4 &a_rVector,
                             TFLOAT a_fUnk1, TFLOAT a_fUnk2, TFLOAT a_fUnk3, TFLOAT a_fUnk4,
                             TFLOAT a_fUnk5, TFLOAT a_fUnk6, TFLOAT a_fUnk7, TFLOAT a_fUnk8)
    : APickup2(a_iUnk160, a_rName, 1, a_fUnk4)
    , m_oUnk188(a_fUnk2, a_fUnk3, 30.0f)
    , m_oUnk1A0()
    , m_fUnk220(a_fUnk1)
    , m_fUnk224(a_fUnk5)
    , m_fUnk228(a_fUnk6)
    , m_fUnk22C(a_fUnk7)
    , m_fUnk230(a_fUnk8)
    , m_iUnk234(1)
{
    m_aUnk180[0] = lbl_801958A0->Unk7F05F25C(a_rName2);
    if (a_rName3.m_iExcessLen != 0)
        m_aUnk180[1] = lbl_801958A0->Unk7F05F25C(a_rName3);

    for (TINT i = 0; i < 2; i++) {
        AModelInstance *pModel = m_aUnk180[i].Get();
        if (pModel != TNULL) {
            pModel->Unk7F05BBDC(TMatrix44::IDENTITY);
            pModel->m_uiUnk14 |= 0x10;
            pModel->Unk7F05C010(1);
            pModel->Unk7F05C808();
            pModel->Unk7F05CD80(1);
        }
    }
    m_oUnk1A0.Unk7F1E8F20(a_rVector, 1.4f, 0.67f);
    m_oUnk1A0.Unk7F1E9388(1.0f);
}

APickupSphere::~APickupSphere()
{
    lbl_80195BC8 = TNULL;
    lbl_80195BCC = 0;
    for (TINT i = 0; i < 2; i++) {
        AModelInstance *pModel = m_aUnk180[i].Get();
        m_aUnk180[i] = TNULL;
        if (pModel != TNULL)
            lbl_801958A0->Unk7F05F410(pModel);
    }
}

void APickupSphere::Unk7F142384()
{
    if (m_iUnk234 != 0)
        return;

    m_iUnk234 = 1;
    APickup2::Unk7F142384();
    m_aUnk180[0]->Unk7F05C010(1);
    if (Unk7F0D11F4(0, &m_aUnk180[1]))
        m_aUnk180[1]->Unk7F05C010(1);
    m_oUnk188.Unk7F1E6CE4();

    if ((m_ucUnkB8 & 0x10) != 0) {
        TBOOL bUnk = (m_oUnk1A0.m_iUnk00 != TNULL) ? TTRUE : TFALSE;
        if (bUnk == 0) {
            if (lbl_80195BC8 == TNULL) {
                TUnk7F22CE88Obj *pEffect = (TUnk7F22CE88Obj *)TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(
                    lbl_80196F40, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
                if (pEffect == TNULL) {
                    m_iUnk234 = 0;
                    return;
                }
                lbl_80195BC8 = pEffect->Unk7F22CE88Ex(lbl_80196F40);
            }
            lbl_80195BCC++;
            AParticle *pParticle = lbl_80195BC8->Unk7F233D80();
            if (pParticle != TNULL) {
                pParticle->m_fUnk5C = m_fUnk220;
                m_oUnk1A0.Unk7F1E8F50(pParticle);
            }
        }
        Unk7F148C64(0.0f);
    }
}

void APickupSphere::Unk7F1423E4()
{
    if (m_iUnk234 == 0)
        return;

    m_iUnk234 = 0;
    APickup2::Unk7F1423E4();
    m_aUnk180[0]->Unk7F05C010(0);
    m_aUnk180[0]->Unk7F05BEC0(m_vUnk140);
    if (Unk7F0D11F4(0, &m_aUnk180[1])) {
        m_aUnk180[1]->Unk7F05C010(0);
        m_aUnk180[1]->Unk7F05BEC0(m_vUnk140);
    }
    TUnk7F1E8F14 *pObj = &m_oUnk1A0;
    TBOOL bUnk = (pObj->m_iUnk00 != TNULL) ? TTRUE : TFALSE;
    if (bUnk != 0)
        pObj->Unk7F1E8FDC();

    if (lbl_80195BC8 != TNULL && (m_ucUnkB8 & 0x10) != 0 && m_iUnk158 == 0) {
        lbl_80195BCC--;
        if (lbl_80195BCC == 0) {
            lbl_80195BC8->m_pUnkC->m_pUnk0->Unk7F22CF78();
            lbl_80195BC8 = TNULL;
        }
    }
}

void APickupSphere::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    if (m_iUnk158 != 0)
        return;

    if ((m_ucUnkB8 & 0x10) == 0 && m_iUnk130 != 2 && m_iUnk130 != 4)
        return;

    TVector4 vOld = m_vTranslation;
    APickup2::Unk7F082B5C(a_fDeltaTime);
    if (m_iUnk130 == 4)
        return;

    TVector4 vNow = m_vTranslation;
    TVector4 vDelta = vNow - vOld;
    m_vUnk210.x += vDelta.x;
    m_vUnk210.y += vDelta.y;
    m_vUnk210.z += vDelta.z;
    m_oUnk188.Unk7F1E6DA4(a_fDeltaTime);

    TVector4 vPos = m_vUnk210;
    vPos.y += m_oUnk188.m_fUnk8;
    APickup2::Unk7F084118(vPos);
    Unk7F148C64(a_fDeltaTime);

    TMatrix44 mTransform = Unk7F083F24();
    TMatrix44 *pTransform = &mTransform;
    pTransform->Unk7F293218(m_fUnk224 * a_fDeltaTime);
    pTransform->Unk7F2932B8(m_fUnk228 * a_fDeltaTime);
    Unk7F083FF4(*pTransform);
    m_aUnk180[0]->Unk7F05D520(m_fUnk22C * a_fDeltaTime);
    if (Unk7F0D11F4(0, &m_aUnk180[1]))
        m_aUnk180[1]->Unk7F05D520(m_fUnk230 * a_fDeltaTime);
}

void APickupSphere::Unk7F148C64(TFLOAT a_fUnk)
{
    TVector4 vPos = m_vTranslation;
    TUnk7F1E8F14 *pObj = &m_oUnk1A0;
    TBOOL bUnk = (pObj->m_iUnk00 != TNULL) ? TTRUE : TFALSE;
    if (bUnk)
        pObj->Unk7F1E907C(vPos, a_fUnk);
    m_aUnk180[0]->Unk7F05BEC0(vPos);
    if (Unk7F0D11F4(0, &m_aUnk180[1]))
        m_aUnk180[1]->Unk7F05BEC0(vPos);
}

void APickupSphere::Unk7F084118(const TVector4 &a_rcPosition)
{
    m_vUnk210 = a_rcPosition;
    m_vUnk210.y -= m_fUnk110;
    TVector4 vPos = m_vUnk210;
    vPos.y += m_oUnk188.m_fUnk8;
    APickup2::Unk7F084118(vPos);
    Unk7F148C64(0.0f);
}

void APickupSphere::Unk7F084654()
{
    m_vUnk140 = m_vUnk210;
    m_vUnk140.y += m_fUnk110;
}

void APickupSphere::Unk7F1428AC()
{
    APickup2::Unk7F1428AC();
}

void APickupSphere::Unk7F082814(TBOOL a_bOn)
{
    if (Unk7F084614() == 0 || m_iUnk234 == 0)
        return;

    ANTWorldEntity::Unk7F082814(a_bOn);
    if (a_bOn != 0) {
        TUnk7F1E8F14 *pObj = &m_oUnk1A0;
        TBOOL bUnk = (pObj->m_iUnk00 != TNULL) ? TTRUE : TFALSE;
        if (bUnk == 0) {
            if (lbl_80195BC8 == TNULL) {
                TUnk7F22CE88Obj *pEffect = (TUnk7F22CE88Obj *)TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(
                    lbl_80196F40, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
                if (pEffect == TNULL)
                    return;
                lbl_80195BC8 = pEffect->Unk7F22CE88Ex(lbl_80196F40);
            }
            lbl_80195BCC++;
            AParticle *pParticle = lbl_80195BC8->Unk7F233D80();
            if (pParticle != TNULL) {
                pParticle->m_fUnk5C = m_fUnk220;
                pObj->Unk7F1E8F50(pParticle);
            }
        }
        Unk7F148C64(0.0f);
        return;
    }

    if (lbl_80195BC8 != TNULL) {
        TUnk7F1E8F14 *pObj = &m_oUnk1A0;
        TBOOL bUnk2 = (pObj->m_iUnk00 != TNULL) ? TTRUE : TFALSE;
        if (bUnk2 != 0)
            pObj->Unk7F1E8FDC();
        lbl_80195BCC--;
        if (lbl_80195BCC == 0) {
            lbl_80195BC8->m_pUnkC->m_pUnk0->Unk7F22CF78();
            lbl_80195BC8 = TNULL;
        }
    }
}

void APickupSphere::Unk7F142E48(TINT a_iUnk)
{
    APickup2::Unk7F142E48(a_iUnk);
    TINT iState = m_iUnk130;
    TBOOL bValid = (iState == 4 || iState == 1) ? TFALSE : TTRUE;
    if (bValid == 0)
        return;

    if (a_iUnk != 0) {
        if ((m_ucUnkB8 & 0x10) != 0 && lbl_80195BC8 != TNULL) {
            TUnk7F1E8F14 *pObj = &m_oUnk1A0;
            TBOOL bUnk = (pObj->m_iUnk00 != 0) ? TTRUE : TFALSE;
            if (bUnk != 0) {
                pObj->Unk7F1E8FDC();
                lbl_80195BCC--;
                if (lbl_80195BCC == 0) {
                    lbl_80195BC8->m_pUnkC->m_pUnk0->Unk7F22CF78();
                    lbl_80195BC8 = TNULL;
                }
            }
        }
        for (TINT i = 0; i < 2; i++) {
            if (Unk7F0D11F4(0, &m_aUnk180[i]))
                m_aUnk180[i]->Unk7F05C010(0);
        }
        return;
    }

    if ((m_ucUnkB8 & 0x10) != 0) {
        TUnk7F1E8F14 *pObj = &m_oUnk1A0;
        TBOOL bUnk2 = (pObj->m_iUnk00 != 0) ? TTRUE : TFALSE;
        if (bUnk2 == 0) {
            if (lbl_80195BC8 == TNULL) {
                TUnk7F22CE88Obj *pEffect = (TUnk7F22CE88Obj *)TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(
                    lbl_80196F40, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
                if (pEffect == TNULL)
                    return;
                lbl_80195BC8 = pEffect->Unk7F22CE88Ex(lbl_80196F40);
            }
            lbl_80195BCC++;
            AParticle *pParticle = lbl_80195BC8->Unk7F233D80();
            if (pParticle != TNULL) {
                pParticle->m_fUnk5C = m_fUnk220;
                pObj->Unk7F1E8F50(pParticle);
            }
        }
        Unk7F148C64(0.0f);
    }
    for (TINT i = 0; i < 2; i++) {
        if (Unk7F0D11F4(0, &m_aUnk180[i]))
            m_aUnk180[i]->Unk7F05C010(1);
    }
}

void APickupSphere::Unk7F083C50()
{
    ANTWorldEntityStaticMesh::Unk7F083C50();
    if ((m_ucUnkB8 & 0x10) != 0) {
        for (TINT i = 0; i < 2; i++) {
            if (Unk7F0D11F4(0, &m_aUnk180[i]))
                m_aUnk180[i]->Unk7F05D8B4();
        }
    }
}

void APickupSphere::Unk7F1491B8(TFLOAT a_fUnk)
{
    m_oUnkD0.m_fUnk28 = a_fUnk;
    for (TINT i = 0; i < 2; i++) {
        if (Unk7F0D11F4(0, &m_aUnk180[i]))
            m_aUnk180[i]->Unk7F05C5A0(a_fUnk);
    }
    m_oUnk1A0.Unk7F1E9388(a_fUnk);
}

void APickupSphere::Unk7F149230(TFLOAT a_fUnk)
{
    m_oUnk1A0.Unk7F1E9388(a_fUnk);
}

void APickupSphere::Unk7F149254(TFLOAT a_fUnk)
{
    m_oUnkD0.m_fUnk28 = a_fUnk;
}
