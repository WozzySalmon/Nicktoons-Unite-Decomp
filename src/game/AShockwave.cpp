// game/AShockwave.cpp (0x7F1DFF10-0x7F1E0AA8): the missile helper's shot
// AShockwave (include/game/AShockwave.h).

#include <new>
// The original's .rodata has TRenderName.h's message and TTextureFactory.h's
// two HAL names after "bad_alloc".
#include "toshi/TTextureFactory.h"
#include "toshi/TMemory.h"
#include "game/AShockwave.h"
#include "game/AParticle.h"
#include "game/AGameplayData.h"
#include "game/ANTWorldEntity.h"
#include "game/AParticleEmitter.h"
#include "game/ACollisionManager2.h"
#include "game/ACollisionHitView.h"
#include "toshi/TMath.h"
#include "toshi/TMatrix44.h"
#include "game/AEntityHash.h"
#include "game/ANTCharEntity.h"
#include "game/AGndMotorComponent.h"
#include "game/AMotorComponentView.h"
#include "game/AShield.h"
#include "game/APropInteractable.h"
#include "game/APropBreakable.h"
#include "game/AIceCube.h"

extern const TFLOAT g_fHalfPi;
extern const TFLOAT g_fPi;
TFLOAT Unk7F311380(TFLOAT a_fValue) __asm__("fn_7F311380");

// 50 degrees in radians: evaluated by the unit's static initialiser.
static inline TFLOAT DegreesToRadians(TFLOAT a_fDegrees) { return a_fDegrees * 0.0174532942f; }
static const TFLOAT s_fShotMaxTilt = DegreesToRadians(50.0f);

AShockwave::AShockwave(TINT a_iMask, const TPString8 &a_rName, TFLOAT a_fUnk)
    : m_pParticle(TNULL), m_fTimeLeft(0.0f), m_iPhase(0), m_iMask1C(a_iMask),
      m_oDustRing(a_rName, *(const TINT *)&AGameplayData::ms_pSingleton->m_pEffects->m_iDustRingCount,
               AGameplayData::ms_pSingleton->m_pEffects->m_fDustRingDelay)
{
    m_fScale = a_fUnk;
    m_fDuration = 0.01f;
    m_fSpeed = -90.0f;
    m_fGrowDuration = 0.0f;
    m_fHeight = 0.0f;
}

AShockwave::~AShockwave()
{
}

void AShockwave::Start(void *a_pEntity, AParticle *a_pParticle, TINT a_iUnk1, const TVector4 &a_rPosition,
                               TINT a_iUnk2, TFLOAT a_fUnk1, TFLOAT a_fUnk2, TFLOAT a_fUnk3, TFLOAT a_fUnk4)
{
    m_iAttackType = a_iUnk1;
    m_fSize = 0.1f;
    m_iPhase = a_iUnk2;
    m_fScale = a_fUnk1;
    m_fSpeed = a_fUnk3;
    m_fGrowth = a_fUnk2;
    m_pOwner = a_pEntity;
    m_pParticle = a_pParticle;
    m_fTimeLeft = a_fUnk4;
    m_fGrowDuration = a_fUnk4;
    m_fDuration = a_fUnk4 * 0.845714f;

    TVector4 vPosition = a_rPosition;
    vPosition.y += -0.02f;
    m_fHeight = vPosition.y;
    a_pParticle->m_vPosition = vPosition;

    TVector4 vNormal = TVector4::VEC_NEGY;
    TFLOAT fDistance = 3.0f;
    ACollisionHitList oHits;
    ACollisionObject *pHit = ACollisionManager2::ms_pSingleton->CollideRay(
        vPosition, TVector4::VEC_POSY, fDistance, &oHits, ((ANTWorldEntity *)a_pEntity)->m_pCollision, TNULL, 1, -0xB1, 0x27);
    if (pHit != TNULL) {
        ACollisionHitListIterator oCur = oHits.Begin();
        ACollisionHitListIterator oEnd = oHits.End();
        if (oCur != oEnd) {
            ACollisionHitRecord *pHitData = &oCur.m_pHits->m_aHits[oCur.m_iIndex];
            vNormal = GetHitNormal(pHitData);
            TFLOAT fAngleX = Unk7F311380(-vNormal.z);
            TMath::Clip(fAngleX, -s_fShotMaxTilt, s_fShotMaxTilt);
            TFLOAT fAngleZ = Unk7F311380(-vNormal.x);
            TMath::Clip(fAngleZ, -s_fShotMaxTilt, s_fShotMaxTilt);
            m_pParticle->SetAngles(-fAngleX - g_fHalfPi, 0.0f, -fAngleZ - g_fPi);
        }
    }
    m_pParticle->m_fSize = m_fScale * m_fSize;
    m_iStartColour = m_pParticle->m_uiColour;
    vPosition.y += AGameplayData::ms_pSingleton->m_pEffects->m_fShockwaveHeight;
    TMatrix44 oMatrix;
    oMatrix.SetTranslation(vPosition);
    if (TMath::Abs(TVector4::DotProduct3(vNormal, TVector4::VEC_NEGY)) > 0.9f)
        oMatrix.LookAtDirection(vNormal, TVector4::VEC_POSZ);
    else
        oMatrix.LookAtDirection(vNormal, TVector4::VEC_NEGY);
    m_oDustRing.StartDelayed(oMatrix);
}

