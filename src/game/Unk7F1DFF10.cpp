// game/Unk7F1DFF10.cpp (0x7F1DFF10-0x7F1E0AA8): the missile helper's shot
// TUnk7F1DFF10 (include/game/TUnk7F1DFF10.h).

#include <new>
// The original's .rodata has TRenderName.h's message and TTextureFactory.h's
// two HAL names after "bad_alloc".
#include "toshi/TTextureFactory.h"
#include "toshi/TMemory.h"
#include "game/TUnk7F1DFF10.h"
#include "game/AParticle.h"
#include "game/TUnk8019599C.h"
#include "game/ANTWorldEntity.h"
#include "game/AParticleEmitter.h"
#include "game/TUnk801958E8.h"
#include "game/TUnk7F063540.h"
#include "toshi/TMath.h"
#include "toshi/TMatrix44.h"
#include "game/AEntityHash.h"
#include "game/ANTCharEntity.h"
#include "game/AGndMotorComponent.h"
#include "game/TUnk7F074AB4.h"
#include "game/AShield.h"
#include "game/APropInteractable.h"
#include "game/APropBreakable.h"
#include "game/AIceCube.h"

extern const TFLOAT lbl_801984CC;
extern const TFLOAT lbl_801984C8;
TFLOAT Unk7F311380(TFLOAT a_fValue) __asm__("fn_7F311380");

// 50 degrees in radians: evaluated by the unit's static initialiser.
static inline TFLOAT DegreesToRadians(TFLOAT a_fDegrees) { return a_fDegrees * 0.0174532942f; }
static TFLOAT s_fShotMaxTilt = DegreesToRadians(50.0f);

TUnk7F1DFF10::TUnk7F1DFF10(TINT a_iMask, const TPString8 &a_rName, TFLOAT a_fUnk)
    : m_pParticle(TNULL), m_fUnk0C(0.0f), m_iUnk18(0), m_iMask1C(a_iMask),
      m_oUnk20(a_rName, *(const TINT *)&TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk04,
               TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk00)
{
    m_fUnk84 = a_fUnk;
    m_fUnk88 = 0.01f;
    m_fUnk90 = -90.0f;
    m_fUnk8C = 0.0f;
    m_fUnk94 = 0.0f;
}

TUnk7F1DFF10::~TUnk7F1DFF10()
{
}

void TUnk7F1DFF10::Unk7F1E0024(void *a_pEntity, AParticle *a_pParticle, TINT a_iUnk1, const TVector4 &a_rPosition,
                               TINT a_iUnk2, TFLOAT a_fUnk1, TFLOAT a_fUnk2, TFLOAT a_fUnk3, TFLOAT a_fUnk4)
{
    m_iUnk04 = a_iUnk1;
    m_fUnk10 = 0.1f;
    m_iUnk18 = a_iUnk2;
    m_fUnk84 = a_fUnk1;
    m_fUnk90 = a_fUnk3;
    m_fUnk14 = a_fUnk2;
    m_fUnk88 = a_fUnk4 * 0.84589f;
    m_pUnk00 = a_pEntity;
    m_pParticle = a_pParticle;
    m_fUnk0C = a_fUnk4;
    m_fUnk8C = a_fUnk4;

    TVector4 vPosition = a_rPosition;
    vPosition.y += -0.02f;
    m_fUnk94 = vPosition.y;
    a_pParticle->m_vUnk10 = vPosition;

    TVector4 vNormal = TVector4::VEC_NEGY;
    TUnk7F063540Hits oHits;
    TFLOAT fDistance = 3.0f;
    oHits.m_iCount = 0;
    for (TINT j = 0; j < 0x100; j++) {
        TUnk7F0649Hit *pHitData = &oHits.m_aHits[j];
        pHitData->m_iUnk0 = 0;
        pHitData->m_iUnk4 = -1;
        pHitData->m_iUnk8 = -1;
        pHitData->m_fUnkC = -1.0f;
        pHitData->m_iUnk10 = 0;
    }
    TUnk7F068444 *pHit = TUnk801958E8::ms_pSingleton->Unk7F063540(
        vPosition, TVector4::VEC_POSY, fDistance, &oHits, ((ANTWorldEntity *)a_pEntity)->m_pUnk20, TNULL, 1, -0xB1, 0x27);
    if (pHit != TNULL) {
        TUnk7F063540HitsIterator oCur = oHits.Begin();
        TUnk7F063540HitsIterator oEnd = oHits.End();
        if (oCur.m_iIndex != oEnd.m_iIndex || oCur.m_pHits != oEnd.m_pHits) {
            TUnk7F0649Hit *pHitData = &oCur.m_pHits->m_aHits[oCur.m_iIndex];
            vNormal = Unk7F067D3C(pHitData);
            TFLOAT fAngleX = Unk7F311380(-vNormal.z);
            TMath::Clip(fAngleX, -s_fShotMaxTilt, s_fShotMaxTilt);
            TFLOAT fAngleZ = Unk7F311380(-vNormal.x);
            TMath::Clip(fAngleZ, -s_fShotMaxTilt, s_fShotMaxTilt);
            TFLOAT fX = -fAngleX - lbl_801984CC;
            TFLOAT fZ = -fAngleZ - lbl_801984C8;
            if (m_pParticle->m_uiUnk68 & 1) {
                m_pParticle->m_vUnk40.z = fZ;
            } else if (!(m_pParticle->m_uiUnk68 & 4)) {
                m_pParticle->m_vUnk40.x = fX;
                m_pParticle->m_vUnk40.y = 0.0f;
                m_pParticle->m_vUnk40.z = fZ;
            }
        }
    }
    m_pParticle->m_fUnk5C = m_fUnk84 * m_fUnk10;
    m_iUnk80 = m_pParticle->m_uiColour;
    vPosition.y += TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk08;
    TMatrix44 oMatrix;
    TVector4 vUp = vPosition;
    if (TMath::Abs(vNormal.Unk7F299154(TVector4::VEC_NEGY)) <= 0.9f)
        oMatrix.Unk7F2933F8(vNormal, TVector4::VEC_POSZ);
    else
        oMatrix.Unk7F2933F8(vNormal, TVector4::VEC_NEGY);
    m_oUnk20.Unk7F1E6E70(oMatrix);
}

