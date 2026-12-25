// Unit 0x7F0B6614-0x7F0BB024: AGndMotorComponent
// (include/game/AGndMotorComponent.h), the ground motor of the characters.
#include <new>
#include "toshi/TTextureFactory.h"
#include "game/AGndMotorComponent.h"
#include "game/ANTCharEntity.h"
#include "game/AAIBehaviour.h"
#include "game/AAIMoveProbe.h"
#include "game/AAINavigator.h"
#include "game/AEnemy.h"
#include "game/APlayerEntity.h"
#include "game/AActorTokenMiniGame.h"
#include "game/AGiantClam.h"
#include "game/APropSeesaw.h"
#include "game/APropBomb.h"
#include "game/APropAnemone.h"
#include "game/APropBubblePlatform.h"
#include "game/APropTrampPlatform.h"
#include "game/APropTramp.h"
#include "game/ACollisionObject.h"
#include "toshi/TMath.h"
#include "game/AGameplayData.h"
#include "game/ACollisionFunctor.h"
#include "game/ACharCollisionHits.h"
#include "game/ACollisionManager2.h"

// A small float (.sdata2); AAIMoveProbe.cpp names it the same way.
extern const TFLOAT g_fEpsilon __asm__("g_fEpsilon");

// Tuning values in .sdata: how far below the owner slot 14 looks (0.2), and
// the height of its box (0.05).
extern TFLOAT g_fGroundCheckDistance __asm__("g_fGroundCheckDistance");

extern TFLOAT g_fGroundProbeHeight __asm__("g_fGroundProbeHeight");

// The share of the jump's time after which landing ends it (.sdata).
extern TFLOAT g_fJumpLandShare __asm__("g_fJumpLandShare");

// Tuning values of AGndMotorComponent::UpdatePlayerVelocity (.sdata): the speeds below which it stops
// on the ground and on a platform, the time before a player's turn starts
// a skid, and the margin of the slide test.
extern TFLOAT g_fStopSpeedGround __asm__("g_fStopSpeedGround");

extern TFLOAT g_fStopSpeedPlatform __asm__("g_fStopSpeedPlatform");

extern TFLOAT g_fSkidMinMoveTime __asm__("g_fSkidMinMoveTime");

extern TFLOAT g_fSlideTestMargin __asm__("g_fSlideTestMargin");

// The speed below which AGndMotorComponent::UpdateAIVelocity stops on a moving platform (.sdata).
extern TFLOAT g_fAIStopPushSpeed __asm__("g_fAIStopPushSpeed");

// The shortest step the walk tries (.sdata).
extern TFLOAT g_fMinWalkStep __asm__("g_fMinWalkStep");

// The steepest ground the filter below accepts (.sdata, set from
// g_fProbeGroundCos by the static initialiser; defined at the end).
extern TFLOAT g_fMotorGroundCos __asm__("g_fMotorGroundCos");

// AGndMotorComponent::UpdatePlayerVelocity's collision callback (vtable
// _vt.21AGndMotorEntityFilter, a function-local static): slot 7 ignores everything but the entities
// whose slot 54 returns 0.
class AGndMotorEntityFilter : public ACollisionFunctor {
public:
    virtual TBOOL HitIgnorableObject(ANTWorldEntity *a_pEntity);
};

// Slot 14's collision callback (vtable _vt.21AGndMotorGroundFilter): its four polygon
// filters reject the polygons that are too steep to stand on, and it keeps
// the group hit.
class AGndMotorGroundFilter : public ACollisionFunctor {
public:
    AGndMotorGroundFilter(TPString8 *a_pGroup) : m_pGroup(a_pGroup) {}
    virtual TBOOL PreFilterSweptAABBPoly(const TVector4 &a_rcNormal, const TVector4 *a_pTriangle);
    virtual TBOOL PreFilterSweptSpherePoly(const TVector4 &a_rcNormal);
    virtual TBOOL PreFilterSpherePoly(const TVector4 &a_rcNormal);
    virtual TBOOL PreFilterAABBPoly(const TVector4 &a_rcNormal);
    virtual void HitGroup(const TPString8 &a_rName);

    TPString8 *m_pGroup; // 0x4
};

// Whether a character state is one of a set (game/AEntityAnimUnitTest.cpp).
TBOOL IsMoveState(TINT a_iState);

// The largest float (.sdata2).
extern const TFLOAT g_fMaxFloat __asm__("g_fMaxFloat");


TDEFINE_CLASS(AGndMotorComponent, AMotorComponent, 0x10000, 16);

// cos 50 degrees: the steepest ground the probes accept (the collision
// callbacks read this copy).
TFLOAT g_fMotorGroundCos = g_fProbeGroundCos;

AGndMotorComponent::AGndMotorComponent()
    : m_vFacing(TVector4::VEC_POSX), m_vVelocity(TVector4::VEC_POSX), m_vAcceleration(TVector4::VEC_POSX),
      m_vMoveDirection(TVector4::VEC_POSX), m_fMaxSpeed(0.75f), m_fSpeed(0.0f), m_fGravity(20.0f), m_fAirTraction(1.0f),
      m_pMoveProbe(TNULL), m_iGroundState(0), m_fGroundDistance(-1.0f), m_pGroundEntity(TNULL), m_vJumpOverride(TVector4::VEC_ZERO),
      m_fJumpOverrideTime(0.0f), m_iMovementLocked(0), m_fGravityScale(1.0f), m_iPushTries(-1), m_iUnk10C(-1), m_fPushTime(0.0f),
      m_vPush(TVector4::VEC_ZERO), m_bFaceVelocity(TTRUE), m_bSteering(TTRUE), m_bGravity(TTRUE), m_bSliding(TTRUE),
      m_bSkidding(TTRUE), m_iJumpDisabled(0), m_fMovingTime(0.0f), m_vSmoothedFacing(TVector4::VEC_ZERO), m_fLastMoveTime(0.0f),
      m_iLastMoveType(0), m_iIgnoresPlayerSpeed(0), m_iDashing(0)
{
    AGroundTuning *pData = AGameplayData::ms_pSingleton->m_pGround;
    m_fGroundFriction = pData->m_fGroundFriction;
    m_fGroundTraction = pData->m_fGroundTraction;
    m_fAirFriction = pData->m_fAirFriction;
}

AGndMotorComponent::~AGndMotorComponent()
{
}

void AGndMotorComponent::Unk6()
{
}