// Runs the shot down: the ring grows (its speed rises over the shot's life
// to at least 2), fades out over the last m_fUnk88 seconds, and hits each
// entity near its edge and within one unit of its height once: characters of
// the shot's side standing on the ground, shields of that side (pushed out
// from the centre), and interactable, breakable or ice-cube props. TFALSE once
// the shot has ended.
TBOOL AShockwave::Update(TFLOAT a_fDeltaTime)
{
    if (m_fTimeLeft <= 0.0f)
        return TFALSE;
    m_fTimeLeft -= a_fDeltaTime;
    if (m_fTimeLeft <= 0.0f) {
        m_pParticle->Reset();
        m_pParticle = TNULL;
        return TFALSE;
    }
    m_oDustRing.Update(a_fDeltaTime);
    m_fGrowth += (m_fGrowDuration - m_fTimeLeft) / m_fGrowDuration * m_fSpeed * a_fDeltaTime;
    TFLOAT fMinSpeed = 2.0f;
    m_fGrowth = TMath::Max(m_fGrowth, fMinSpeed);
    m_fSize += m_fGrowth * a_fDeltaTime;
    m_pParticle->m_fSize = m_fScale * m_fSize;
    if (m_fDuration > m_fTimeLeft) {
        TUINT32 uiColour = m_iStartColour;
        TFLOAT fAlpha = m_fTimeLeft / m_fDuration;
        TINT iR = uiColour >> 24;
        TINT iG = (uiColour >> 16) & 0xFF;
        TINT iB = (uiColour >> 8) & 0xFF;
        TINT iA = uiColour & 0xFF;
        fAlpha *= iA / 255.0f;
        TFLOAT fR = iR / 255.0f;
        TFLOAT fG = iG / 255.0f;
        TFLOAT fB = iB / 255.0f;
        m_pParticle->m_uiColour = ((TINT)(fR * 255.0f) << 24) | ((TINT)(fG * 255.0f) << 16) |
                                  ((TINT)(fB * 255.0f) << 8) | (TINT)(fAlpha * 255.0f);
    }
    TVector4 vCentre = m_pParticle->m_vPosition;
    TFLOAT fRadius = m_fScale * m_fSize * 0.44f;
    vCentre.w = fRadius;
    TUINT32 uiCount;
    AEntityHashResult *aResults =
        AEntityHash::ms_pSingleton->FindInRadius(&vCentre, fRadius, &uiCount, TNULL, 0, 500, 0);
    for (TUINT32 i = 0; i < uiCount; i++) {
        TFLOAT fHeight = m_fHeight - aResults[i].m_pEntity->m_vTranslation.y;
        if ((fHeight < 0.0f && fHeight > -1.0f) || (fHeight > 0.0f && fHeight < 1.0f)) {
            if (aResults[i].m_pEntity->IsA(&ANTCharEntity::ms_oClass)) {
                ANTCharEntity *pChar = (ANTCharEntity *)aResults[i].m_pEntity;
                if ((TINT)pChar->GetPhasedOut() == m_iPhase) {
                    AMotorComponentView *pMotor = pChar->m_oComponents.m_pMotor;
                    if (pMotor->IsA(&AGndMotorComponent::ms_oClass) && pMotor->IsOnGround())
                        pChar->HandleMessage(static_cast<TObject *>((ANTWorldEntity *)m_pOwner), m_iAttackType,
                                           &m_pParticle->m_vPosition);
                }
            } else if (aResults[i].m_pEntity->IsA(&AShield::ms_oClass)) {
                AShield *pShield = (AShield *)aResults[i].m_pEntity;
                if (pShield->GetPhase() == m_iPhase) {
                    TVector4 vDir = pShield->m_vTranslation;
                    vDir -= m_pParticle->m_vPosition;
                    vDir.w = 0.0f;
                    vDir.Normalise();
                    const TVector4 &rCentre = m_pParticle->m_vPosition;
                    TVector4 vHit = rCentre + vDir * fRadius;
                    pShield->HandleMessage(static_cast<TObject *>((ANTWorldEntity *)m_pOwner), m_iAttackType, &vHit);
                }
            } else if (aResults[i].m_pEntity->IsA(&APropInteractable::ms_oClass)) {
                aResults[i].m_pEntity->HandleMessage(static_cast<TObject *>((ANTWorldEntity *)m_pOwner), m_iAttackType,
                                                   &m_pParticle->m_vPosition);
            } else if (aResults[i].m_pEntity->IsA(&APropBreakable::ms_oClass)) {
                aResults[i].m_pEntity->HandleMessage(static_cast<TObject *>((ANTWorldEntity *)m_pOwner), m_iAttackType,
                                                   &m_pParticle->m_vPosition);
            } else if (aResults[i].m_pEntity->IsA(&AIceCube::ms_oClass)) {
                aResults[i].m_pEntity->HandleMessage(static_cast<TObject *>((ANTWorldEntity *)m_pOwner), m_iAttackType,
                                                   &m_pParticle->m_vPosition);
            }
        }
    }
    return TTRUE;
}

// Stand-in for the constant of a function stripped from the retail build.
static TSTRIPPED TFLOAT Unk7F1DFF10_StrippedMinusOne() { return -1.0f; }
