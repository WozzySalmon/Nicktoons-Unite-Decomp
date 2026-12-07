// Unit 0x7F1FE320-0x7F200984: the rat-catching mini-game's helpers and
// ADPL1RatCatchingState.
#include <new>
#include "toshi/TRenderName.h"
#include "game/ADPL1RatCatchingState.h"
#include "game/TUnk7F1FE320.h"
#include "game/TUnk7F1FD720.h"
#include "game/TUnk8019565C.h"
#include "game/ARandom.h"
#include "game/TUnk7F1FE5D0.h"
#include "game/TUnk80195DB8.h"
#include "game/TUnk7F1FFB9C.h"
#include "game/TUnk80195670.h"
#include "game/TUnk80195958.h"
#include "game/TUnk801959B8.h"
#include "game/ANTEntityManager.h"
#include "game/TUnk80195C20.h"
#include "game/TUnk800B82B4.h"
#include "game/TUnk7F05EF50.h"
#include "game/TUnk801958E8.h"
#include "game/TUnk80195D08.h"
#include "game/ANTWorldEntity.h"
#include "game/ASoundManager.h"
#include "toshi/TPString8.h"
#include "toshi/TStringManager.h"
#include "toshi/TMath.h"
#include "toshi/TRandom.h"
#include "toshi/TMatrix44.h"
#include "toshi/PPropertyReader.h"
#include "toshi/TMemory.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AProjectileDebris.h"
#include "game/Unk7F1AA84C.h"
#include "game/AActorBoxGhost.h"
#include "game/ASBL1SandyEscortState.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "toshi/T2SList.h"
#include "game/AParticleEmitter.h"
#include "game/AApplication.h"
#include "game/AFreeCamera.h"
#include "game/AParticleSystemGeneric.h"

// Data of the earlier source files of this unit. Those files are still the
// original's code, so their constants and vtables are named by address.

void Unk7F0124B0(void *a_pOut, TINT a_i1, TINT a_i2, PPropertyValue *a_pValue) __asm__("fn_7F0124B0");

// The rats' shared particle emitter and how many rats use it.
extern AParticleEmitter *lbl_80195DB0 __asm__("lbl_80195DB0");
extern TINT lbl_80195DB4 __asm__("lbl_80195DB4");
// 2 pi, a constant in .sdata2 that several units read.
extern const TFLOAT lbl_801984D0;
// The name of the bubbles effect.
extern TPString8 lbl_80196E44;
// The name of the rats' shadow emitter.
extern TPString8 lbl_80196F40 __asm__("lbl_80196F40");

TDEFINE_CLASS(ADPL1RatCatchingState, AMiniGameState, 0, 4);

TUnk7F1FE320::TUnk7F1FE320()
{
    Unk7F1FE500();
}

TUnk7F1FD720 *TUnk7F1FE320::Unk7F1FE384(void *a_pPlayer)
{
    ANTWorldEntity *pPlayer = static_cast<ANTWorldEntity *>(a_pPlayer);
    AFreeCamera *pCamera = TUnk7F01FCE8::ms_pSingleton->GetUnk4();
    if (pCamera == TNULL || !pCamera->IsPointInsideFrustum(pPlayer->m_vTranslation))
        return TNULL;

    TINT iNumType2 = 0;
    TINT iNumType1 = 0;
    TUnk7F1FD720 *pFree = TNULL;
    for (TINT i = 0; i < 10; i++) {
        TUnk7F1FD720 *pRat = &m_aRat[i];
        if (pRat->m_iUnk10 == 0) {
            if (pFree == TNULL)
                pFree = pRat;
        } else {
            if (pRat->m_iUnk94 == 1)
                iNumType1++;
            if (pRat->m_iUnk94 == 2)
                iNumType2++;
        }
    }
    if (pFree == TNULL)
        return TNULL;

    // Near the camera a type 2 rat, a little farther a type 1, with at
    // most two of each.
    TFLOAT fDistSq = TVector4::DistanceSq(pCamera->GetMatrix().GetTranslation(), pPlayer->m_vTranslation);
    TINT iType = 0;
    if (!(fDistSq >= 100.0f)) {
        if (iNumType2 <= 1)
            iType = 2;
        else if (iNumType1 <= 1)
            iType = 1;
    } else if (!(fDistSq >= 625.0f)) {
        if (iNumType1 <= 1)
            iType = 1;
    }
    pFree->Unk7F1FD9D0(pPlayer, iType);
    return pFree;
}