void AGndMotorComponent::OnVisibilityChanged(TBOOL a_bVisible)
{
    if (a_bVisible)
        m_fTickInterval = 0.0f;
    else
        m_fTickInterval = 1.0f / 30.0f;
}

// The three axes AGndMotorComponent::PushOutOfEntity pushes the owner along (extern: the original
// writes the table here, before the function).
extern const TFLOAT s_aafAGndMotorComponentAxes[3][4];
const TFLOAT s_aafAGndMotorComponentAxes[3][4] = {
    { 1.0f, 0.0f, 0.0f, 1.0f },
    { 0.0f, 1.0f, 0.0f, 1.0f },
    { 0.0f, 0.0f, 1.0f, 1.0f },
};

void AGndMotorComponent::PushOutOfEntity()
{
    TVector4 vCentre = GetOwner()->GetCentre();
    // DEADLOCAL: 16 bytes of the original's frame that no instruction
    // touches; the function matches only with an unused local here. Its type
    // and name are guesses.
    TVector4 vUnused;
    TVector4 vBox = *GetOwner()->GetHalfSize();
    ANTCharEntity *pOwner = GetOwner();
    ACollisionObject *pHit =
        ACollisionManager2::ms_pSingleton->CollideAABB(vCentre, &vBox, pOwner->m_pCollision, TNULL, 2, pOwner->m_iCollisionFlags, 0x27);
    if (pHit != TNULL && pHit->m_pList == TNULL) {
        TObject &rObject = *pHit->m_pOwner;
        ANTWorldEntity *pOther = &static_cast<ANTWorldEntity &>(rObject);
        TVector4 vMine = GetOwner()->GetCentre();
        TVector4 vTheirs = pOther->GetCentre();
        const TVector4 *pTheirBox = pOther->GetHalfSize();
        TINT iAxis = -1;
        TINT iSign = 0;
        TFLOAT fBest = g_fMaxFloat;
        for (TINT i = 0; i < 3; i++) {
            TFLOAT fGap = TMath::Abs(vMine.AsArray()[i] + vBox.AsArray()[i] -
                                     (vTheirs.AsArray()[i] - pTheirBox->AsArray()[i]));
            if (fGap > 0.0f && fGap < fBest) {
                fBest = fGap;
                iAxis = i;
                iSign = -1;
            }
            fGap = TMath::Abs(vMine.AsArray()[i] - vBox.AsArray()[i] -
                              (vTheirs.AsArray()[i] + pTheirBox->AsArray()[i]));
            if (fGap > 0.0f && fGap < fBest) {
                fBest = fGap;
                iAxis = i;
                iSign = 1;
            }
        }
        if (iAxis >= 0) {
            fBest = TMath::Max(fBest, 0.001f);
            TVector4 vPos = GetOwner()->GetCentre() + *(const TVector4 *)s_aafAGndMotorComponentAxes[iAxis] * fBest * 1.1f * (TFLOAT)iSign;
            const TVector4 *pBox = GetOwner()->GetHalfSize();
            TVector4 vAt = vPos;
            vAt.y += pBox->y;
            if (ACollisionManager2::ms_pSingleton->CollideAABB(vPos, (void *)pBox, GetOwner()->m_pCollision, TNULL, 0,
                                                          GetOwner()->m_iCollisionFlags, 0x27) == TNULL) {
                GetOwner()->SetPosition(vAt);
                m_iPushTries = -1;
            } else {
                m_iPushTries++;
            }
            if (m_iPushTries >= 0)
                TrySpotAround(m_iPushTries);
        }
    } else {
        m_iPushTries = -1;
    }
}

// The 16 directions and the 6 distances AGndMotorComponent::TrySpotAround tries, as plain floats
// (the original's tables are initialised data, with no constructor calls).
extern const TFLOAT s_aafAGndMotorComponentTryDirections[16][4];
const TFLOAT s_aafAGndMotorComponentTryDirections[16][4] __attribute__((aligned(16))) = {
    { -1.0f, 0.0f, 0.0f, 1.0f },   { 0.0f, 0.0f, -1.0f, 1.0f },   { 1.0f, 0.0f, 0.0f, 1.0f },
    { 0.0f, 0.0f, 1.0f, 1.0f },    { -1.0f, 0.0f, -1.0f, 1.0f },  { -1.0f, 0.0f, 1.0f, 1.0f },
    { 1.0f, 0.0f, -1.0f, 1.0f },   { 1.0f, 0.0f, 1.0f, 1.0f },    { -1.0f, -1.0f, 0.0f, 1.0f },
    { 0.0f, -1.0f, -1.0f, 1.0f },  { 1.0f, -1.0f, 0.0f, 1.0f },   { 0.0f, -1.0f, 1.0f, 1.0f },
    { -1.0f, -1.0f, -1.0f, 1.0f }, { -1.0f, -1.0f, 1.0f, 1.0f },  { 1.0f, -1.0f, -1.0f, 1.0f },
    { 1.0f, -1.0f, 1.0f, 1.0f },
};

extern const TFLOAT s_afAGndMotorComponentTryDistances[6];
const TFLOAT s_afAGndMotorComponentTryDistances[6] = { 0.1f, 0.2f, 0.5f, 1.0f, 2.0f, 4.0f };

void AGndMotorComponent::TrySpotAround(TINT &a_riTry)
{
    TVector4 vTest;
    TVector4 vPos;
    TINT iTry = a_riTry;
    TINT iDistance = TMath::FloorToInt(iTry * (1.0f / 16.0f));
    TINT iDirection = iTry & 15;
    if (iDistance > 5) {
        a_riTry = 0;
        iDistance = 0;
        iDirection = 0;
    }
    const TVector4 *pBox = GetOwner()->GetHalfSize();
    TVector4 vTry = GetOwner()->GetCentre() + *(const TVector4 *)s_aafAGndMotorComponentTryDirections[iDirection] * s_afAGndMotorComponentTryDistances[iDistance];
    vTest = vTry;
    vPos = vTest;
    vPos.y += pBox->y;
    ANTCharEntity *pOwner = GetOwner();
    if (ACollisionManager2::ms_pSingleton->CollideAABB(vTest, (void *)pBox, pOwner->m_pCollision, TNULL, 0, pOwner->m_iCollisionFlags, 0x27) == TNULL) {
        GetOwner()->SetPosition(vPos);
        a_riTry = -1;
    }
}

