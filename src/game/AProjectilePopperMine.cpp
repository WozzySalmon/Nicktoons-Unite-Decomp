// Unit 0x7F1875A8-0x7F1891C8 (was game/Unk7F1875A8.cpp):
// AProjectilePopperMine (include/game/AProjectilePopperMine.h).

#include <new>
// The original's .rodata has TTextureFactory's strings after "bad_alloc",
// before this unit's floats and vtable.
#include "toshi/TTextureFactory.h"
#include "toshi/TMath.h"
#include "toshi/TMatrix44.h"
#include "game/AProjectilePopperMine.h"
#include "game/ANTCharEntity.h"
#include "game/APlayerEntity.h"
#include "game/ARandom.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AShield.h"
#include "game/AShieldPopper.h"
#include "game/TUnk7F05EF50.h"
#include "game/AWeaponGhostPhaseableImpl.h"
#include "game/TUnk801958E8.h"
#include "game/TUnk7F063540.h"
#include "game/AEntityHash.h"
#include "game/TUnk80195B70.h"
#include "game/TUnk80195DB8.h"

// Pooled names (a TPString8Initialiser table fills them in).
extern TPString8 lbl_80196F44;
extern TPString8 lbl_801971BC;
extern TPString8 lbl_801971C0;
extern TPString8 lbl_801971C4;

extern const TFLOAT lbl_801984D0 __asm__("lbl_801984D0");

// pi / 180 (lbl_8008C324 in the original). ProDG keeps this static const
// in .rodata and loads it at run time.
static const TFLOAT s_fDegToRad = 0.01745329424738884f;
// Unk05 has its own copy of the same constant in the original .rodata.
static const TFLOAT s_fDegToRadSpawn = 0.01745329424738884f;

TDEFINE_CLASS(AProjectilePopperMine, AProjectile, 0x10000, 16);

AProjectilePopperMine::AProjectilePopperMine()
    : AProjectile(0xF), m_fUnk60(0.0f), m_iUnk5C(0),
      m_oUnk6C(this, 0xFD8D4BFF, 3.0f)
{
    m_pUnk7C = 0;
}

AProjectilePopperMine::~AProjectilePopperMine()
{
    if (m_pUnk4C) {
        AModelInstance *pModel = m_pUnk4C.Get();
        m_pUnk4C = TNULL;
        lbl_801958A0->Unk7F05F410(pModel);
    }
    if (m_pUnk50) {
        AModelInstance *pModel = m_pUnk50.Get();
        m_pUnk50 = TNULL;
        lbl_801958A0->Unk7F05F410(pModel);
    }
    if (m_pUnk54) {
        AModelInstance *pModel = m_pUnk54.Get();
        m_pUnk54 = TNULL;
        lbl_801958A0->Unk7F05F410(pModel);
    }
}

void AProjectilePopperMine::Unk07()
{
    if (m_iUnk5C == 3) {
        Unk7F1888E0();
        return;
    }
    Unk06();
}

TFLOAT AProjectilePopperMine::Unk08()
{
    return m_fUnk68;
}