void TUnk7F1FE320::Unk7F1FE4A4(TFLOAT a_fUnk)
{
    for (TINT i = 0; i < 10; i++) {
        TUnk7F1FD720 *pRat = &m_aRat[i];
        if (pRat->m_iUnk10 != 0)
            pRat->Unk7F1FDC24(a_fUnk);
    }
}

void TUnk7F1FE320::Unk7F1FE500()
{
    for (TINT i = 0; i < 10; i++) {
        TUnk7F1FD720 *pRat = &m_aRat[i];
        if (pRat->m_iUnk10 != 0)
            pRat->Unk7F1FDEA4(0);
    }
}

TUnk7F1FE320::~TUnk7F1FE320()
{
}

TUnk7F1FE5D0::TUnk7F1FE5D0()
    : m_vec00(TVector4::VEC_ZERO)
{
    m_fUnkA0 = 0.0f;
    m_fUnkA8 = 10.0f;
    m_fUnkAC = 1.0f;
    m_pUnkA4 = TNULL;
    m_pUnkB0 = TNULL;
    m_aModels[0] = TNULL;
    m_aModels[1] = TNULL;
    m_aModels[2] = TNULL;
    m_oUnk30.Unk7F1E9388(1.0f);
}

TUnk7F1FE5D0::~TUnk7F1FE5D0()
{
    lbl_80195DB0 = TNULL;
    lbl_80195DB4 = 0;
    Unk7F1FEFFC();
}