void AGndMotorComponent::CheckGround()
{
    if (GetOwner()->GetState() != 20) {
        AGroundHit oHit;
        if (FindGroundContact(g_fGroundCheckDistance, &oHit)) {
            m_fGroundDistance = oHit.m_fDistance;
            if ((TUINT)(oHit.m_pHit->m_iOwnerKind - 1) <= 1) {
                TVector4 vCentre = GetOwner()->GetCentre();
                vCentre.y += GetOwner()->GetHalfSize()->y;
                TObject &rObject = *oHit.m_pHit->m_pOwner;
                ANTWorldEntity *pEntity = &static_cast<ANTWorldEntity &>(rObject);
                pEntity->OnTouched(*(TObject *)GetOwner(), &vCentre, &oHit.m_vNormal, &oHit.m_strGroup);
                m_pGroundEntity = pEntity;
                m_iGroundState = 2;
            } else {
                m_pGroundEntity = TNULL;
                m_iGroundState = 1;
            }
            m_vGroundNormal = oHit.m_vNormal;
            TFLOAT fUp = -oHit.m_vNormal.y;
            if (fUp < 1.0f)
                m_fSlope = (1.0f - fUp) / (1.0f - g_fProbeGroundCos);
            else
                m_fSlope = 0.0f;
        } else {
            m_iGroundState = 0;
            m_pGroundEntity = TNULL;
            m_fGroundDistance = -1.0f;
        }
    } else {
        m_iGroundState = 0;
        m_fGroundDistance = -1.0f;
        m_pGroundEntity = TNULL;
    }
}

void AGndMotorComponent::MoveOwnerTo(const TVector4 &a_rcPosition)
{
    ANTCharEntity *pOwner = GetOwner();
    TVector4 vOld = pOwner->m_vTranslation;
    pOwner->SetPosition(a_rcPosition);
    TVector4 vMove = a_rcPosition - vOld;
    if (vMove.MagnitudeSqXZ() > 0.0f) {
        m_vMoveDirection = vMove;
        m_vMoveDirection.NormaliseXZ();
    }
}