void AProjectilePopperMine::Unk03(TFLOAT a_fDeltaTime)
{
    if (m_iUnk30 == 0)
        return;

    if (m_iUnk5C != 4)
        Unk7F18870C();
    if (m_iUnk30 == 0)
        return;

    switch (m_iUnk5C) {
    case 0:
        break;
    case 1: {
        TFLOAT fSpeed = m_iUnk58 == 1 ? TUnk80195B70::ms_pSingleton->m_pUnk0->m_fUnk20 : 17.0f;
        m_vUnk20.w += a_fDeltaTime * fSpeed;

        TVector4 vOld(m_vUnk10);
        TVector4 vDirection(m_vUnk20);
        vDirection.Normalise();
        AProjectile::Unk03(a_fDeltaTime);

        TMatrix44 oMatrix;
        if (m_pUnk4C) {
            m_pUnk4C->Unk7F05BDBC(oMatrix);
            TVector4 v(vOld);
            oMatrix.Unk7F2933F8(v, TVector4::VEC_NEGY);
            TFLOAT fMinus90 = -90.0f;
            oMatrix.Unk7F293218(fMinus90 * s_fDegToRad);
            m_pUnk4C->Unk7F05BBDC(oMatrix);
        }
        if (m_pUnk54)
            m_pUnk54->Unk7F05BEC0(vOld);

        TFLOAT fDistance = TVector4::Distance(vOld, m_vUnk10) + 0.1f;
        TINT iFlag = static_cast<ANTCharEntity *>(m_pUnk7C)->m_iUnk2B4 ? 0xC1 : -0x93;

        TUnk7F0649Hit aHits[0x100];
        for (TINT i = 0; i < 0x100; i++) {
            aHits[i].m_iUnk0 = 0;
            aHits[i].m_iUnk4 = -1;
            aHits[i].m_iUnk8 = -1;
            aHits[i].m_fUnkC = -1.0f;
            aHits[i].m_iUnk10 = 0;
        }
        TVector4 vBox(0.2f, 0.2f, 0.2f, 1.0f);
        TINT iUnk = 0x27;
        TUnk7F063540WaterBombResult *pHit = static_cast<TUnk7F063540WaterBombResult *>(
            TUnk801958E8::ms_pSingleton->Unk7F063110(
                vOld, vBox, vDirection, &fDistance, &oMatrix.AsBasisVector4(BASISVECTOR_RIGHT), 0.0f, (TINT *)aHits,
                (TUnk7F068444 *)m_pUnk7C->m_pUnk20, 0, 0,
                (TINT)iFlag, (TINT)iUnk));
        if (pHit) {
            TObject *pObject = pHit->m_pUnk34;
            TFLOAT fHeight = m_vUnk20.w + 0.25f;
            if (pObject->GetClass()->IsA(&AShield::ms_oClass) &&
                !pObject->GetClass()->IsA(&AShieldPopper::ms_oClass)) {
                Unk7F1888E0();
                return;
            }

            TVector4 v58, v68;
            if (TUnk801958E8::ms_pSingleton->Unk7F063950(
                    fHeight, m_pUnk7C->m_pUnk20, &vOld, &v58, &v68)) {
                TMatrix44 oMat = TMatrix44::IDENTITY;
                if (TMath::Abs(v68.Unk7F299154(TVector4::VEC_POSZ)) >= 0.9f) {
                    oMat.Unk7F2933F8(v68, TVector4::VEC_POSZ);
                    TVector4 vUp = oMat.AsBasisVector4(BASISVECTOR_UP);
                    TVector4 vRight = oMat.AsBasisVector4(BASISVECTOR_RIGHT);
                    oMat.AsBasisVector4(BASISVECTOR_UP) = vRight;
                    vUp.x = -vUp.x;
                    vUp.y = -vUp.y;
                    vUp.z = -vUp.z;
                    oMat.AsBasisVector4(BASISVECTOR_RIGHT) = vUp;
                }
                m_vUnk10 = v58;
                v58.w += -0.09f;
                TVector4 vNew(v58);
                if (m_pUnk4C)
                    m_pUnk4C->Unk7F05BBDC(oMat);
                if (m_pUnk54)
                    m_pUnk54->Unk7F05BEC0(v58);
                if (m_pUnk50)
                    m_pUnk50->Unk7F05BBDC(oMat);
                m_vUnk20.Set(0.0f, 0.0f, 0.0f, 1.0f);
                Unk7F16C540();
                m_fUnk60 = 0.0f;
                m_iUnk5C = 2;
            } else {
                TFLOAT fDot = 2.0f * m_vUnk20.Unk7F299154(vBox);
                TVector4 vScaled(vBox);
                vScaled.Multiply(fDot);
                m_vUnk20.x -= vScaled.x;
                m_vUnk20.y -= vScaled.y;
                m_vUnk20.z -= vScaled.z;
                m_vUnk20.Multiply(0.5f);
                m_vUnk20.w = 3.0f;
                TVector4 vOffset;
                vOffset.Multiply(m_vUnk20, a_fDeltaTime);
                TVector4 vStep;
                vStep.Multiply(vOffset, 3.0f);
                m_vUnk10.Add(vStep);
            }
        }
        break;
    }
    case 2: {
        Unk7F16C540();
        TFLOAT fTime = m_fUnk60 + a_fDeltaTime;
        m_fUnk60 = fTime;
        if (fTime > 0.1f) {
            Unk7F1888E0();
        } else {
            TFLOAT fValue;
            if (fTime > 0.2f)
                fValue = (fTime - 0.1f) * 10.0f * -0.25f + 1.25f;
            else
                fValue = fTime * 10.0f * 0.75f + 0.5f;
            if (m_pUnk54) {
                m_pUnk54->m_vUnk20.Set(fValue, fValue, fValue, 1.0f);
            }
            if (m_pUnk4C)
                m_pUnk4C->m_vUnk20.Set(1.0f, 1.0f, 1.0f, 1.0f);
        }
        break;
    }
    case 3: {
        Unk7F16C540();
        TFLOAT fTime = m_fUnk60 + a_fDeltaTime;
        m_fUnk60 += a_fDeltaTime;
        m_fUnk64 += a_fDeltaTime;
        if (m_pUnk50) {
            if (!(m_fUnk64 < 1.0f)) {
                m_fUnk64 = 0.0f;
                m_pUnk50->m_vUnk20.Set(0.01f, 0.01f, 0.01f, 1.0f);
                m_pUnk50->Unk7F05C5A0(1.0f);
                m_pUnk50->Unk7F05C010(1);
            } else {
                TFLOAT fValue = m_fUnk64 * 3.0f;
                m_pUnk50->m_vUnk20.Set(fValue, fValue, fValue, 1.0f);
                if (!(1.0f - m_fUnk64 > 0.0f))
                    m_pUnk50->Unk7F05C010(0);
                else
                    m_pUnk50->Unk7F05C5A0(1.0f);
            }
        }
        TFLOAT fLimit = TUnk80195B70::ms_pSingleton->m_pUnk0->m_fUnk4;
        if (!(m_fUnk60 < fLimit)) {
            Unk7F188B00();
        } else if (fLimit - m_fUnk60 <= 3.0f) {
            TFLOAT f13 = 3.0f - (fLimit - m_fUnk60);
            TFLOAT f31 = f13 * 0.33333334f;
            TFLOAT fAngle = lbl_801984D0 * ((f31 * 3.0f) + 3.0f) * f13;
            TFLOAT fSin, fCos;
            TMath::SinCos(fAngle, fSin, fCos);
            TFLOAT f10 = (fSin + 1.0f) * 0.5f;
            TFLOAT f12 = f31 * 0.3f + 0.2f;
            TFLOAT f1 = f31 * 0.39999998f + 0.6f;
            f1 = f10 * (f1 - f12) + f12;
            if (m_pUnk54) {
                m_pUnk54->Unk7F05C5A0(f1);
                TFLOAT fGlow = f10 * 0.5f + 1.0f;
                m_pUnk54->m_vUnk20.Set(fGlow, fGlow, fGlow, 1.0f);
            }
            m_fUnk68 = f10 * 0.5f + 1.0f;
        }
        break;
    }
    case 4: {
        TFLOAT fTime = m_fUnk60 + a_fDeltaTime;
        m_fUnk60 = fTime;
        if (!(fTime < 0.3f)) {
            Unk7F1888E0();
        } else {
            AProjectile::Unk03(a_fDeltaTime);
            m_vUnk20.w -= a_fDeltaTime * -30.0f;
            if (m_pUnk54)
                m_pUnk54->Unk7F05BEC0(m_vUnk10);
            if (m_pUnk4C)
                m_pUnk4C->Unk7F05BEC0(m_vUnk10);
        }
        break;
    }
    }
    m_oUnk6C.Unk7F1E194C(TVector4::VEC_NEGY, 3.0f);
}

