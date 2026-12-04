// Unit 0x7F16E12C-0x7F16F954 (was game/Unk7F16E12C.cpp):
// AProjectileCrockerPowerDrain (include/game/AProjectileCrockerPowerDrain.h).

#include <new>
// The original's .rodata has TRenderName.h's message and TTextureFactory's
// names after "bad_alloc", before this unit's floats and strings.
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "toshi/TMath.h"
#include "game/AProjectileCrockerPowerDrain.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/ACalamitous.h"
#include "game/AEntityHash.h"
#include "game/AGndMotorComponent.h"
#include "game/AMotorComponent.h"
#include "game/ANTWorldEntity.h"
#include "game/AParticle.h"
#include "game/AParticleEmitter.h"
#include "game/AParticleSystemGeneric.h"
#include "game/APlayerEntity.h"
#include "game/TUnk7F05EF50.h"
#include "game/TUnk801958E8.h"
#include "game/TUnk8019599C.h"
#include "toshi/TString8.h"

// Pooled effect names (a TPString8Initialiser table fills them in).
extern TPString8 lbl_80196ED8;
extern TPString8 lbl_80196EDC;
extern TPString8 lbl_80196EE0;
extern TPString8 lbl_80196EE8;
extern TPString8 lbl_80196EEC;
extern TPString8 lbl_80196F94;

extern TINT lbl_80198068 __asm__("lbl_80198068");
extern const TFLOAT lbl_801984C8;
extern const TFLOAT lbl_801984D0;
TFLOAT Unk7F312390(TFLOAT a_fValue) __asm__("fn_7F312390");
// AModelInstance's fn_7F05BF24 with its output: the translation of the
// model's world transform (AModelInstance.h declares it with no argument for
// AProjectileAirBlastVortex, and both can't share the label in the class).
void Unk7F05BF24(AModelInstance *a_pModel, TVector4 &a_rOut) __asm__("fn_7F05BF24");

TDEFINE_CLASS(AProjectileCrockerPowerDrain, AProjectile, 0x10000, 16);

AProjectileCrockerPowerDrain::AProjectileCrockerPowerDrain()
    : AProjectile(0x1D), m_iState(0), m_pOwner(TNULL), m_pHitPlayer(TNULL), m_pUnk4C(TNULL), m_pUnk50(TNULL),
      m_pUnk54(TNULL), m_iStarBone(-1), m_fTime(0.0f),
      m_oBurst(lbl_80196EDC, TUnk8019599C::ms_pSingleton->m_pUnk34->m_iUnk04,
               TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk00)
{
    for (TINT i = 0; i < 2; i++) {
        m_aRings[i] = TNULL;
        m_afRingTimes[i] = 1.5f;
        m_afRingScales[i] = 0.01f;
    }
}

AProjectileCrockerPowerDrain::~AProjectileCrockerPowerDrain() {}