void AGndMotorComponent::UpdatePlayerVelocity(TFLOAT a_fDeltaTime)
{
    TVector4 vDir = m_vAcceleration;
    if (m_bSkidding == TTRUE) {
        if (vDir.NormaliseXZ() > 0.0f) {
            m_vSmoothedFacing *= 5.0f;
            m_vSmoothedFacing.Add(vDir);
            m_vSmoothedFacing /= 6.0f;
        } else {
            m_vSmoothedFacing *= 0.83f;
            vDir.z = 0.0f;
        }
    }
    m_vAcceleration.y = m_fGravity * m_fGravityScale;
    if (m_bGravity)
        m_vVelocity.y += m_vAcceleration.y * a_fDeltaTime;
    TBOOL bStop = TFALSE;
    TFLOAT fPushSq = m_vAcceleration.MagnitudeSqXZ();
    TVector4 vCarry(0.0f, 0.0f, 0.0f, 1.0f);
    if (m_vVelocity.y >= 0.0f && m_fGroundDistance >= 0.0f) {
        if (m_iGroundState == 1) {
            if (m_fGroundDistance <= m_fSlope * g_fProbeGroundCos + g_fGroundSkin)
                m_vVelocity.y = 0.0f;
            AAINavigator *pNavigator = GetOwner()->m_oComponents.GetNavigator();
            if (pNavigator->m_iEnabled) {
                if ((TUINT)(pNavigator->GetStateUnk18() - 1) > 1)
                    bStop = TTRUE;
            } else if (fPushSq <= g_fStopSpeedGround * g_fStopSpeedGround) {
                bStop = TTRUE;
            }
        } else if (m_iGroundState == 2 && m_fGroundDistance <= m_fSlope * g_fProbeGroundCos + g_fGroundSkin) {
            TVector4 vPlatform = m_pGroundEntity->GetReactionForce(TVector4::VEC_POSY, this);
            if (vPlatform.w < -0.95f) {
                m_vVelocity.y += vPlatform.y;
                vPlatform.y = 0.0f;
                if (m_vVelocity.y < 0.001f && m_vVelocity.y > -0.001f)
                    m_vVelocity.y = 0.0f;
            } else {
                m_vVelocity.y = 0.0f;
            }
            vCarry.Add(vPlatform);
            AAINavigator *pNavigator = GetOwner()->m_oComponents.GetNavigator();
            if (pNavigator->m_iEnabled) {
                if ((TUINT)(pNavigator->GetStateUnk18() - 1) > 1)
                    bStop = TTRUE;
            } else if (fPushSq <= g_fStopSpeedPlatform * g_fStopSpeedPlatform) {
                bStop = TTRUE;
            }
            vCarry.w = 1.0f;
        }
    }
    if (m_bSkidding == TTRUE) {
        if (GetOwner()->IsPlayerControlled() && m_fMovingTime > g_fSkidMinMoveTime && IsOnGround() && bStop &&
            GetOwner()->IsA(&APlayerEntity::ms_oClass)) {
            if (IsMoveState(GetOwner()->GetState()) || GetOwner()->GetState() == 2)
                GetOwner()->SetState(15, -1.0f);
            m_fMovingTime = 0.0f;
        }
        TVector4 vFacing = m_vSmoothedFacing;
        if (vFacing.NormaliseXZ() == 0.0f)
            vFacing.z = 0.0f;
        TFLOAT fTurn = vFacing.x * vDir.x + vFacing.z * vDir.z;
        TFLOAT fAlong = GetFacing().x * vFacing.x + GetFacing().z * vFacing.z;
        if ((GetOwner()->GetState() == 1 || GetOwner()->GetState() == 15) && fTurn < -0.8f && IsOnGround() &&
            fAlong > 0.5f && GetOwner()->IsPlayerControlled() && GetOwner()->IsA(&APlayerEntity::ms_oClass)) {
            GetOwner()->SetState(16, -1.0f);
            if (m_vVelocity.MagnitudeSqXZ() == 0.0f)
                m_vVelocity = vFacing * GetMaxSpeed() * 5.0f;
            m_fMovingTime = 0.0f;
        }
    }
    if (m_bSteering && fPushSq > g_fEpsilon) {
        m_vVelocity.x += m_vAcceleration.x * a_fDeltaTime * GetTraction();
        m_vVelocity.z += m_vAcceleration.z * a_fDeltaTime * GetTraction();
        m_vVelocity.ClampLengthXZ(m_fMaxSpeed);
        if (m_bFaceVelocity && m_vVelocity.MagnitudeXZ() > 0.0f) {
            m_vFacing = m_vVelocity;
            m_vFacing.NormaliseXZ();
        }
    }
    if (GetOwner()->GetState() == 15 || GetOwner()->GetState() == 16) {
        TVector4 vFacing = m_vSmoothedFacing;
        if (vFacing.NormaliseXZ() == 0.0f)
            vFacing.z = 0.0f;
        SteerTowards(a_fDeltaTime, vFacing * -1.0f);
    }
    if (!IsOnGround() && fPushSq < g_fEpsilon) {
        TVector4 vBrake = m_vVelocity;
        if (vBrake.NormaliseXZ() == 0.0f)
            vBrake.z = 0.0f;
        vBrake *= -1.0f;
        SteerTowards(a_fDeltaTime, vBrake);
    } else if ((bStop && m_iDashing == 0) || !m_bSliding) {
        m_vVelocity.z = 0.0f;
        m_vVelocity.x = 0.0f;
    }
    m_vAcceleration = TVector4::VEC_ZERO;
    TVector4 vPosition;
    ACharCollisionHits oHits;
    TVector4 vMove = vCarry + m_vPush;
    if (m_iMovementLocked == 0)
        vMove.Add(m_vVelocity);
    else
        vMove.y += m_vVelocity.y;
    if (GetOwner()->GetState() == 0x88)
        vMove.ClampLengthXZ(m_fMaxSpeed);
    TFLOAT fDistance = -1.0f;
    static AGndMotorEntityFilter s_oFilter;
    ACollisionObject *pHit = ACollisionManager2::GetSingleton()->CollideAABB(
        GetOwner()->GetCentre(), (void *)GetOwner()->GetHalfSize(), GetOwner()->m_pCollision, &s_oFilter, 2, -0xB1, 0x27);
    if (pHit == TNULL && vMove.MagnitudeSqXZ() > 0.0f) {
        TVector4 vDirection = vMove;
        TVector4 vNormal;
        fDistance = (vDirection.NormaliseMag() + g_fSlideTestMargin) * a_fDeltaTime;
        TINT iUnk;
        pHit = (ACollisionObject *)ACollisionManager2::GetSingleton()->CollideSweptAABB(
            GetOwner()->GetCentre(), *GetOwner()->GetHalfSize(), vDirection, &fDistance, &vNormal, 0.0f, &iUnk,
            GetOwner()->m_pCollision, pHit, 2, -0xB1, 0x27);
    }
    if (pHit != TNULL && (TUINT)(pHit->m_iOwnerKind - 1) <= 1 && pHit->m_pOwner != (TObject *)m_pGroundEntity) {
        TVector4 vAway = GetOwner()->GetCentre() - pHit->m_vCentre;
        vAway.NormaliseXZ();
        TVector4 vPush = GetHitEntity(pHit)->GetReactionForce(vAway, this);
        if (vPush.MagnitudeSq() > 0.0f &&
            (fDistance < 0.0f || fDistance - vPush.Magnitude() * a_fDeltaTime < vMove.Magnitude() * a_fDeltaTime) &&
            TVector4::DotProduct3(vMove, vPush) <= 0.0f) {
            if (vMove.MagnitudeSq() > 0.0f) {
                TVector4 vOld = vMove;
                TVector4 vSlide = vPush;
                vSlide.Normalise();
                vPush.Add(vSlide + vOld);
                vPush.y += vMove.y;
            }
            ANTCharEntity *pOwner = GetOwner();
            pOwner->MoveAndCollide(vPush * a_fDeltaTime, vPosition, TNULL);
            MoveOwnerTo(vPosition);
            m_vVelocity.z = 0.0f;
            m_vVelocity.x = 0.0f;
            return;
        }
    }
    ANTCharEntity *pOwner = GetOwner();
    TVector4 vDone = pOwner->MoveAndCollide(vMove * a_fDeltaTime, vPosition, &oHits);
    m_iHitWall = 0;
    if (vDone.MagnitudeSq() > 0.0f) {
        // The hits are read through a pointer to the first one: the
        // original adds the index offset to it (offset first), where
        // oHits[i] adds it to a copy of the array's address.
        ACharCollisionHit *pHits = &oHits[0];
        for (TINT i = 0; i < oHits.GetCount(); i++) {
            if ((TUINT)(pHits[i].m_pHit->m_iOwnerKind - 1) <= 1) {
                TObject &rObject = *pHits[i].m_pHit->m_pOwner;
                ANTWorldEntity *pEntity = &static_cast<ANTWorldEntity &>(rObject);
                pEntity->OnTouched(*(TObject *)GetOwner(), &vPosition, &pHits[i].m_vNormal, &pHits[i].m_strGroup);
                TINT iUnk = GetOwner()->GetTouchAttack(GetOwner()->GetState());
                if (iUnk != -1 &&
                    (!pEntity->IsHostile() ||
                     (pEntity->IsHostile() && rObject.IsA(&AEnemy::ms_oClass) &&
                      static_cast<ANTCharEntity *>(pEntity)->GetPhasedOut() == GetOwner()->GetPhasedOut())))
                    pEntity->HandleMessage((TObject *)GetOwner(), iUnk, &vPosition);
            }
            TFLOAT fUp = -pHits[i].m_vNormal.y;
            if (m_vVelocity.y < 0.0f && fUp < 0.0f)
                m_vVelocity.y = 0.0f;
            ACollisionObject *pRecordHit = pHits[i].m_pHit;
            if ((pRecordHit->m_iOwnerKind == 0 ||
                 ((TUINT)(pRecordHit->m_iOwnerKind - 1) <= 1 && pRecordHit->HasCollisionFlags(-1) &&
                  !GetHitEntity(pRecordHit)->IsA(&ANTCharEntity::ms_oClass))) &&
                fUp < g_fProbeGroundCos) {
                m_iHitWall = 1;
                m_vWallNormal = pHits[i].m_vNormal;
            }
        }
        MoveOwnerTo(vPosition);
        m_vVelocity = vDone / a_fDeltaTime - (vCarry + m_vPush);
    } else {
        m_vVelocity = TVector4::VEC_ZERO;
    }
}