void AProjectilePopperMine::Unk04()
{
    if (m_iUnk5C == 3 && m_pUnk54)
        m_pUnk54->Unk7F05D8B4();
}

void AProjectilePopperMine::Unk06()
{
    TUnk7F1E16F0 *pEmitter = &m_oUnk6C;
    TBOOL bUnk = TTRUE;
    if (pEmitter->m_pUnk8 == 0)
        bUnk = TFALSE;
    if (bUnk)
        pEmitter->Unk7F1E187C();

    TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_801971C4, m_vUnk10, TVector4::VEC_NEGY, TTRUE);

    TString8 str1("fx_ddaytrooperexplosion");
    TString8 str2("fx_ddaytrooperexplosionadd");
    TVector4 v(0.992156982421875f, 0.5568600296974182f, 0.2980389893054962f, 1.0f);
    TUnk80195DB8::ms_pSingleton->Unk7F1FF90C(
        m_vUnk10, lbl_801971C0, lbl_801971BC, str1, str2, -1, v, 0, 0.35f);

    if (m_pUnk4C) {
        AModelInstance *pModel = m_pUnk4C.Get();
        m_pUnk4C = TNULL;
        lbl_801958A0->Unk7F05F410(pModel);
    }
    if (m_pUnk50) {
        AModelInstance *pModel = m_pUnk50.Get();
        m_pUnk50 = TNULL;
        lbl_801958A0->Unk7F05F410(pModel);
    }
    if (m_pUnk54) {
        AModelInstance *pModel = m_pUnk54.Get();
        m_pUnk54 = TNULL;
        lbl_801958A0->Unk7F05F410(pModel);
    }

    m_iUnk5C = 0;
    AProjectile::Unk06();
}