void AProjectileCrockerPowerDrain::Unk05(const TVector4 &a_rUnk10, const TVector4 &a_rUnk20)
{
    m_vUnk10 = a_rUnk10;
    m_vUnk20 = a_rUnk20;
    m_iUnk30 = 1;
    Unk7F16C540();
    m_vUnk130 = m_vUnk20;

    TVector4 oDirection(a_rUnk20);
    oDirection.Normalise();
    m_pUnk50 = TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_80196ED8, m_vUnk10, oDirection, TFALSE);
    m_pUnk4C = TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_80196F94, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
    if (m_pUnk4C) {
        m_pUnk54 = m_pUnk4C->GetEmitter(lbl_80196F94)->Unk7F233D80();
        if (m_pUnk54) {
            m_pUnk54->m_fUnk5C = 0.0f;
            m_pUnk54->m_vUnk10 = m_vUnk10;
        }
    } else {
        m_pUnk54 = TNULL;
    }

    TMatrix44 oMatrix = TMatrix44::IDENTITY;
    const TVector4 &rDirection = oDirection;
    const TVector4 &rDown = TVector4::VEC_NEGY;
    if (!(TMath::Abs(rDirection.Unk7F299154(rDown)) <= 0.9f))
        oMatrix.Unk7F2933F8(rDirection, TVector4::VEC_POSX);
    else
        oMatrix.Unk7F2933F8(rDirection, rDown);

    m_oModel = TUnk7F05EF50::ms_pSingleton->Unk7F05F25C(TString8("crocker_missile", 0));
    m_oModel->Unk7F05C010(0);
    m_oModel->Unk7F05BEC0(a_rUnk10);
    m_oModel->Unk7F05BBDC(oMatrix);
    m_iStarBone = m_oModel->Unk7F05C1C0(TString8("ch_locator_star", 0));
    m_fTime = 0.0f;
    m_iState = 1;
    for (TINT i = 0; i < 2; i++) {
        m_aRings[i] = TUnk7F05EF50::ms_pSingleton->Unk7F05F25C(TString8("fx_spawnring", 0));
        m_aRings[i]->Unk7F05C010(0);
        m_aRings[i]->Unk7F05CBEC();
        m_aRings[i]->Unk7F05BBDC(TMatrix44::IDENTITY);
        m_afRingScales[i] = 2.0f;
        m_afRingTimes[i] = 1.5f;
        // (The original reads the first ring's scale for both.)
        m_aRings[i]->m_vUnk20.Set(m_afRingScales[0], m_afRingScales[0], m_afRingScales[0], 1.0f);
    }
}