void AGndMotorComponent::UpdateAIVelocity(TFLOAT a_fDeltaTime)
{
    TVector4 vDir = m_vAcceleration;
    if (m_bSkidding == TTRUE) {
        if (vDir.NormaliseXZ() > 0.0f) {
            m_vSmoothedFacing *= 5.0f;
            m_vSmoothedFacing.Add(vDir);
            m_vSmoothedFacing /= 6.0f;
        } else {
            m_vSmoothedFacing *= 0.83f;
            vDir.z = 0.0f;
        }
    }
    m_vAcceleration.y = m_fGravity * m_fGravityScale;
    if (m_bGravity)
        m_vVelocity.y += m_vAcceleration.y * a_fDeltaTime;
    TBOOL bStop = TFALSE;
    TFLOAT fPushSq = m_vAcceleration.MagnitudeSqXZ();
    TVector4 vCarry(0.0f, 0.0f, 0.0f, 1.0f);
    if (m_vVelocity.y >= 0.0f && m_fGroundDistance >= 0.0f) {
        if (m_iGroundState == 1) {
            if (m_fGroundDistance <= m_fSlope * g_fProbeGroundCos + g_fGroundSkin)
                m_vVelocity.y = 0.0f;
            AAINavigator *pNavigator = GetOwner()->m_oComponents.GetNavigator();
            if (pNavigator->m_iEnabled && (TUINT)(pNavigator->GetStateUnk18() - 1) > 1)
                bStop = TTRUE;
        } else if (m_iGroundState == 2 && m_fGroundDistance <= m_fSlope * g_fProbeGroundCos + g_fGroundSkin) {
            {
                TVector4 vPlatform = m_pGroundEntity->GetReactionForce(m_vVelocity, this);
                vCarry = vPlatform;
            }
            if (vCarry.w < -0.95f) {
                m_vVelocity.y += vCarry.y;
                vCarry.y = 0.0f;
                vCarry.w = 1.0f;
            } else {
                m_vVelocity.y = 0.0f;
            }
            AAINavigator *pNavigator = GetOwner()->m_oComponents.GetNavigator();
            if (pNavigator->m_iEnabled) {
                if ((TUINT)(pNavigator->GetStateUnk18() - 1) > 1)
                    bStop = TTRUE;
            } else if (fPushSq <= g_fAIStopPushSpeed * g_fAIStopPushSpeed) {
                bStop = TTRUE;
            }
            vCarry.w = 1.0f;
        }
    }
    if (m_bSteering && fPushSq > g_fEpsilon) {
        m_vVelocity.x += m_vAcceleration.x * a_fDeltaTime * GetTraction();
        m_vVelocity.z += m_vAcceleration.z * a_fDeltaTime * GetTraction();
        m_vVelocity.ClampLengthXZ(m_fMaxSpeed);
        if (m_bFaceVelocity && m_vVelocity.MagnitudeXZ() > 0.0f) {
            m_vFacing = m_vVelocity;
            m_vFacing.NormaliseXZ();
        }
    }
    if (bStop) {
        m_vVelocity.z = 0.0f;
        m_vVelocity.x = 0.0f;
    }
    m_vAcceleration = TVector4::VEC_ZERO;
    TVector4 vPosition;
    ACharCollisionHits oHits;
    TVector4 vMove = vCarry + m_vPush;
    if (m_iMovementLocked == 0)
        vMove.Add(m_vVelocity);
    else
        vMove.y += m_vVelocity.y;
    ANTCharEntity *pOwner = GetOwner();
    TVector4 vDone = pOwner->MoveAndCollide(vMove * a_fDeltaTime, vPosition, &oHits);
    if (vDone.MagnitudeSq() > 0.0f) {
        MoveOwnerTo(vPosition);
        m_vVelocity = vDone / a_fDeltaTime - (vCarry + m_vPush);
    } else {
        m_vVelocity = TVector4::VEC_ZERO;
    }
}

void AGndMotorComponent::MoveOwner(TFLOAT a_fDeltaTime)
{
    ACharCollisionHits oHits;
    TVector4 vPosition;
    ANTCharEntity *pOwner = GetOwner();
    TVector4 vMove = pOwner->MoveAndCollide(m_vVelocity * a_fDeltaTime, vPosition, &oHits);
    if (vMove.MagnitudeSq() > 0.0f) {
        for (TINT i = 0; i < oHits.GetCount(); i++) {
            if ((TUINT)(oHits[i].m_pHit->m_iOwnerKind - 1) <= 1) {
                TObject &rObject = *oHits[i].m_pHit->m_pOwner;
                ANTWorldEntity *pEntity = &static_cast<ANTWorldEntity &>(rObject);
                pEntity->OnTouched(*(TObject *)GetOwner(), &vPosition, &oHits[i].m_vNormal, &oHits[i].m_strGroup);
                TINT iUnk = GetOwner()->GetTouchAttack(GetOwner()->GetState());
                if (iUnk != -1)
                    pEntity->HandleMessage((TObject *)GetOwner(), iUnk, &vPosition);
            }
            TFLOAT fUp = -oHits[i].m_vNormal.y;
            if (m_vVelocity.y < 0.0f && fUp < 0.0f)
                m_vVelocity.y = 0.0f;
        }
        if (m_iMovementLocked == 0) {
            MoveOwnerTo(vPosition);
            m_vVelocity = vMove / a_fDeltaTime;
        } else {
            m_vVelocity = TVector4::VEC_ZERO;
        }
    } else {
        m_vVelocity = TVector4::VEC_ZERO;
    }
}

void AGndMotorComponent::UpdateWalk(TFLOAT a_fDeltaTime)
{
    if (GetOwner()->m_oComponents.GetUnk14()->m_iEnabled)
        UpdateAIVelocity(a_fDeltaTime);
    else
        UpdatePlayerVelocity(a_fDeltaTime);
}

void AGndMotorComponent::UpdateJumpCurve(TFLOAT a_fDeltaTime)
{
    AAIJumpTrajectory *pJump = &m_oJump;
    if (pJump->m_iActive != 0 && pJump->Update(a_fDeltaTime)) {
        TVector4 vPos;
        pJump->GetPosition(vPos, 0.0f);
        m_vVelocity = vPos - GetOwner()->m_vTranslation;
        m_vVelocity /= a_fDeltaTime;
        GetOwner()->SetPosition(vPos);
    }
}