void AProjectilePopperMine::Unk7F18870C()
{
    TUnk80195B70Inner *pSettings = TUnk80195B70::ms_pSingleton->m_pUnk0;
    TFLOAT fUnk = m_iUnk58 == 0 ? pSettings->m_fUnk8 : pSettings->m_fUnkC;
    TUINT32 uiCount;
    AEntityHashResult *apFound = AEntityHash::ms_pSingleton->Unk7F075B94(
        &m_vUnk10, &uiCount, 0, 0, 500, 0, fUnk);

    ANTCharEntity *pOwner = static_cast<ANTCharEntity *>(m_pUnk7C);
    TUINT32 i = 0;
    TUINT32 iByte = 0;
    while (i < uiCount) {
        ANTWorldEntity *pEntity = apFound[iByte >> 3].m_pEntity;
        if (pEntity != pOwner &&
            pEntity->GetClass()->IsA(&ANTCharEntity::ms_oClass)) {
            ANTCharEntity *p = static_cast<ANTCharEntity *>(pEntity);
            TBOOL bOwnerFlag = pOwner->m_iUnk2B4 != 0;
            TBOOL bHit = p->Unk7F0846BC() != 0;
            TBOOL bHitFlag = p->m_iUnk2B4 != 0;
            if (!((!bOwnerFlag && (bHit || !bHitFlag)) ||
                  (bOwnerFlag && !bHit && !bHitFlag))) {
                ; // the other combinations do nothing
            } else if (!p->Unk7F084688()) {
                if ((TUINT32)(m_iUnk5C - 2) <= 1U) {
                    Unk7F188B00();
                    return;
                }
                Unk7F1888E0();
                return;
            }
        }
        i++;
        iByte += 8;
    }
}