void TUnk7F1FE5D0::Unk7F1FE8A4(const TVector4 &a_rPosition, const TPString8 &a_rName1, const TPString8 &a_rName2,
                                const TString8 &a_rModel1, const TString8 &a_rModel2, TINT a_iUnk,
                                const TVector4 &a_rColour, TFLOAT a_fUnk)
{
    m_pName1C = &a_rName1;
    m_pName20 = &a_rName2;
    m_iUnk24 = a_iUnk;

    if (!m_aModels[0] && a_rModel1.Length()) {
        m_aModels[0] = TUnk7F05EF50::ms_pSingleton->Unk7F05F25C(a_rModel1);
        m_aModels[0]->Unk7F05C808();
        m_aModels[0]->Unk7F05BBDC(TMatrix44::IDENTITY);
        m_aModels[0]->m_uiUnk14 |= 0x10;
        m_aModels[0]->m_vUnk20 = TVector4(0.5f, 0.5f, 1.0f, 1.0f);
        m_aModels[0]->Unk7F05BEC0(a_rPosition);
        m_aModels[0]->Unk7F05C5A0(0.0f);
        m_aModels[0]->Unk7F05C010(1);
    }
    if (!m_aModels[1] && a_rModel2.Length()) {
        m_aModels[1] = TUnk7F05EF50::ms_pSingleton->Unk7F05F25C(a_rModel2);
        m_aModels[1]->Unk7F05C808();
        m_aModels[1]->Unk7F05BBDC(TMatrix44::IDENTITY);
        m_aModels[1]->m_uiUnk14 |= 0x10;
        m_aModels[1]->Unk7F05BEC0(a_rPosition);
        m_aModels[1]->m_vUnk20 = TVector4(0.8f, 0.8f, 1.0f, 1.0f);
        m_aModels[1]->Unk7F05BEC0(a_rPosition);
        m_aModels[1]->Unk7F05C5A0(0.0f);
        m_aModels[1]->Unk7F05C010(1);
    }
    if (!m_aModels[2] && a_rModel2.Length()) {
        m_aModels[2] = TUnk7F05EF50::ms_pSingleton->Unk7F05F25C(a_rModel2);
        m_aModels[2]->Unk7F05C808();
        m_aModels[2]->Unk7F05BBDC(TMatrix44::IDENTITY);
        m_aModels[2]->m_uiUnk14 |= 0x10;
        m_aModels[2]->Unk7F05BEC0(a_rPosition);
        m_aModels[2]->m_vUnk20 = TVector4(0.8f, 0.8f, 1.0f, 1.0f);
        m_aModels[2]->Unk7F05BEC0(a_rPosition);
        m_aModels[2]->Unk7F05C5A0(0.0f);
        m_aModels[2]->Unk7F05C010(1);
        m_aModels[2]->m_fUnk30 = lbl_801984D0;
    }

    // The rats share one emitter for their shadows.
    if (!lbl_80195DB0) {
        AParticleSystemGeneric *pEffect = TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(
            lbl_80196F40, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
        if (pEffect)
            lbl_80195DB0 = pEffect->GetEmitter(lbl_80196F40);
    }
    if (lbl_80195DB0) {
        lbl_80195DB4++;
        m_pUnkA4 = lbl_80195DB0->Unk7F233D80();
        if (m_pUnkA4) {
            m_pUnkA4->m_fUnk5C = a_fUnk * 0.5f;
            m_oUnk30.Unk7F1E8F50(m_pUnkA4);
        }
    }
    m_oUnk30.Unk7F1E8F20(a_rColour, 25.0f, 0.0f);
    m_fUnkAC = a_fUnk;
    m_vec00 = a_rPosition;
    m_fUnkA0 = 0.0f;
    m_fUnkA8 = a_fUnk * 10.0f;
    m_oUnk30.Unk7F1E9388(1.0f);
    m_pUnkB0 = TNULL;
    Unk7F1FF6C8();
}

void TUnk7F1FE5D0::Unk7F1FEDB0(TFLOAT a_fDeltaTime)
{
    if (Unk7F1FEFCC() == TTRUE)
        return;

    if (m_pUnkB0) {
        m_vec00 = m_pUnkB0->Unk7F0847A8();
        if (m_aModels[0])
            m_aModels[0]->Unk7F05BEC0(m_vec00);
        if (m_aModels[1])
            m_aModels[1]->Unk7F05BEC0(m_vec00);
        if (m_aModels[2])
            m_aModels[2]->Unk7F05BEC0(m_vec00);
    }

    // The two effects start when the time passes 0.165 and 0.66 seconds.
    m_fUnkA0 += a_fDeltaTime;
    if (!(m_fUnkA0 - a_fDeltaTime >= 0.165f) && !(m_fUnkA0 < 0.165f) && m_pName1C)
        TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(*m_pName1C, m_vec00, TVector4::VEC_NEGY, TTRUE);
    if (!(m_fUnkA0 - a_fDeltaTime >= 0.66f) && !(m_fUnkA0 < 0.66f) && m_pName20)
        TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(*m_pName20, m_vec00, TVector4::VEC_NEGY, TTRUE);

    TUnk7F1E8F14 *pShadow = &m_oUnk30;
    TBOOL bActive = TTRUE;
    if (pShadow->m_pParticle == TNULL)
        bActive = TFALSE;
    if (bActive)
        pShadow->Unk7F1E907C(m_vec00, a_fDeltaTime);

    if (m_aModels[0])
        Unk7F1FF118();
    if (m_aModels[1])
        Unk7F1FF2BC();
    if (m_aModels[2])
        Unk7F1FF488();
    Unk7F1FF628(a_fDeltaTime);
}

void TUnk7F1FE5D0::Unk7F1FEF84()
{
    for (TINT i = 0; i < 3; i++) {
        if (m_aModels[i])
            m_aModels[i]->Unk7F05D8B4();
    }
}

TBOOL TUnk7F1FE5D0::Unk7F1FEFCC() const
{
    return m_aModels[0] == TNULL && m_aModels[1] == TNULL && m_aModels[2] == TNULL;
}

void TUnk7F1FE5D0::Unk7F1FEFFC()
{
    for (TINT i = 0; i < 3; i++) {
        if (m_aModels[i]) {
            AModelInstance *pModel = m_aModels[i];
            m_aModels[i] = TNULL;
            TUnk7F05EF50::ms_pSingleton->Unk7F05F410(pModel);
        }
    }
    TUnk7F1E8F14 *pShadow = &m_oUnk30;
    TBOOL bActive = TTRUE;
    if (pShadow->m_pParticle == TNULL)
        bActive = TFALSE;
    if (bActive)
        pShadow->Unk7F1E8FDC();
    if (--lbl_80195DB4 == 0 && lbl_80195DB0) {
        lbl_80195DB0->m_pUnkC->m_pUnk0->Unk7F22CF78();
        lbl_80195DB0 = TNULL;
    }
    m_pUnkA4 = TNULL;
    m_pUnkB0 = TNULL;
}

void TUnk7F1FE5D0::Unk7F1FF110(void *a_pUnk)
{
    m_pUnkB0 = static_cast<ANTWorldEntity *>(a_pUnk);
}

// The first model's squash and stretch: it widens over 0.132 seconds, then
// over the next 0.33 seconds stretches and fades out.
void TUnk7F1FE5D0::Unk7F1FF118()
{
    TVector4 vScale(1.0f, 1.0f, 1.0f, 1.0f);
    TFLOAT fAlpha = 0.0f;
    if (!(m_fUnkA0 < 0.0f)) {
        if (!(m_fUnkA0 > 0.132f)) {
            TFLOAT fT = m_fUnkA0 * (1.0f / 0.132f);
            vScale.x = fT * (1.0f - 0.5f) + 0.5f;
            vScale.z = fT * (1.4f - 0.5f) + 0.5f;
        } else if (!(m_fUnkA0 > 0.462f)) {
            TFLOAT fT = (m_fUnkA0 - 0.132f) * (1.0f / 0.33f);
            vScale.x = fT * (2.5f - 1.0f) + 1.0f;
            vScale.z = fT * (1.8f - 1.4f) + 1.4f;
        } else {
            vScale.x = 2.5f;
            vScale.z = 1.8f;
        }
        if (!(m_fUnkA0 > 0.132f)) {
            fAlpha = 1.0f;
        } else if (m_fUnkA0 <= 0.462f) {
            fAlpha = 1.0f - (m_fUnkA0 - 0.132f) * (1.0f / 0.33f);
        } else {
            m_aModels[0]->Unk7F05C010(0);
            return;
        }

        vScale *= m_fUnkAC;
    }
    m_aModels[0]->Unk7F05C5A0(fAlpha);
    m_aModels[0]->m_vUnk20 = vScale;
}

// The second model: it appears at 0.165 seconds, grows until 0.33, then
// stretches and fades out until 0.825.
void TUnk7F1FE5D0::Unk7F1FF2BC()
{
    TVector4 vScale(1.0f, 1.0f, 1.0f, 1.0f);
    TFLOAT fAlpha = 0.0f;
    if (!(m_fUnkA0 < 0.165f)) {
        if (!(m_fUnkA0 > 0.33f)) {
            TFLOAT fT = (m_fUnkA0 - 0.165f) * (1.0f / (0.33f - 0.165f));
            vScale.x = fT * (1.05f - 0.8f) + 0.8f;
            vScale.z = fT * (0.975f - 0.8f) + 0.8f;
        } else if (!(m_fUnkA0 > 0.825f)) {
            TFLOAT fT = (m_fUnkA0 - 0.33f) * (1.0f / (0.825f - 0.33f));
            vScale.x = fT * (1.8f - 1.05f) + 1.05f;
            vScale.z = fT * (1.5f - 0.975f) + 0.975f;
        } else {
            vScale.x = 1.8f;
            vScale.z = 1.5f;
        }
        if (!(m_fUnkA0 > 0.33f)) {
            fAlpha = (m_fUnkA0 - 0.165f) * (1.0f / (0.33f - 0.165f));
        } else if (!(m_fUnkA0 <= 0.825f)) {
            m_aModels[1]->Unk7F05C010(0);
            return;
        } else {
            fAlpha = 1.0f - (m_fUnkA0 - 0.33f) * (1.0f / (0.825f - 0.33f));
        }
        vScale *= m_fUnkAC;
    }
    m_aModels[1]->Unk7F05C5A0(fAlpha);
    m_aModels[1]->m_vUnk20 = vScale;
}

// The third model: it appears at 0.33 seconds, grows until 0.495, keeps
// growing for a second while it fades out, then the rat is done.
void TUnk7F1FE5D0::Unk7F1FF488()
{
    TVector4 vScale(1.0f, 1.0f, 1.0f, 1.0f);
    TFLOAT fAlpha = 0.0f;
    if (!(m_fUnkA0 < 0.33f)) {
        if (!(m_fUnkA0 > 0.495f))
            vScale.z = vScale.x = (m_fUnkA0 - 0.33f) * (1.0f / (0.495f - 0.33f)) * (0.875f - 0.5f) + 0.5f;
        else if (!(m_fUnkA0 > 1.495f))
            vScale.z = vScale.x = (m_fUnkA0 - 0.495f) * (2.0f - 0.875f) + 0.875f;
        else
            vScale.z = vScale.x = 2.0f;
        if (!(m_fUnkA0 > 0.495f)) {
            fAlpha = (m_fUnkA0 - 0.33f) * (1.0f / (0.495f - 0.33f)) * 0.8f;
        } else if (!(m_fUnkA0 <= 1.495f)) {
            m_aModels[2]->Unk7F05C010(0);
            Unk7F1FEFFC();
            return;
        } else {
            fAlpha = (m_fUnkA0 - 0.495f) * (0.0f - 0.8f) + 0.8f;
        }
        vScale *= m_fUnkAC;
    }
    m_aModels[2]->Unk7F05C5A0(fAlpha);
    m_aModels[2]->m_vUnk20 = vScale;
}

void TUnk7F1FE5D0::Unk7F1FF628(TFLOAT a_fDeltaTime)
{
    TFLOAT f = m_oUnk30.m_vColour.w;
    if (f == 0.0f)
        return;
    if (m_pUnkA4 != TNULL) {
        TFLOAT f2 = m_pUnkA4->m_fUnk5C;
        f2 += a_fDeltaTime * m_fUnkA8;
        if (!(f2 >= 0.0f))
            f2 = 0.0f;
        m_pUnkA4->m_fUnk5C = f2;
        m_fUnkA8 = a_fDeltaTime * (m_fUnkAC * -10.0f) + m_fUnkA8;
    }
    f = f - a_fDeltaTime;
    if (!(f >= 0.0f))
        f = 0.0f;
    m_oUnk30.Unk7F1E9388( f);
}

// NonMatching: the original keeps the 0 for m_pUnk40 in a saved register
// (one more saved register, 8 more bytes of frame) and loads m_vec00's z
// and w in the other order.
void TUnk7F1FE5D0::Unk7F1FF6C8()
{
    TINT iType = m_iUnk24;
    if (iType != -1) {
        TVector4 vPosition = m_vec00;
        TVector4 vVelocity = TVector4::VEC_ZERO;
        TVector4 vScale(1.5f, 1.5f, 1.5f, 1.0f);
        const TCHAR **ppNames = lbl_800B82B4[iType].m_apNames;
        TINT iName = 0;
        for (TINT i = 0; i < 10; i++) {
            // The original reuses this vector's stack slot for oScale, so
            // its scope ends here.
            {
                TVector4 vRandom;
                Unk7F1AAA8C(vRandom, 2, 4, 3.0f, 6.0f);
                vVelocity = vRandom;
            }
            TUnk7F16D7CC *pProjectile = TUnk80195C20::ms_pSingleton->Unk7F16D5C4(7, vPosition, vVelocity);
            if (pProjectile) {
                TVector4 oScale = vScale;
                TVector4 oZero = TVector4::VEC_ZERO;
                ((AProjectileDebris *)pProjectile)->Unk7F17AFBC(ppNames[iName], oScale, oZero);
                pProjectile->m_pUnk40 = TNULL;
                do {
                    iName++;
                    if (iName > 3)
                        iName = 0;
                } while (ppNames[iName] == TNULL);
            }
        }
    }
}

TUnk80195DB8::TUnk80195DB8()
{
    Unk7F1FFACC();
}

TUnk80195DB8::~TUnk80195DB8()
{
}

TUnk7F1FE5D0 *TUnk80195DB8::Unk7F1FF90C(const TVector4 &a_rUnk1, const TPString8 &a_rUnk2,
                               const TPString8 &a_rUnk3, const TString8 &a_rUnk4,
                               const TString8 &a_rUnk5, TINT a_iUnk6,
                               const TVector4 &a_rUnk7, TINT a_iUnk8,
                               TFLOAT a_fUnk9)
{
    AFreeCamera *pCamera = TUnk7F01FCE8::ms_pSingleton->GetUnk4();
    if (pCamera == TNULL || !pCamera->IsPointInsideFrustum(a_rUnk1))
        return TNULL;

    TUnk7F1FE5D0 *pFree = TNULL;
    for (TINT i = 0; i < 8; i++) {
        if (m_aRat[i].Unk7F1FEFCC() && pFree == TNULL) {
            pFree = &m_aRat[i];
            break;
        }
    }
    if (pFree == TNULL)
        return TNULL;

    pFree->Unk7F1FE8A4(a_rUnk1, a_rUnk2, a_rUnk3, a_rUnk4, a_rUnk5, a_iUnk6, a_rUnk7, a_fUnk9);
    if (a_iUnk8 == 1)
        ASoundManager::ms_pSingleton->Unk7F03CE84(0x11D, a_rUnk1.AsVector3(), -1.0f);
    return pFree;
}

void TUnk80195DB8::Unk7F1FFA1C(TFLOAT a_fDeltaTime)
{
    for (TINT i = 0; i < 8; i++) {
        if (m_aRat[i].Unk7F1FEFCC() == 0)
            m_aRat[i].Unk7F1FEDB0(a_fDeltaTime);
    }
}

void TUnk80195DB8::Unk7F1FFA7C()
{
    for (TINT i = 0; i < 8; i++) {
        if (m_aRat[i].Unk7F1FEFCC() == 0)
            m_aRat[i].Unk7F1FEF84();
    }
}

void TUnk80195DB8::Unk7F1FFACC()
{
    for (TINT i = 0; i < 8; i++) {
        if (m_aRat[i].Unk7F1FEFCC() == 0)
            m_aRat[i].Unk7F1FEFFC();
    }
}

TUnk7F1FFB9C::TUnk7F1FFB9C()
{
    m_iUnk84 = 0;
    m_iUnk88 = -1;
    m_fUnk04 = 0.0f;
    m_fUnk08 = 0.0f;
    for (TINT i = 0; i < 15; i++) {
        m_aPair0C[i].m_pTarget = TNULL;
        m_aPair0C[i].m_fTimer = 0.0f;
    }
}

TUnk7F1FFB9C::~TUnk7F1FFB9C()
{
    for (TINT i = 0; i < 15; i++) {
        if (m_aPair0C[i].m_pTarget != TNULL) {
            m_aPair0C[i].m_pTarget->m_pUnkC->m_iUnk84 = 1;
            m_aPair0C[i].m_pTarget = TNULL;
            m_aPair0C[i].m_fTimer = 0.0f;
        }
    }
}

void TUnk7F1FFB9C::Unk7F1FFC58(TINT a_iType)
{
    TINT iFirst = 4;
    m_iUnk88 = a_iType;
    m_fUnk08 = m_fUnk04 = 0.0f;
    if (a_iType <= 7) {
        if (a_iType >= iFirst) {
            m_iUnk84 = 1;
            return;
        }
    }
    m_iUnk84 = 0;
}

void TUnk7F1FFB9C::Unk7F1FFC94(TFLOAT a_fDeltaTime)
{
    if (m_iUnk84) {
        for (TINT i = 0; i < 15; i++) {
            AParticleEmitter *pEmitter = m_aPair0C[i].m_pTarget;
            if (pEmitter) {
                if (pEmitter->m_pUnkC->m_iUnk8C == 1) {
                    m_aPair0C[i].m_fTimer -= a_fDeltaTime;
                    if (!(m_aPair0C[i].m_fTimer > 0.0f)) {
                        m_aPair0C[i].m_pTarget->m_pUnkC->m_iUnk8C = 0;
                        m_aPair0C[i].m_fTimer = 0.0f;
                    }
                } else if (!pEmitter->Unk7F233E20()) {
                    m_aPair0C[i].m_pTarget->m_pUnkC->m_iUnk84 = 1;
                    m_aPair0C[i].m_pTarget = TNULL;
                }
            }
        }
        m_fUnk04 += a_fDeltaTime;
        if (!(m_fUnk04 < 1.0f)) {
            Unk7F1FFE94();
            m_fUnk04 -= 1.0f;
        }
        m_fUnk08 += a_fDeltaTime;
        if (!(m_fUnk08 < 0.066f)) {
            Unk7F1FFDC8();
            m_fUnk08 -= 0.066f;
        }
    }
}

void TUnk7F1FFB9C::Unk7F1FFDC8()
{
    for (TINT i = 0; i < 15; i++) {
        AParticleEmitter *pEmitter = m_aPair0C[i].m_pTarget;
        if (pEmitter) {
            TNodeList<AParticle> *pList = &pEmitter->m_oParticleList;
            TNodeList<AParticle>::Iterator it = TNULL;
            for (it = pList->Begin(); it != pList->End(); it++) {
                TINT iFrame = it->m_iUnk60;
                if (!(it->m_fLifeTime - it->m_fAge > 0.198f)) {
                    if (iFrame <= 5)
                        iFrame = 6;
                    else
                        iFrame = 7;
                } else if (iFrame > 4) {
                    iFrame = 0;
                } else {
                    iFrame++;
                }
                it->m_iUnk60 = iFrame;
            }
        }
    }
}

// Up to three tries at a random spot 3 to 15 units ahead of the camera
// and up to 5 to either side: casts a ray up from it and, on a hit, calls
// Unk7F2002F0 at the end of the ray.
void TUnk7F1FFB9C::Unk7F1FFE94()
{
    AFreeCamera *pCamera = TUnk7F01FCE8::GetSingleton()->GetUnk4();
    if (!pCamera)
        return;

    TRandom *pRandom = &ARandom::GetSingleton()->m_oRandom;
    for (TINT i = 0; i < 3; i++) {
        TFLOAT fSide = pRandom->GetFloatMinMax(-5.0f, 5.0f);
        TFLOAT fAhead = pRandom->GetFloatMinMax(3.0f, 15.0f);
        TMatrix44 &rMatrix = pCamera->GetMatrix();
        TVector4 vForward = rMatrix.AsBasisVector4(BASISVECTOR_FORWARD);
        vForward.w = 1.0f;
        TVector4 vRight = rMatrix.AsBasisVector4(BASISVECTOR_RIGHT);
        vForward.y = 0.0f;
        vRight.w = 1.0f;
        vRight.Multiply(fSide);
        vForward.Multiply(fAhead);
        TVector4 vPosition = vRight + vForward + rMatrix.GetTranslation();

        TFLOAT fDistance = 50.0f;
        TUnk7F063540Hits oHits;
        oHits.m_iCount = 0;
        TUnk7F0649Hit *pRecord = oHits.m_aHits;
        for (TINT j = 0x100; j != 0; j--, pRecord++) {
            pRecord->m_iUnk0 = 0;
            pRecord->m_iUnk4 = -1;
            pRecord->m_iUnk8 = -1;
            pRecord->m_fUnkC = -1.0f;
            pRecord->m_iUnk10 = 0;
        }
        if (TUnk801958E8::ms_pSingleton->Unk7F063540(vPosition, TVector4::VEC_POSY, fDistance, &oHits, TNULL, TNULL, 1, -0xB1, 0x27) &&
            oHits.Begin() != oHits.End()) {
            vPosition = vPosition + TVector4::VEC_POSY * fDistance;
            Unk7F2002F0(vPosition);
            return;
        }
    }
}

void TUnk7F1FFB9C::Unk7F2002F0(const TVector4 &a_rPosition)
{
    TUnk7F1FFB9CPair *pPair = TNULL;
    for (TINT i = 0; i < 15; i++) {
        if (m_aPair0C[i].m_pTarget == TNULL) {
            pPair = &m_aPair0C[i];
            break;
        }
    }
    if (pPair) {
        AParticleSystemGeneric *pEffect;
        switch (m_iUnk88) {
        case 4:
        case 5:
        case 6:
        case 7:
            pEffect = TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_80196E44, a_rPosition, TVector4::VEC_NEGY, TTRUE);
            break;
        default:
            pEffect = TNULL;
            break;
        }
        if (pEffect) {
            pPair->m_pTarget = pEffect->GetEmitter(lbl_80196E44);
            TRandom *pRandom = &ARandom::GetSingleton()->m_oRandom;
            pPair->m_fTimer = pRandom->GetFloatMinMax(0.5f, 1.25f);
            ASoundManager::ms_pSingleton->Unk7F03CE84(0x8F, a_rPosition.AsVector3(), -1.0f);
        }
    }
}