void AGndMotorComponent::UpdateMovement(TFLOAT a_fDeltaTime)
{
    if (!GetOwner()->IsPlayerControlled() || m_iIgnoresPlayerSpeed != 0) {
        switch (m_iLastMoveType) {
        case 0:
            UpdateWalk(a_fDeltaTime);
            break;
        case 1:
            UpdateJumpCurve(a_fDeltaTime);
            break;
        case 2:
            MoveOwner(a_fDeltaTime);
            break;
        }
        m_fLastMoveTime = 0.0f;
    } else {
        AAIBehaviour *pBehaviour = GetOwner()->m_oComponents.GetUnk14();
        if (pBehaviour != TNULL && pBehaviour->m_iEnabled)
            UpdateAIVelocity(a_fDeltaTime);
        else
            UpdatePlayerVelocity(a_fDeltaTime);
    }
}

void AGndMotorComponent::SteerTowards(TFLOAT a_fDeltaTime, const TVector4 &a_rcDirection)
{
    if (m_vVelocity.MagnitudeSqXZ() >= g_fEpsilon) {
        TFLOAT fUnk = GetFriction();
        m_vVelocity.Add(a_rcDirection * (fUnk * a_fDeltaTime / (m_vVelocity.MagnitudeXZ() / m_fMaxSpeed)));
        if (m_vVelocity.x * a_rcDirection.x > 0.0f)
            m_vVelocity.x = 0.0f;
        if (m_vVelocity.z * a_rcDirection.z > 0.0f)
            m_vVelocity.z = 0.0f;
    }
}

void AGndMotorComponent::Tick(TFLOAT a_fDeltaTime)
{
    m_fSpeed = TMath::Min(m_fSpeed, m_fMaxSpeed);
    if (GetOwner()->m_pCollision->m_pList == TNULL)
        PushOutOfEntity();
    Unk7F0BAA7C();
    CheckGround();
    UpdateMovement(a_fDeltaTime);
    m_fSpeed = TMath::Min(m_fSpeed, m_fMaxSpeed);

    if (m_fJumpOverrideTime >= 0.0f) {
        m_fJumpOverrideTime -= a_fDeltaTime;
        if (m_fJumpOverrideTime < 0.0f) {
            m_fJumpOverrideTime = 0.0f;
            m_vJumpOverride = TVector4::VEC_ZERO;
        }
    }

    ANTCharEntity *pOwner = GetOwner();
    if (pOwner->m_vTranslation.y > 200.0f && !pOwner->OnFellOutOfWorld()) {
        TVector4 vPos = GetOwner()->m_vTranslation;
        vPos.y = -25.0f;
        m_vVelocity.y = 0.0f;
        GetOwner()->SetPosition(vPos);
    }

    if (m_fPushTime > 0.0f) {
        m_fPushTime -= a_fDeltaTime;
        if (m_fPushTime <= 0.0f)
            m_vPush = TVector4::VEC_ZERO;
    }

    if (m_vVelocity.MagnitudeSqXZ() > 0.0f && IsOnGround())
        m_fMovingTime += a_fDeltaTime;
    else
        m_fMovingTime = 0.0f;

    m_fSpeed = TMath::Min(m_fSpeed, m_fMaxSpeed);
}

void AGndMotorComponent::SetStick(const TVector2 &a_rVec, TFLOAT a_fDeltaTime)
{
    m_vAcceleration.x = a_rVec.x;
    m_vAcceleration.z = a_rVec.y;
}

void AGndMotorComponent::StopImmediate()
{
    if (GetOwner()->IsPlayerControlled() || m_iLastMoveType == 0 || (m_iLastMoveType == 1 && (m_iLastMoveType = 0, TTRUE))) {
        m_vVelocity.x = 0.0f;
        m_vVelocity.z = 0.0f;
        m_fSpeed = 0.0f;
    } else {
        m_vVelocity = TVector4::VEC_ZERO;
        m_fSpeed = 0.0f;
    }
}

TINT AGndMotorComponent::WalkToGoal(const AIMoveGoal_t &a_rcGoal, TFLOAT a_fDeltaTime)
{
    TVector4 vToGoal = a_rcGoal.GetGoal() - GetOwner()->m_vTranslation;
    vToGoal.w = 1.0f;
    TFLOAT fDistance = vToGoal.MagnitudeXZ();
    if (fDistance <= g_fEpsilon)
        return 3;

    m_vVelocity.x = vToGoal.x / fDistance;
    m_vVelocity.z = vToGoal.z / fDistance;
    vToGoal.Normalise();
    if (a_rcGoal.m_vFacing.MagnitudeSqXZ() > g_fEpsilon) {
        m_vFacing = a_rcGoal.m_vFacing;
    } else {
        m_vFacing = m_vVelocity;
        m_vFacing.NormaliseXZ();
    }
    TBOOL bSpeedUp = TTRUE;
    if (GetOwner()->IsNearPathEnd() && GetOwner()->GetDeceleration() > 0.0f && m_fSpeed > 0.0f) {
        if (m_fSpeed / GetOwner()->GetDeceleration() >= fDistance / m_fSpeed) {
            m_fSpeed -= GetOwner()->GetDeceleration() * a_fDeltaTime;
            m_fSpeed = TMath::Max(m_fSpeed, 0.25f);
            bSpeedUp = TFALSE;
        }
    }
    if (bSpeedUp && m_fSpeed < m_fMaxSpeed) {
        TFLOAT fStep = GetOwner()->GetAcceleration() * a_fDeltaTime;
        TFLOAT fRoom = m_fMaxSpeed - m_fSpeed;
        m_fSpeed += TMath::Min(fStep, fRoom);
    }
    m_vMoveDirection.x = m_vVelocity.x;
    m_vMoveDirection.z = m_vVelocity.z;
    m_vMoveDirection.y = 0.0f;
    m_vVelocity.x *= m_fSpeed;
    m_vVelocity.z *= m_fSpeed;
    if (m_fSpeed * a_fDeltaTime > fDistance) {
        TFLOAT fScale = fDistance / (m_fSpeed * a_fDeltaTime);
        m_vVelocity.x *= fScale;
        m_vVelocity.z *= fScale;
    }
    TFLOAT fStep = m_fSpeed * a_fDeltaTime;
    vToGoal *= TMath::Max(fStep, g_fMinWalkStep);
    vToGoal.ClampLength(fDistance);
    TVector4 vStart;
    TVector4 vGoal = TVector4::VEC_ZERO;
    GetOwner()->GetPosition(vStart);
    vGoal = vStart + vToGoal;
    // The goal before the probe moves it. Never read, but the original still
    // makes the copy.
    TVector4 vWanted = vGoal;
    TINT iResult;
    switch (m_pMoveProbe->CheckGroundMove(vStart, vGoal, GetOwner()->GetMoveProbeFlags())) {
    case 1:
    case 2:
        if (m_pMoveProbe->m_oObstruction.m_pObject != TNULL) {
            TObject &rObject = *m_pMoveProbe->m_oObstruction.m_pObject->m_pOwner;
            if (!static_cast<ANTWorldEntity &>(rObject).IsCollidable()) {
                iResult = 3;
                break;
            }
            if (rObject.IsA(&ANTCharEntity::ms_oClass)) {
                ANTCharEntity *pOwner = GetOwner();
                TObject &rOther = *m_pMoveProbe->m_oObstruction.m_pObject->m_pOwner;
                ANTCharEntity &rChar = static_cast<ANTCharEntity &>(rOther);
                if (rChar.GetPhasedOut() != pOwner->GetPhasedOut()) {
                    iResult = 3;
                    break;
                }
            }
        }
        iResult = 2;
        break;
    case 0:
        iResult = 1;
        break;
    case 3:
        iResult = 0;
        break;
    case 4:
        iResult = 0;
        break;
    case 5:
        iResult = 3;
        break;
    default:
        iResult = 0;
        break;
    }
    return iResult;
}