void AProjectileCrockerPowerDrain::Unk03(TFLOAT a_fDeltaTime)
{
    m_fTime += a_fDeltaTime;
    switch (m_iState) {
    case 0:
        break;
    case 1: {
        m_oModel->Unk7F05C010(1);
        TMatrix44 oStar = TMatrix44::IDENTITY;
        m_oModel->Unk7F05C25C(m_iStarBone, oStar);
        if (m_pUnk50)
            m_pUnk50->m_vPosition = oStar.GetTranslation();
        if (m_pUnk54) {
            m_pUnk54->m_vUnk10 = oStar.GetTranslation();
            m_pUnk54->m_fUnk5C = Unk7F312390(m_fTime * lbl_801984D0 * 5.0f) * 0.15f + 0.85f;
        }

        TVector4 oPrevious(m_vUnk10);
        TVector4 oDirection(m_vUnk20);
        oDirection.Normalise();
        Unk7F16F560(a_fDeltaTime);
        AProjectile::Unk03(a_fDeltaTime);

        TFLOAT fDistance = TVector4::Distance(oPrevious, m_vUnk10);
        TUnk7F063540Hits oHits;
        oHits.m_iCount = 0;
        TUnk7F0649Hit *pRecord = oHits.m_aHits;
        for (TINT i = 0x100; i != 0; i--, pRecord++) {
            pRecord->m_iUnk0 = 0;
            pRecord->m_iUnk4 = -1;
            pRecord->m_iUnk8 = -1;
            pRecord->m_fUnkC = -1.0f;
            pRecord->m_iUnk10 = 0;
        }

        TUnk7F068444 *pHit = TUnk801958E8::ms_pSingleton->Unk7F063540(
            oPrevious, oDirection, fDistance, &oHits, m_pOwner->m_pUnk20, TNULL, 0, -0x294, lbl_80198068);
        if (m_fTime > 3.0f || (pHit && !pHit->m_pUnk34->IsA(&ACalamitous::ms_oClass))) {
            if (pHit && pHit->m_pUnk34->IsA(&APlayerEntity::ms_oClass)) {
                TObject &rObject = *pHit->m_pUnk34;
                m_pHitPlayer = &static_cast<APlayerEntity &>(rObject);
            }
            m_fTime = 0.0f;
            Unk7F16F2D0();
            m_oModel->Unk7F05C010(0);

            TVector4 oPosition = TVector4::VEC_ZERO;
            if (m_pHitPlayer) {
                TFLOAT fHeight = 3.0f;
                if (TUnk801958E8::ms_pSingleton->Unk7F063540(m_vUnk10, TVector4::VEC_POSY, fHeight, &oHits,
                                                             m_pOwner->m_pUnk20, TNULL, 1, -0xB1, 0x27))
                    oPosition = m_vUnk10 + TVector4::VEC_POSY * fHeight;
                else
                    oPosition = m_vUnk10 + oDirection * fDistance;
            } else {
                oPosition = m_vUnk10 + oDirection * fDistance;
            }
            oPosition.y += -0.02f;

            for (TINT i = 0; i < 2; i++) {
                m_aRings[i]->Unk7F05BEC0(oPosition);
                m_aRings[i]->Unk7F05C010(1);
            }

            m_pUnk4C = TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_80196EE0, oPosition, TVector4::VEC_NEGY, TTRUE);
            if (m_pUnk4C) {
                AParticleEmitter *pEmitter = m_pUnk4C->GetEmitter(lbl_80196EE0);
                m_oHitMatrix = TMatrix44::IDENTITY;
                m_oHitMatrix.RotateX(lbl_801984C8 * 0.5f);
                m_oHitMatrix.SetTranslation(oPosition);
                AParticle *pParticle = pEmitter->Unk7F233D80();
                if (pParticle) {
                    pParticle->m_vUnk10 = m_vUnk10;
                    pParticle->m_pUnk6C = &m_oHitMatrix;
                }
            }

            oPosition.y += -0.25f;
            TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_80196EEC, oPosition, TVector4::VEC_NEGY, TTRUE);
            TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_80196EE8, oPosition, TVector4::VEC_NEGY, TTRUE);

            TMatrix44 oBurst = TMatrix44::IDENTITY;
            oBurst.RotateX(lbl_801984C8 * 0.5f);
            oBurst.SetTranslation(oPosition);
            m_oBurst.Unk7F1E6E70(oBurst);
            Unk7F16F424();
            m_iState = 2;
        }
        if (m_oModel)
            m_oModel->Unk7F05BEC0(m_vUnk10);
        break;
    }
    case 2:
        Unk7F16F350(a_fDeltaTime, 0);
        if (!(m_fTime <= 0.5f)) {
            m_iState = 3;
            TVector4 oPosition;
            Unk7F05BF24(m_aRings[0], oPosition);
            oPosition.y += -0.25f;
            TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_80196EE8, oPosition, TVector4::VEC_NEGY, TTRUE);
            Unk7F16F350(a_fDeltaTime, 1);
        }
        m_oBurst.Unk7F1E7084(a_fDeltaTime);
        break;
    case 3: {
        TUnk7F1E6E18 *pBurst = &m_oBurst;
        Unk7F16F350(a_fDeltaTime, 0);
        Unk7F16F350(a_fDeltaTime, 1);
        pBurst->Unk7F1E7084(a_fDeltaTime);
        if (pBurst->m_fUnkC == -1.0f && m_afRingTimes[0] == 0.0f && m_afRingTimes[1] == 0.0f)
            Unk06();
        break;
    }
    }
}

void AProjectileCrockerPowerDrain::Unk06()
{
    AModelInstance *pModel = m_oModel.Get();
    if (pModel) {
        m_oModel = TNULL;
        TUnk7F05EF50::ms_pSingleton->Unk7F05F410(pModel);
    }
    for (TINT i = 0; i < 2; i++) {
        if (m_aRings[i]) {
            AModelInstance *pRing = m_aRings[i];
            m_aRings[i] = TNULL;
            TUnk7F05EF50::ms_pSingleton->Unk7F05F410(pRing);
        }
    }
    Unk7F16F2D0();
    m_pHitPlayer = TNULL;
    m_iState = 0;
    AProjectile::Unk06();
}

void AProjectileCrockerPowerDrain::Unk07()
{
    m_oBurst.Unk7F1E70D4();
    Unk06();
}