// Runs the shot down: the ring grows (its speed rises over the shot's life
// to at least 2), fades out over the last m_fUnk88 seconds, and hits each
// entity near its edge and within one unit of its height once: characters of
// the shot's side standing on the ground, shields of that side (pushed out
// from the centre), and interactable, breakable or ice-cube props. TFALSE once
// the shot has ended.
TBOOL TUnk7F1DFF10::Unk7F1E03A8(TFLOAT a_fDeltaTime)
{
    if (!(m_fUnk0C > 0.0f))
        return TFALSE;
    m_fUnk0C -= a_fDeltaTime;
    if (!(m_fUnk0C > 0.0f)) {
        m_pParticle->Reset();
        m_pParticle = TNULL;
        return TFALSE;
    }
    m_oUnk20.Unk7F1E7084(a_fDeltaTime);
    m_fUnk14 += (m_fUnk8C - m_fUnk0C) / m_fUnk8C * m_fUnk90 * a_fDeltaTime;
    TFLOAT fMinSpeed = 2.0f;
    m_fUnk14 = TMath::Max(m_fUnk14, fMinSpeed);
    m_fUnk10 += m_fUnk14 * a_fDeltaTime;
    m_pParticle->m_fUnk5C = m_fUnk84 * m_fUnk10;
    if (!(m_fUnk88 <= m_fUnk0C)) {
        TUINT32 uiColour = m_iUnk80;
        TFLOAT fAlpha = m_fUnk0C / m_fUnk88;
        TINT iA = (TINT)(fAlpha * (1.0f / 255.0f) * (TFLOAT)(TINT)(uiColour & 0xFF) * 255.0f);
        TINT iR = (TINT)((TFLOAT)(TINT)(uiColour >> 24) * (1.0f / 255.0f) * 255.0f);
        TINT iG = (TINT)((TFLOAT)(TINT)((uiColour >> 16) & 0xFF) * (1.0f / 255.0f) * 255.0f);
        TINT iB = (TINT)((TFLOAT)(TINT)((uiColour >> 8) & 0xFF) * (1.0f / 255.0f) * 255.0f);
        m_pParticle->m_uiColour = (iR << 24) | (iG << 16) | (iB << 8) | iA;
    }
    TVector4 vCentre = m_pParticle->m_vUnk10;
    TFLOAT fRadius = m_fUnk84 * m_fUnk10 * 0.44f;
    TUINT32 uiCount;
    AEntityHashResult *aResults =
        AEntityHash::ms_pSingleton->Unk7F075B94(&vCentre, &uiCount, TNULL, 0, 500, 0, fRadius);
    for (TUINT32 i = 0; i < uiCount; i++) {
        TFLOAT fHeight = m_fUnk94 - aResults[i].m_pEntity->m_vTranslation.y;
        if ((!(fHeight >= 0.0f) && fHeight > -1.0f) || (!(fHeight <= 0.0f) && !(fHeight >= 1.0f))) {
            if (aResults[i].m_pEntity->IsA(&ANTCharEntity::ms_oClass)) {
                ANTCharEntity *pChar = (ANTCharEntity *)aResults[i].m_pEntity;
                if ((TINT)pChar->Unk7F0803B8() == m_iUnk18) {
                    TUnk7F074AB4 *pMotor = pChar->m_oComponents.m_pMotor;
                    if (pMotor->IsA(&AGndMotorComponent::ms_oClass) && pMotor->Unk15())
                        pChar->Unk7F084650(static_cast<TObject *>((ANTWorldEntity *)m_pUnk00), m_iUnk04,
                                           &m_pParticle->m_vUnk10);
                }
            } else if (aResults[i].m_pEntity->IsA(&AShield::ms_oClass)) {
                AShield *pShield = (AShield *)aResults[i].m_pEntity;
                if (pShield->Unk7F1ED4D4() == m_iUnk18) {
                    TVector4 vDir = pShield->m_vTranslation;
                    vDir -= m_pParticle->m_vUnk10;
                    vDir.w = 0.0f;
                    vDir.Normalise();
                    const TVector4 &rCentre = m_pParticle->m_vUnk10;
                    TVector4 vHit = rCentre + vDir * fRadius;
                    pShield->Unk7F084650(static_cast<TObject *>((ANTWorldEntity *)m_pUnk00), m_iUnk04, &vHit);
                }
            } else if (aResults[i].m_pEntity->IsA(&APropInteractable::ms_oClass) ||
                       aResults[i].m_pEntity->IsA(&APropBreakable::ms_oClass)) {
                aResults[i].m_pEntity->Unk7F084650(static_cast<TObject *>((ANTWorldEntity *)m_pUnk00), m_iUnk04,
                                                   &m_pParticle->m_vUnk10);
            } else if (aResults[i].m_pEntity->IsA(&AIceCube::ms_oClass)) {
                aResults[i].m_pEntity->Unk7F084650(static_cast<TObject *>((ANTWorldEntity *)m_pUnk00), m_iUnk04,
                                                   &m_pParticle->m_vUnk10);
            }
        }
    }
    return TTRUE;
}