TINT AGndMotorComponent::JumpToGoal(const AIMoveGoal_t &a_rcGoal, TFLOAT a_fDeltaTime)
{
    if (!m_oJump.IsActive()) {
        TVector4 vUnk(0.0f, m_fGravity * m_fGravityScale, 0.0f, 1.0f);
        const TVector4 &rcPos = GetOwner()->m_vTranslation;
        TVector4 vGoal = a_rcGoal.GetGoal();
        TFLOAT fMinY = TMath::Min(rcPos.y, vGoal.y) - 1.6f;
        m_oJump.Create(vUnk, rcPos, vGoal, fMinY);
        m_oJump.SetTimeScale(0.8f);
        m_vFacing = vGoal - GetOwner()->m_vTranslation;
        m_vFacing.NormaliseXZ();
        return 3;
    }
    if (m_oJump.IsFinished()) {
        m_oJump.Cancel();
        m_iGroundState = 0;
        return 3;
    }

    TVector4 vPos;
    m_oJump.GetPosition(vPos, a_fDeltaTime);
    m_iGroundState = 0;
    vPos.y -= GetOwner()->GetHalfSize()->y;
    if (ACollisionManager2::ms_pSingleton->CollideAABB(vPos, (void *)GetOwner()->GetHalfSize(), GetOwner()->m_pCollision,
                                                  TNULL, 2, GetOwner()->m_iCollisionFlags, 0x27) != TNULL) {
        m_oJump.Cancel();
        if (m_oJump.GetTime() <= m_oJump.GetTotalTime() * g_fJumpLandShare)
            return 2;
    }
    return 3;
}

TINT AGndMotorComponent::MoveToGoal(const AIMoveGoal_t &a_rcGoal, TFLOAT a_fDeltaTime, TINT a_eMoveType)
{
    m_iLastMoveType = a_eMoveType;
    m_fLastMoveTime = a_fDeltaTime;
    switch (a_eMoveType) {
    case 0:
        m_oJump.Stop();
        return WalkToGoal(a_rcGoal, a_fDeltaTime);
    case 1:
        return JumpToGoal(a_rcGoal, a_fDeltaTime);
    case 2:
        return FlyToGoal(a_rcGoal, a_fDeltaTime);
    }
    return 0;
}

void AGndMotorComponent::ResetComponent()
{
    m_bSteering = TTRUE;
    m_pMoveProbe = GetOwner()->FindComponent<AAIMoveProbe>();
    m_oJump.m_iActive = 0;
    m_vVelocity = TVector4::VEC_ZERO;
    m_vAcceleration = TVector4::VEC_ZERO;
    m_fJumpOverrideTime = 0.0f;
    m_fPushTime = 0.0f;
    m_vPush = TVector4::VEC_ZERO;
    m_bGravity = TTRUE;
    m_bSliding = TTRUE;
    m_fMovingTime = 0.0f;
    m_iPushTries = 0;
    m_iUnk10C = 0;
    m_fSpeed = 0.0f;
    m_bFaceVelocity = TTRUE;
    m_iMovementLocked = 0;
    m_iLastMoveType = 0;
    m_iDashing = 0;
    m_fGravityScale = 1.0f;
    CheckGround();
}

void AGndMotorComponent::Jump(TINT a_iUnk)
{
    if (!a_iUnk && !CanJump())
        return;
    if (m_iJumpDisabled != 0 || IsMovementLocked())
        return;
    if (m_iGroundState > 0)
        m_iGroundState = 0;
    m_vVelocity.y = TMath::Min(m_vVelocity.y, 0.0f);
    SetMaxSpeed(GetOwner()->m_fMoveSpeed + GetOwner()->m_fMoveSpeed * GetOwner()->m_fSpeedBoost);
    if (GetOwner()->GetState() == 2)
        StopImmediate();
    TVector4 vJump(0.0f, -8.0f, 0.0f, 1.0f);
    if (GetJumpOverride().MagnitudeSq() > 0.0f)
        vJump = GetJumpOverride();
    Push(vJump, 0.0f, -15.0f);
    GetOwner()->SetState(0x14, -1.0f);
}

TBOOL AGndMotorComponent::IsTrampoline(ANTWorldEntity *a_pEntity)
{
    if (a_pEntity->IsA(&APropTramp::ms_oClass) || a_pEntity->IsA(&APropTrampPlatform::ms_oClass) ||
        a_pEntity->IsA(&APropBubblePlatform::ms_oClass)) {
        if (a_pEntity->IsA(&APropAnemone::ms_oClass))
            return ((APropAnemone *)a_pEntity)->IsAlive();
        return TTRUE;
    }
    return TFALSE;
}

TINT AGndMotorComponent::CanJump()
{
    if (!IsOnGround() && m_fJumpOverrideTime <= 0.0f)
        return 0;
    if (m_iGroundState == 2) {
        if ((m_pGroundEntity->IsA(&ANTCharEntity::ms_oClass) && !m_pGroundEntity->IsA(&AGiantClam::ms_oClass)) ||
            m_pGroundEntity->IsA(&AActorTokenMiniGame::ms_oClass) || IsTrampoline(m_pGroundEntity) ||
            m_pGroundEntity->IsA(&APropBomb::ms_oClass))
            return 0;
        if (m_pGroundEntity->IsA(&APropSeesaw::ms_oClass))
            return m_vVelocity.y >= 0.0f;
    }
        switch (GetOwner()->GetState()) {
        case 0:
        case 1:
        case 2:
        case 15:
        case 16:
        case 20:
        case 22:
        case 23:
            return 1;
        }
    return 0;
}