ADPL1RatCatchingState::ADPL1RatCatchingState() : AMiniGameState()
{
    m_iState5C = 0;
    m_pUnk64 = TNULL;
    m_pUnk68 = TNULL;
    m_pUnk6C = TNULL;
    m_pUnk64 = ANTEntityManager::ms_pSingleton->Unk7F081A3C(TPString8::Create(TUnk80196050::GetTPString8Pool(), "RatRoomDoor"));
    if (m_pUnk64 != TNULL)
        m_pUnk64->Unk7F08467C(TNULL, TNULL);
    m_pUnk68 = ANTEntityManager::ms_pSingleton->Unk7F081A3C(TPString8::Create(TUnk80196050::GetTPString8Pool(), "OvershadowBoxDoor"));
    AActorBoxGhost *pBoxGhost = static_cast<AActorBoxGhost *>(ANTEntityManager::ms_pSingleton->Unk7F081A3C(TPString8::Create(TUnk80196050::GetTPString8Pool(), "BoxGhost")));
    if (pBoxGhost != TNULL)
        m_pUnk6C = pBoxGhost;
    TUnk80195D08::ms_pSingleton->m_iUnk14 = 0;
    TUnk80195D08::ms_pSingleton->Unk7F1C50C4();
}

void ADPL1RatCatchingState::OnInsertion()
{
    TUnk80195958::ms_pSingleton->m_pUnk60->Show();
    TUnk80195958::ms_pSingleton->m_pUnk60->Unk7F01AEE8();
    TUnk80195958::ms_pSingleton->m_pUnk60->Unk7F01A8DC(1);
    AMiniGameState::OnInsertion();
}