void AProjectileCrockerPowerDrain::Unk7F16F2D0()
{
    if (m_pUnk50) {
        m_pUnk50->Unk7F22CF48(0, 1);
        m_pUnk50 = TNULL;
    }
    if (m_pUnk54) {
        m_pUnk54->Reset();
        m_pUnk54->m_pUnk6C = TNULL;
        m_pUnk54 = TNULL;
    }
    if (m_pUnk4C) {
        m_pUnk4C->Unk7F22CF78();
        m_pUnk4C = TNULL;
    }
}

void AProjectileCrockerPowerDrain::Unk7F16F350(TFLOAT a_fDeltaTime, TINT a_iIndex)
{
    m_afRingScales[a_iIndex] += a_fDeltaTime * 1.5f;
    m_aRings[a_iIndex]->m_vUnk20.Set(m_afRingScales[a_iIndex], m_afRingScales[a_iIndex], m_afRingScales[a_iIndex], 1.0f);
    m_afRingTimes[a_iIndex] -= a_fDeltaTime;
    if (!(m_afRingTimes[a_iIndex] >= 0.0f))
        m_afRingTimes[a_iIndex] = 0.0f;
    TFLOAT fAlpha = m_afRingTimes[a_iIndex] * (1.0f / 1.5f);
    if (!(fAlpha <= 0.66f))
        m_aRings[a_iIndex]->Unk7F05C5A0(1.0f);
    else
        m_aRings[a_iIndex]->Unk7F05C5A0(fAlpha * (1.0f / 0.66f));
}

void AProjectileCrockerPowerDrain::Unk7F16F424()
{
    TUINT32 uiCount;
    AEntityHashResult *apFound =
        AEntityHash::ms_pSingleton->Unk7F075B94(&m_vUnk10, &uiCount, TNULL, 0, 500, 0, 3.0f);
    for (TUINT32 i = 0; i < uiCount; i++) {
        if (apFound[i].m_pEntity->IsA(&APlayerEntity::ms_oClass)) {
            ANTWorldEntity *pEntity = apFound[i].m_pEntity;
            AMotorComponent *pMotor = (AMotorComponent *)pEntity->m_oComponents.m_pMotor;
            if (pMotor->IsA(&AGndMotorComponent::ms_oClass) && pMotor->Unk15())
                pEntity->Unk7F084650(static_cast<TObject *>(m_pOwner), 0x5B, &m_vUnk10);
        }
    }
}

void AProjectileCrockerPowerDrain::Unk7F16F560(TFLOAT a_fDeltaTime)
{
    TMatrix44 oMatrix;
    m_oModel->Unk7F05BDBC(oMatrix);
    TVector4 &rRight = oMatrix.AsBasisVector4(BASISVECTOR_RIGHT);
    TVector4 &rUp = oMatrix.AsBasisVector4(BASISVECTOR_UP);
    TVector4 &rForward = oMatrix.AsBasisVector4(BASISVECTOR_FORWARD);

    TFLOAT fRight = rRight.Unk7F299154(m_vUnk130);
    TFLOAT fSign = TMath::Sign(fRight);
    fRight -= m_fTime * (fSign * 4.0f);
    if (!(fRight * fSign >= 0.0f))
        fRight = 0.0f;

    TFLOAT fUp = rUp.Unk7F299154(m_vUnk130);
    fSign = TMath::Sign(fUp);
    fUp -= m_fTime * (fSign * 4.0f);
    if (!(fUp * fSign >= 0.0f))
        fUp = 0.0f;

    TFLOAT fForward = rForward.Unk7F299154(m_vUnk130);
    TFLOAT fT = m_fTime + 0.3f;
    fForward += TMath::Abs(fT * fT * fT) * 10.0f;
    if (!(fForward <= 20.0f))
        fForward = 20.0f;
    if (!(fForward <= 3.0f) && m_pUnk50)
        m_pUnk50->Start();

    m_vUnk20 = rForward * fForward + rRight * fRight + rUp * fUp;
}

void AProjectileCrockerPowerDrain::Unk7F16F818(const TVector4 &a_rVelocity)
{
    m_vUnk20 = a_rVelocity;
    m_vUnk130 = a_rVelocity;
}