void AGndMotorComponent::Push(const TVector4 &a_rVec, TFLOAT a_fUnk1, TFLOAT a_fUnk2)
{
    if (a_fUnk1 > 0.0f) {
        m_vPush = a_rVec;
        if (m_vVelocity.y + m_vPush.y < a_fUnk2)
            m_vPush.y = a_fUnk2 - m_vVelocity.y;
        m_fPushTime = a_fUnk1;
    } else {
        m_vVelocity.Add(a_rVec);
        if (m_vVelocity.y < a_fUnk2)
            m_vVelocity.y = a_fUnk2;
    }
}

void AGndMotorComponent::SetPushForce(const TVector4 &a_rVec, TFLOAT a_fUnk)
{
    m_vJumpOverride = a_rVec;
    m_fJumpOverrideTime = a_fUnk;
}

TINT AGndMotorComponent::FindGroundContact(TFLOAT a_fDistance, void *a_pResult)
{
    AGroundHit *pResult = (AGroundHit *)a_pResult;
    TFLOAT fDistance = a_fDistance;
    TVector4 vNormal;
    AGndMotorGroundFilter oFilter(pResult != TNULL ? &pResult->m_strGroup : TNULL);
    TVector4 vBox = *GetOwner()->GetHalfSize();
    TVector4 vStart = GetOwner()->GetCentre();
    vStart.y = vStart.y + vBox.y - g_fGroundProbeHeight;
    vBox.y = g_fGroundProbeHeight;
    fDistance = a_fDistance;
    TINT iUnk;
    ANTCharEntity *pOwner = GetOwner();
    ACollisionObject *pUnk20 = pOwner->m_pCollision;
    ACollisionObject *pHit = (ACollisionObject *)ACollisionManager2::ms_pSingleton->CollideSweptAABB(
        vStart, vBox, TVector4::VEC_POSY, &fDistance, &vNormal, 0.0f, &iUnk, pUnk20, &oFilter, 0,
        pOwner->GetCollisionFlags(), 0x27);
    if (pHit != TNULL) {
        if (pResult != TNULL) {
            pResult->m_pHit = pHit;
            pResult->m_vNormal = vNormal;
            pResult->m_fDistance = TMath::Max(fDistance, 0.0f);
        }
        return vNormal.y <= -g_fProbeGroundCos;
    }
    return 0;
}

TINT AGndMotorComponent::FlyToGoal(const AIMoveGoal_t &a_rcGoal, TFLOAT a_fDeltaTime)
{
    TVector4 vToGoal = a_rcGoal.GetGoal() - GetOwner()->m_vTranslation;
    vToGoal.w = 1.0f;
    TFLOAT fDistance = vToGoal.Magnitude();
    if (fDistance <= g_fEpsilon)
        return 3;
    TVector4 *pDir = &vToGoal;
    pDir->Divide(fDistance);
    m_vVelocity = *pDir;
    const TVector4 &rcFacing = a_rcGoal.m_vFacing;
    if (rcFacing.MagnitudeSqXZ() > g_fEpsilon) {
        m_vFacing = rcFacing;
        m_vFacing.NormaliseXZ();
    } else {
        m_vFacing = m_vVelocity;
        m_vFacing.NormaliseXZ();
    }
    TBOOL bSpeedUp = TTRUE;
    if (GetOwner()->IsNearPathEnd() && GetOwner()->GetDeceleration() > 0.0f && m_fSpeed > 0.0f) {
        if (m_fSpeed / GetOwner()->GetDeceleration() >= fDistance / m_fSpeed) {
            bSpeedUp = TFALSE;
            m_fSpeed -= GetOwner()->GetDeceleration() * a_fDeltaTime;
        }
    }
    if (bSpeedUp && m_fSpeed < m_fMaxSpeed) {
        TFLOAT fStep = GetOwner()->GetAcceleration() * a_fDeltaTime;
        TFLOAT fRoom = m_fMaxSpeed - m_fSpeed;
        m_fSpeed += TMath::Min(fStep, fRoom);
    }
    m_vMoveDirection = m_vVelocity;
    m_vVelocity *= m_fSpeed;
    if (m_fSpeed * a_fDeltaTime > fDistance)
        m_vVelocity.Multiply(fDistance / (m_fSpeed * a_fDeltaTime));
    return 3;
}

void AGndMotorComponent::Unk7F0BAA7C()
{
}

inline TBOOL AGndMotorEntityFilter::HitIgnorableObject(ANTWorldEntity *a_pEntity)
{
    ACollisionObject *pHit = (ACollisionObject *)a_pEntity;
    TBOOL bIgnore = TFALSE;
    if ((TUINT)(pHit->m_iOwnerKind - 1) > 1 || !GetHitEntity(pHit)->PushesCharacters())
        bIgnore = TTRUE;
    return bIgnore;
}

inline ACharCollisionHits::~ACharCollisionHits() {}

inline TBOOL AGndMotorGroundFilter::PreFilterSweptAABBPoly(const TVector4 &a_rcNormal, const TVector4 *a_pTriangle)
{
    return -a_rcNormal.y < g_fMotorGroundCos;
}

inline TBOOL AGndMotorGroundFilter::PreFilterSweptSpherePoly(const TVector4 &a_rcNormal)
{
    return -a_rcNormal.y < g_fMotorGroundCos;
}

inline TBOOL AGndMotorGroundFilter::PreFilterSpherePoly(const TVector4 &a_rcNormal)
{
    return -a_rcNormal.y < g_fMotorGroundCos;
}

inline TBOOL AGndMotorGroundFilter::PreFilterAABBPoly(const TVector4 &a_rcNormal)
{
    return -a_rcNormal.y < g_fMotorGroundCos;
}

inline void AGndMotorGroundFilter::HitGroup(const TPString8 &a_rName)
{
    if (m_pGroup != TNULL)
        *m_pGroup = a_rName;
}

// The original's last function constant, -1.0f, belongs to no function left
// in the file (a stripped one).
static TSTRIPPED TFLOAT AGndMotorComponent_StrippedMinusOne() { return -1.0f; }