ADPL1RatCatchingState::~ADPL1RatCatchingState() {}

TBOOL ADPL1RatCatchingState::Unk27(TFLOAT a_fDeltaTime)
{
    switch (m_iState5C) {
    case 0:
        TUnk80195958::ms_pSingleton->m_pUnk60->Unk7F01AEE8();
        if (TUnk80195D08::ms_pSingleton->Unk7F1C5084() > 9) {
            {
                PPropertyValue value(10);
                void *pVec = &m_vecUnk70;
                Unk7F0124B0(pVec, 0x80, 0xAF, &value);
            }
            ShowMessage((const TWCHAR *)&m_vecUnk70, TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk58, 400);
            m_iState5C = 1;
            m_fTimer60 = 4.0f;
            if (m_pUnk68 != TNULL)
                m_pUnk68->Unk7F08467C(TNULL, TNULL);
        }
        return TTRUE;
    case 1:
        m_fTimer60 -= a_fDeltaTime;
        if (!(m_fTimer60 > 0.0f)) {
            if (m_pUnk6C != TNULL)
                m_pUnk6C->Unk7F19E254();
            TUnk80195958::ms_pSingleton->m_pUnk60->Unk7F01A8DC(0);
            TUnk80195D08::ms_pSingleton->m_iUnk14 = 0xB;
            TUnk80195D08::ms_pSingleton->Unk7F1C50C4();
            m_pOwnerState->RemoveChildState(this);
            return TFALSE;
        }
        return TTRUE;
    }
    return TTRUE;
}