void AProjectilePopperMine::Unk7F1888E0()
{
    TINT iType = m_pUnk7C && static_cast<ANTCharEntity *>(m_pUnk7C)->m_iUnk2B4 ? 0x33 : 0x4F;
    TVector4 v(m_vUnk10);
    TUINT32 uiCount;
    AEntityHashResult *apFound = AEntityHash::ms_pSingleton->Unk7F075B94(
        &v, &uiCount, 0, 0, 500, 0, TUnk80195B70::ms_pSingleton->m_pUnk0->m_fUnk10);
    TObject *pOwner = m_pUnk7C ? static_cast<TObject *>(m_pUnk7C) : TNULL;

    TUINT32 i = 0;
    TUINT32 iByte = 0;
    while (i < uiCount) {
        ANTWorldEntity *pEntity = apFound[iByte >> 3].m_pEntity;
        if (pEntity->GetClass()->IsA(&ANTCharEntity::ms_oClass)) {
            ANTCharEntity *p = static_cast<ANTCharEntity *>(pEntity);
            if (!p->Unk7F084688() && !p->Unk7F0846BC())
                p->Unk7F084650(pOwner, iType, &v);
        } else if (pEntity->GetClass()->IsA(&AShield::ms_oClass)) {
            pEntity->Unk7F084650(pOwner, iType, &v);
        }
        i++;
        iByte += 8;
    }
    Unk06();
}

void AProjectilePopperMine::Unk7F188B00()
{
    if (m_pUnk50)
        m_pUnk50->Unk7F05C010(0);
    m_fUnk60 = 0.0f;
    m_oUnk6C.Unk7F1E187C();
    m_iUnk5C = 4;

    TVector4 v8;
    TVector4 v18;
    v18.Multiply(TVector4::VEC_NEGY, 8.0f);
    m_vUnk20 = v18;
    v8 = v18;
    TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(
        lbl_80196F44, m_vUnk10, TVector4::VEC_NEGY, TTRUE);
}

void AProjectilePopperMine::Unk05(const TVector4 &a_rUnk10, const TVector4 &a_rUnk20)
{
    if (m_pUnk4C == TNULL) {
        AModelInstance *pModel;
        {
            TString8 str("planktonpoppermine");
            pModel = lbl_801958A0->Unk7F05F25C(str);
            m_pUnk4C = pModel;
        }
        if (pModel) {
            pModel->m_vUnk20.Set(0.5f, 0.5f, 0.5f, 1.0f);
            pModel->Unk7F05C010(1);
        }
    }

    if (m_pUnk50 == TNULL) {
        AModelInstance *pModel;
        {
            TString8 str("planktonpopperminepulse");
            pModel = lbl_801958A0->Unk7F05F25C(str);
            m_pUnk50 = pModel;
        }
        if (pModel) {
            pModel->Unk7F05C808();
            pModel->Unk7F05C010(0);
        }
    }

    if (m_pUnk54 == TNULL) {
        AModelInstance *pModel;
        {
            TString8 str("planktonpoppermineglow");
            pModel = lbl_801958A0->Unk7F05F25C(str);
            m_pUnk54 = pModel;
        }
        if (pModel) {
            pModel->Unk7F05C808();
            pModel->m_uiUnk14 |= 0x10;
            pModel->Unk7F05C010(0);
        }
    }

    TFLOAT fMin = 5.0f;
    TFLOAT fFrom = fMin * s_fDegToRadSpawn;
    TFLOAT fMax = 30.0f;
    TFLOAT fTo = fMax * s_fDegToRadSpawn;
    m_fUnk40 = fFrom + (fTo - fFrom) * ARandom::ms_pSingleton->m_oRandom.GetFloat();
    m_fUnk44 = fTo + (fFrom - fTo) * ARandom::ms_pSingleton->m_oRandom.GetFloat();
    m_fUnk48 = fFrom + (fTo - fFrom) * ARandom::ms_pSingleton->m_oRandom.GetFloat();

    m_vUnk10 = a_rUnk10;
    m_vUnk20 = a_rUnk20;
    m_iUnk30 = 1;
    Unk7F16C540();
    m_iUnk5C = 1;
    m_fUnk68 = 1.0f;
    m_oUnk6C.Unk7F1E1740();
}

// A -1.0f follows Unk05's constants in the original .rodata but no code
// reads it: a constant of a function the original linker removed. This
// stand-in gives it; the function itself is unknown.
TFLOAT AProjectilePopperMine::UnkStripped1() { return -1.0f; }

void AProjectilePopperMine::Unk7F189168(ANTWorldEntity *a_pOwner)
{
    m_pUnk7C = a_pOwner;
}
