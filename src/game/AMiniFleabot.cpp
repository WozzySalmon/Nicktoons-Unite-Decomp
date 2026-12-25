// Unit 0x7F0FAB60-0x7F0FDE58: AMiniFleabot, the small flying fleabot that
// fires a homing missile and then dashes at its target. The code is in
// include/game/AMiniFleabot.h.

#include <new>
// The original's .rodata has these headers' strings after "bad_alloc".
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "toshi/TPString8.h"
#include "toshi/TPString8Static.h"
#include "toshi/TString8.h"
#include "toshi/TMath.h"
#include "toshi/TRef.h"
#include "toshi/TVector2.h"
#include "game/AMiniFleabot.h"
#include "game/AMiniFleabotBehaviour.h"
#include "game/APlayerBehaviour.h"
#include "game/AMiniFleabotSchedule.h"
#include "game/AAIPathFinder.h"
#include "game/AMotorComponent.h"
#include "game/AGndMotorComponent.h"
#include "game/AAnimatableObject.h"
#include "game/AAnimationBreakpointFrame.h"
#include "game/AModelInstance.h"
#include "game/AMotorComponentView.h"
#include "game/AModelManager.h"
#include "game/AAIJumpTrajectory.h"
#include "game/AParticleBurst.h"
#include "game/ALinearPair.h"
#include "game/AMiniFleabotData.h"
#include "game/AProjectileManager.h"
#include "game/AAINetwork.h"
#include "game/AShadowManagerView.h"
#include "game/AExplosionManager.h"
#include "game/ACollisionManager2.h"
#include "game/AGameplayData.h"
#include "game/AProjectileFleabotBomb.h"
#include "game/AProjectile.h"
#include "game/AEntityHash.h"
#include "game/ARandom.h"
#include "game/AEnemyBehaviour.h"
#include "game/AAIWaypoint.h"
#include "game/AShield.h"
#include "game/APropInteractable.h"
#include "game/AIceCube.h"
#include "game/ACollisionObject.h"
#include "game/AAINode.h"
#include "game/AAnimationBreakpointParticles.h"

extern TPString8 g_strMinifleabot;
extern TPString8 g_strJumpDown __asm__("g_strJumpDown");
extern TPString8 g_strJumpEnd __asm__("g_strJumpEnd");
extern TPString8 g_strJumpUp __asm__("g_strJumpUp");
extern TPString8 g_strDustPuff __asm__("g_strDustPuff");
extern TPString8 g_strIdle1 __asm__("g_strIdle1");
extern TPString8 g_strIdleLp __asm__("g_strIdleLp");
extern TPString8 g_strFleabotMissile __asm__("g_strFleabotMissile");
extern TPString8 g_strDustRing;
extern TPString8 g_strDdtrooperExplodeDark __asm__("g_strDdtrooperExplodeDark");
extern TPString8 g_strDdtrooperExplodeLight __asm__("g_strDdtrooperExplodeLight");
extern AModelManager *g_pModelManager __asm__("g_pModelManager");
extern TPooledString8 *g_strShoot __asm__("g_strShoot");
extern TPooledString8 *g_strSpawn __asm__("g_strSpawn");
extern const TFLOAT g_fPi;
extern TINT g_iFleabotJumpMaxNodes __asm__("g_iFleabotJumpMaxNodes");

TDEFINE_CLASS(AMiniFleabot, AEnemy, 0x10000, 16);

AMiniFleabot::AMiniFleabot()
    : AEnemy(g_strMinifleabot), m_iJumping(0), m_iJumpsToLure(0), m_iJumpsBack(0),
      m_iLineOfSight(1), m_iFootBone(-1), m_iGunBone(-1), m_pBomb(TNULL),
      m_fAttackTime(0.0f), m_fAttackRunning(0.0f), m_fPulseTime(0.0f), m_fPulseGrowth(0.0f),
      m_fPulseScale(0.0f),
      // The effect's second argument is loaded as an integer, as in
      // AProjectileAirBlastGrenade and AProjectileFreezeRayCharged.
      m_oPulse(0.5f, 0.0f), m_oShockwave(g_strDustRing, AGameplayData::ms_pSingleton->m_pEffects->m_iDustRingCount, 0.25f)
{
    m_oModelRefs[0] = TNULL;
    m_oModelRefs[1] = TNULL;

    ANTWorldEntityAnimated::SetVisible(1);
    CreateBaseComponents();
    CreateAIComponents();
    ResetComponents();
    SetPlayerControlled(0);
    ANTCharEntity::SetHalfSize(TVector4(0.4f, 0.3f, 0.4f, 1.0f));
    FindComponent<AAIPathFinder>()->m_iMoveMask = 4;
    ANTCharEntity *pChar = this;
    pChar->m_fSpeed = 6.0f;
    pChar->m_fMoveSpeed = 6.0f;
    pChar->m_iMaxHealth = g_pMiniFleabotData->m_pTuning->m_iUnk0;
    m_iHealth = pChar->m_iMaxHealth;
    FindComponent<AMotorComponent>()->SetMaxSpeed(6.0f);
    m_oEntityFlags.Set(2, TFALSE);
    {
        TRef<AModelInstance> oModel(pChar->m_pAnimatable->GetModelRef());
        m_iGunBone = oModel->GetBone(TString8("ch_locator_gun"));
    }
    {
        TRef<AModelInstance> oModel(pChar->m_pAnimatable->GetModelRef());
        m_iFootBone = oModel->GetBone(TString8("c_r_foot"));
    }
    m_oEnemyFlags.Set(1, TFALSE);
    m_oEnemyFlags.Set(2, TFALSE);
    AShadowManagerView::ms_pSingleton->AddShadow(pChar, 0.85f);
}

AMiniFleabot::~AMiniFleabot()
{
    StopShockwave();
}

// The entity's model, through its animated object (an inline the original
// expands with its own copy of the base pointer).
static inline TRef<AModelInstance> GetModelRef(ANTWorldEntityAnimated *a_pEntity)
{
    return a_pEntity->m_pAnimatable->GetModelRef();
}

// Makes the bomb follow one of its owner's bones. Not an inline member of
// AProjectileFleabotBomb: that unit would then emit a copy of it.
static inline void FollowBone(AProjectileFleabotBomb *a_pBomb, TINT a_iBone)
{
    a_pBomb->m_iHeld = 1;
    a_pBomb->m_iBone = a_iBone;
}

void AMiniFleabot::Tick(TFLOAT a_fDeltaTime)
{
    if (m_iJumping != 0 && m_oJump.m_iActive != 0)
        UpdateJump(a_fDeltaTime);

    if (m_oEnemyFlags2.IsSet(3) && m_iJumping != 0) {
        SetState(0x63, -1.0f);
        m_oJump.Cancel();
    }

    TVector4 vTarget;
    if (m_pBomb != TNULL && m_oComponents.GetBehaviour()->GetSelectedEnemy() != TNULL) {
        m_oComponents.GetBehaviour()->GetEnemyPosition(&vTarget);
        vTarget.Substract(GetTranslation());
        vTarget.NormaliseXZ();
        TVector4 vForward;
        vForward = GetFacing();
        vForward.NormaliseXZ();
        if (vForward.GetAngleBetweenVector(vTarget) > g_fPi * 0.2f) {
            StopJumpEffect();
            ((ANTWorldEntity *)this)->FindComponent<AMiniFleabotSchedule>()->StartSchedule(0x64);
        }
    }

    if (GetState() == 0x60) {
        m_oComponents.m_pMotor->GetVelocity(vTarget);
        if (vTarget.y > 0.0f)
            SetState(0x62, -1.0f);
    } else if (GetState() == 0x62) {
        TurnTowardsSelectedEnemy();
    } else if (GetState() == 0x63) {
        m_oComponents.m_pMotor->SetVelocity(TVector4::VEC_ZERO);
    }

    vTarget.Set(0.0f, a_fDeltaTime * 10.0f, 0.0f, 1.0f);
    if (m_pBomb != TNULL) {
        m_fAttackTime += a_fDeltaTime;
        if (m_fAttackTime > 5.0f)
            StopJumpEffect();
    }
    UpdateShockwave(a_fDeltaTime);
    AEnemy::Tick(a_fDeltaTime);
}

void AMiniFleabot::UpdateJump(TFLOAT a_fDeltaTime)
{
    TFLOAT fLookAhead = 0.0f;
    TVector4 vTarget;
    AAIJumpTrajectory *pPlanner = &m_oJump;
    pPlanner->Update(a_fDeltaTime);
    pPlanner->GetPosition(vTarget, fLookAhead);
    if (pPlanner->m_fTime > pPlanner->m_fDuration) {
        SetState(0x63, -1.0f);
        pPlanner->m_iActive = 0;
        return;
    }

    TVector4 vDirection = vTarget - GetTranslation();
    vDirection.Normalise();
    TFLOAT fDistance = TVector4::Distance(GetTranslation(), vTarget) + GetEntityRadius();
    TVector4 vStart = GetCentre() - GetFacing() * 0.3f;

    ACollisionHitList oHits;

    ACollisionObject *pHit1 = ACollisionManager2::GetSingleton()->CollideRay(GetCentre(), vDirection, fDistance, &oHits,
                                                                   GetCollision(), TNULL, TNULL, -0x93, 4);
    fDistance = TVector4::Distance(GetTranslation(), vTarget) + GetEntityRadius();
    ACollisionObject *pHit2 = ACollisionManager2::GetSingleton()->CollideRay(vStart, vDirection, fDistance, &oHits,
                                                                   GetCollision(), TNULL, TNULL, -0x93, 4);
    if (pHit1 != TNULL || pHit2 != TNULL || !CanBeSeenFrom(&vTarget)) {
        SetState(0x63, -1.0f);
        m_oJump.m_iActive = 0;
    } else {
        SetPosition(vTarget);
    }
}

void AMiniFleabot::StopJumpEffect()
{
    if (m_pBomb != TNULL) {
        m_fAttackTime = 0.0f;
        m_pBomb->Finish();
        m_pBomb = TNULL;
    }
}

AMiniFleabotBehaviour *AMiniFleabot::CreateBehaviour()
{
    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(static_cast<AEnemy *>(this));
    AMiniFleabotBehaviour *pBehaviour =
        static_cast<AMiniFleabotBehaviour *>(AMiniFleabotBehaviour::ms_oClass.CreateObject());

    pBehaviour->SetOwner(pChar);
    pBehaviour->m_pOwner = pChar;
    pBehaviour->InsertAfter(&m_oComponentList.m_oRoot);
    pChar->m_oComponents.AddComponent(pBehaviour);
    return pBehaviour;
}

void AMiniFleabot::CreateSchedule()
{
    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(static_cast<AEnemy *>(this));
    AMiniFleabotSchedule *pSchedule =
        static_cast<AMiniFleabotSchedule *>(AMiniFleabotSchedule::ms_oClass.CreateObject());

    pSchedule->SetOwner(pChar);
    pSchedule->m_pOwner = pChar;
    pSchedule->InsertAfter(&m_oComponentList.m_oRoot);
    pChar->m_oComponents.AddComponent(pSchedule);
}

void AMiniFleabot::HandleMessage(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    if ((TUINT32)(a_iUnk - 6) > 1 && (m_iJumping == 0 || a_iUnk == 0x11))
        AEnemy::HandleMessage(a_pUnk, a_iUnk, a_pOut);
}

void AMiniFleabot::GetTurnSettings(TINT a_iUnk, TVector4 &a_rOut)
{
    // A plain four-float aggregate: its brace initialiser has a non-constant
    // member, so the guarded initialiser clears it with memset first.
    struct Values {
        TFLOAT x, y, z, w;
    };
    static Values s_oValues = { g_fPi, 0.5f, 3.5f, 9.0f };
    a_rOut = reinterpret_cast<TVector4 &>(s_oValues);
}

void AMiniFleabot::OnAnimationBreakpoint(AAnimationBreakpoint *a_pBreakpoint, void *a_pEntry)
{
    AAnimationBreakpointFrame *pFrame = static_cast<AAnimationBreakpointFrame *>(a_pEntry);
    TClass *pClass = &AAnimationBreakpointFrame::ms_oClass;
    if (pFrame->GetClass() == pClass && pFrame->m_strName.GetPtr() == g_strShoot && m_pBomb != TNULL) {
        TVector4 vVelocity;
        ANTCharEntity &rChar = GetChar();
        ANTWorldEntity *pTarget = (ANTWorldEntity *)m_oComponents.GetBehaviour()->GetSelectedEnemy();
        if (pTarget != TNULL) {
            TMatrix44 oMatrix;
            // DEADLOCAL: 16 bytes of the original's frame (0x58) that no
            // instruction touches; the function matches only with an unused
            // local here. Its type and name are guesses.
            TVector4 vUnused;
            TVector4 vGun;
            rChar.GetAnimatable()->GetModelRef()->GetBoneMatrix(m_iGunBone, oMatrix);
            oMatrix.GetTranslation(vGun);
            vVelocity = (pTarget->GetTranslation() + pTarget->GetEyePosition()) / 2.0f - vGun;
            TFLOAT fMagnitude = vVelocity.Magnitude();
            vVelocity.Normalise();
            vVelocity.Multiply(fMagnitude * 1.2f);
            vVelocity.y = -5.0f;
        } else {
            TVector4 vDirection = rChar.GetFacing() * 6.0f;
            vVelocity = vDirection;
            vVelocity.y = -5.0f;
        }
        m_fAttackTime = 0.0f;
        m_pBomb->Launch(vVelocity);
        m_pBomb = TNULL;
    }
}

void AMiniFleabot::OnAnimationEnd(AAnimationBreakpoint *a_pBreakpoint, void *a_pEntry)
{
    AAnimationBreakpointFrame *pFrame = static_cast<AAnimationBreakpointFrame *>(a_pEntry);
    if (pFrame->m_strName.GetPtr() == g_strSpawn)
        static_cast<ANTCharEntity *>(static_cast<AEnemy *>(this))->SetState(2, -1.0f);
    AEnemy::OnAnimationEnd(a_pBreakpoint, a_pEntry);
}

void AMiniFleabot::PlayStateAnimation(TINT a_iUnk)
{
    if (m_pBomb != TNULL)
        StopJumpEffect();

    switch (a_iUnk) {
    case 0x65: {
        if (m_pAnimatable->IsPlayingAnimation(g_strFleabotMissile) == 0)
            m_pAnimatable->PlayAnimation(g_strFleabotMissile);
        TVector4 vGun;
        TVector4 vDirection;
        TMatrix44 oMatrix;
        {
            TRef<AModelInstance> oModel(GetModelRef(this));
            oModel->GetBoneMatrix(m_iGunBone, oMatrix);
        }
        ANTCharEntity *pChar = this;
        oMatrix.GetTranslation(vGun);
        vDirection = pChar->GetFacing();
        m_pBomb = (AProjectileFleabotBomb *)AProjectileManager::ms_pSingleton->Fire(0x18, vGun, vDirection);
        if (m_pBomb != TNULL) {
            m_fAttackTime = 0.0f;
            m_pBomb->m_pShooter = pChar;
            FollowBone(m_pBomb, m_iGunBone);
        }
        return;
    }
    case 0x60:
        if (m_pAnimatable->IsPlayingAnimation(g_strJumpUp) == 0)
            m_pAnimatable->PlayAnimation(g_strJumpUp);
        AParticleManager::ms_pSingleton->StartEffect(g_strDustPuff, m_vTranslation, TVector4::VEC_NEGY, TTRUE);
        m_vJumpStart = m_vTranslation;
        m_iJumpsBack = 0;
        PlanJump();
        m_iJumping = 1;
        return;
    case 0x62:
        if (m_pAnimatable->IsPlayingAnimation(g_strJumpDown) == 0)
            m_pAnimatable->PlayAnimation(g_strJumpDown);
        return;
    case 0x63: {
        if (m_pAnimatable->IsPlayingAnimation(g_strJumpEnd) == 0)
            m_pAnimatable->PlayAnimation(g_strJumpEnd);
        m_iJumping = 0;
        TVector4 vFoot;
        TMatrix44 oMatrix;
        {
            TRef<AModelInstance> oModel(GetModelRef(this));
            oModel->GetBoneMatrix(m_iFootBone, oMatrix);
        }
        oMatrix.GetTranslation(vFoot);
        StartShockwave();
        m_oComponents.m_pMotor->SetVelocity(TVector4::VEC_ZERO);
        AParticleManager::ms_pSingleton->StartEffect(g_strDustPuff, m_vTranslation, TVector4::VEC_NEGY, TTRUE);
        return;
    }
    case 0x61:
        break;
    }
    AEnemy::PlayStateAnimation(a_iUnk);
}

void AMiniFleabot::UpdateStateAnimation(TFLOAT a_fDeltaTime)
{
    switch (GetState()) {
    case 2:
        m_fAttackRunning -= a_fDeltaTime;
        if (m_fAttackRunning <= 0.0f) {
            if (m_pAnimatable->IsPlayingAnimation(g_strIdle1) == 0) {
                m_pAnimatable->PlayAnimation(g_strIdle1);
                TFLOAT fMin = 2.0f;
                TFLOAT fMax = 6.0f;
                m_fAttackRunning = ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(fMin, fMax);
            }
        } else if (m_pAnimatable->IsPlayingAnimation(g_strIdleLp) == 0) {
            m_pAnimatable->PlayAnimation(g_strIdleLp);
        }
        return;
    case 0x65:
        if (m_pAnimatable->IsPlayingAnimation(g_strFleabotMissile) == 1) {
            AAnimatableObject *pAnim = m_pAnimatable;
            pAnim->SetAnimationSpeed(g_strFleabotMissile, pAnim->GetAnimationDuration(g_strFleabotMissile) / g_pMiniFleabotData->m_pTuning->m_fMissileTime);
        }
        break;
    }
    AEnemy::UpdateStateAnimation(a_fDeltaTime);
}

// A search result that is a character. The name is a guess: the loop below
// has the original's shape only when its test is a small inline function.
static inline TBOOL IsCharacter(ANTWorldEntity *a_pEntity) { return a_pEntity->IsA(&ANTCharEntity::ms_oClass); }

// Picks where to jump next: a free path node around the target (nearer or
// further, on one side or the other) that the bot can reach without hitting
// anything, then plans the jump there.
void AMiniFleabot::PlanJump()
{
    TVector4 vTarget;
    TVector4 vDirection;
    TVector4 vSearch;
    if (m_iJumpsToLure == 1) {
        GetLurePosition(&vTarget);
        m_iJumpsToLure = 0;
    } else {
        TFLOAT fDistance = 1.0f;
        vDirection = GetFacing();
        AEntityComponentList &rComponents = m_oComponents;
        AAINode *pBest = TNULL;
        if (rComponents.GetBehaviour()->GetSelectedEnemy() != TNULL) {
            rComponents.GetBehaviour()->GetEnemyPosition(&vDirection);
            vDirection.Substract(m_vTranslation);
            fDistance = vDirection.MagnitudeXZ();
            vDirection.NormaliseXZ();
        }

        TFLOAT fSide;
        if (m_iJumpsBack != 0)
            fSide = -1.0f;
        else
            fSide = 1.0f;

        if (fDistance < g_pMiniFleabotData->m_pRanges->m_fUnk4) {
            vSearch = m_vTranslation -
                      vDirection * (g_pMiniFleabotData->m_pRanges->m_fUnk8 * 0.5f - fDistance) * fSide;
        } else if (fDistance < g_pMiniFleabotData->m_pTuning->m_fUnk4) {
            vSearch = m_vTranslation + vDirection * fDistance * fSide;
        } else {
            vSearch = m_vTranslation + vDirection * g_pMiniFleabotData->m_pTuning->m_fUnk4 * fSide;
        }

        AAINetwork::ClosestNodes::Iterator it;
        AAINetwork::ClosestNodes::Iterator itEnd;
        AAINetwork::ClosestNodes &rNodes = AAINetwork::GetSingleton()->GetClosestNodes2(
            vSearch, g_iFleabotJumpMaxNodes, g_pMiniFleabotData->m_pTuning->m_fUnk4, 0xFF);
        itEnd = rNodes.End();
        it = rNodes.Begin();
        for (; it != itEnd; ++it) {
            // DEADLOCAL: nothing touches the 32 bytes at 0x50 of the original's
            // frame during this loop; the types and names are guesses.
            TVector4 vUnused1;
            TVector4 vUnused2;
            AAINode *pNode = it.Value().pNode;
            TUINT32 uiCount;
            AEntityHashResult *apFound = AEntityHash::ms_pSingleton->FindInRadius(&pNode->m_vPosition, 0.5f, &uiCount,
                                                                                 TNULL, 0, 500, 0);
            TBOOL bOccupied = TFALSE;
            TBOOL bGround = TFALSE;
            for (TUINT32 i = 0; i < uiCount; i++) {
                if (::IsCharacter(apFound[i].m_pEntity)) {
                    bOccupied = TTRUE;
                    break;
                }
            }

            TFLOAT fLength = 0.1f;
            ACollisionHitList oHits;
            if (ACollisionManager2::GetSingleton()->CollideRay(pNode->m_vPosition + TVector4::VEC_NEGY * 0.05f,
                                                          TVector4::VEC_POSY, fLength, &oHits, TNULL, TNULL, 1, 0x40,
                                                          0x27) != TNULL)
                bGround = TTRUE;

            if (bOccupied || !bGround)
                continue;
            if (TVector4::DistanceXZ(pNode->m_vPosition, m_vTranslation) >=
                g_pMiniFleabotData->m_pTuning->m_fUnk4 * 1.5f)
                continue;

            TVector4 vStart;
            TVector4 vNext;
            TVector4 vNode;
            vNode = pNode->m_vPosition;
            m_iLineOfSight = 1;
            TVector4 vGravity(0.0f, g_pMiniFleabotData->m_pTuning->m_fUnk8, 0.0f, 1.0f);
            TFLOAT fHeight =
                TVector4::DistanceXZ(vNode, m_vTranslation) / g_pMiniFleabotData->m_pTuning->m_fUnk4 + 2.0f;
            m_oJump.SetTimeScale(0.7f);
            m_oJump.Create(vGravity, m_vTranslation, vNode,
                                  TMath::Min(m_vTranslation.y, vNode.y) - fHeight);
            m_oJump.GetPosition(vStart, 0.0f);
            for (TFLOAT fTime = 0.1f; fTime <= m_oJump.GetTotalTime() - 0.1f; fTime += 0.1f) {
                m_oJump.GetPosition(vNext, fTime);
                fLength = TVector4::Distance(vStart, vNext);
                fLength += GetEntityRadius();
                ACollisionHitList oPathHits;
                ACollisionObject *pHit = ACollisionManager2::GetSingleton()->CollideRay(
                    vStart, vNext - vStart, fLength, &oPathHits, TNULL, TNULL, 0x28, -0x93, 0x27);
                if (pHit != TNULL) {
                    TObject *pObject = pHit->m_pOwner;
                    if (pObject != static_cast<TObject *>(this)) {
                        m_iLineOfSight = 0;
                        break;
                    }
                }
                vStart = vNext;
            }
            if (m_iLineOfSight != 0)
                pBest = pNode;
        }

        if (rNodes.Size() <= 0 || pBest == TNULL) {
            vTarget = m_vTranslation;
            if (m_iJumpsBack == 0)
                m_iJumpsBack = 1;
            else
                m_iJumpsBack = 0;
        } else {
            vTarget = pBest->m_vPosition;
            m_iJumpsBack = 0;
        }
    }

    TVector4 vGravity(0.0f, g_pMiniFleabotData->m_pTuning->m_fUnk8, 0.0f, 1.0f);
    TFLOAT fHeight = TVector4::DistanceXZ(vTarget, m_vTranslation) / g_pMiniFleabotData->m_pTuning->m_fUnk4 + 2.0f;
    m_oJump.SetTimeScale(0.7f);
    TFLOAT fApex = (GetTranslation().y + vTarget.y) * 0.5f - fHeight;
    const TFLOAT &rLowest = TMath::Min(m_vTranslation.y, vTarget.y);
    if (fApex >= rLowest)
        fApex = rLowest - 0.1f;
    m_oJump.Create(vGravity, m_vTranslation, vTarget, fApex);
    if (m_iJumpsBack == 1)
        PlanJump();
}

void AMiniFleabot::OnDeath()
{
    AExplosionManager::GetSingleton()->StartExplosion(GetCentre(), g_strDdtrooperExplodeLight, g_strDdtrooperExplodeDark,
                                               TString8("fx_ddaytrooperexplosion"),
                                               TString8("fx_ddaytrooperexplosionadd"), 0,
                                               TVector4(0.99215698f, 0.55686003f, 0.29803899f, 1.0f), 1, 0.75f);
    StopJumpEffect();
    SetVisible(0);
    AEnemy::OnDeath();
}

void AMiniFleabot::Reset(TINT a_iUnk)
{
    AEnemy::Reset(a_iUnk);
    ((ANTWorldEntity *)this)->FindComponent<AMiniFleabotSchedule>()->StartSchedule(0x13);
}

void AMiniFleabot::StartShockwave()
{
    if (m_oModelRefs[0].Get() == TNULL)
        m_oModelRefs[0] = g_pModelManager->CreateInstance(TString8("fx_flearobotshockwave"));
    if (m_oModelRefs[1].Get() == TNULL)
        m_oModelRefs[1] = g_pModelManager->CreateInstance(TString8("fx_flearobotvolumelight"));

    if (m_oModelRefs[0].Get() != TNULL && m_oModelRefs[1].Get() != TNULL) {
        m_oModelRefs[0]->SetVisible(1);
        m_oModelRefs[0]->SetBlendModeByClass();
        m_oModelRefs[0]->SetOpacity(0.0f);
        m_oModelRefs[1]->SetVisible(1);
        m_oModelRefs[1]->SetBlendModeAlpha();
        m_oModelRefs[1]->SetOpacity(0.0f);
        m_oModelRefs[1]->SetFXMaterialFlag(0);
        m_oModelRefs[1]->SetUVWrap(0, 0);

        TVector4 vHit;
        TVector4 vNormal;
        TFLOAT fDistance = 5.0f;
        void *pFilter = m_pCollision;
        ACollisionManager2 *pCollision = ACollisionManager2::ms_pSingleton;
        TVector4 vStart = GetTranslation() + TVector4::VEC_NEGY;
        if (pCollision->CollideRayUp(fDistance, pFilter, &vStart, &vHit, &vNormal) == TTRUE) {
            if (TMath::Abs(vNormal.DotProduct3(TVector4::VEC_POSZ)) < 0.9f) {
                TMatrix44 oMatrix = TMatrix44::IDENTITY;
                oMatrix.LookAtDirection(vNormal, TVector4::VEC_POSZ);

                TVector4 vPosition = vHit;
                vPosition.y += AGameplayData::ms_pSingleton->m_pEffects->m_fShockwaveHeight;
                oMatrix.SetTranslation(vPosition);
                m_oShockwave.StartDelayed(oMatrix);

                vHit.y += -0.02f;
                oMatrix.SetTranslation(vHit);
                m_oModelRefs[1]->SetMatrix(oMatrix);

                TVector4 vUp;
                TVector4 vForward;
                oMatrix.GetBasisVector4(BASISVECTOR_FORWARD, vForward);
                vForward.Negate3(vForward);
                oMatrix.GetBasisVector4(BASISVECTOR_UP, vUp);
                oMatrix.SetBasisVector4(BASISVECTOR_UP, vForward);
                oMatrix.SetBasisVector4(BASISVECTOR_FORWARD, vUp);
                m_oModelRefs[0]->SetMatrix(oMatrix);
            } else {
                m_oModelRefs[0]->SetVisible(0);
                m_oModelRefs[1]->SetVisible(0);
            }
        } else {
            m_oModelRefs[0]->SetVisible(0);
            m_oModelRefs[1]->SetVisible(0);
        }
    }

    m_fPulseTime = 0.0f;
    m_fPulseGrowth = 2.5f;
    m_fPulseScale = 0.1f;
}

void AMiniFleabot::UpdateShockwave(TFLOAT a_fDeltaTime)
{
    if (m_oModelRefs[0].Get() == TNULL || m_oModelRefs[1].Get() == TNULL)
        return;

    m_oShockwave.Update(a_fDeltaTime);
    m_fPulseGrowth += a_fDeltaTime * -2.5f;
    m_fPulseTime += a_fDeltaTime;
    m_oPulse.Update(a_fDeltaTime);
    m_oModelRefs[1]->SetFXMeshValues(m_oPulse.m_fValue1, 0, m_oPulse.GetValue2(), 0);
    if (m_fPulseTime > 0.6f) {
        StopShockwave();
        return;
    }

    TFLOAT fAlpha = 0.0f;
    if (m_fPulseTime < 0.05f)
        fAlpha = m_fPulseTime * 20.0f;
    else
        fAlpha = 1.0f - (m_fPulseTime - 0.05f) * 1.8181818f;
    m_oModelRefs[0]->SetOpacity(fAlpha);
    m_oModelRefs[1]->SetOpacity(fAlpha);

    m_fPulseScale += m_fPulseGrowth * a_fDeltaTime;
    TVector4 vScale = TVector4::VEC_ZERO;
    vScale.x = m_fPulseScale;
    vScale.z = m_fPulseScale;
    vScale.y = 0.8f;
    m_oModelRefs[0]->m_vScale.Set(m_fPulseScale, m_fPulseScale, m_fPulseScale, 1.0f);
    m_oModelRefs[1]->m_vScale = vScale;

    TVector4 vSphere = m_vTranslation;
    TFLOAT fRadius = m_fPulseScale * 0.44f;
    vSphere.w = fRadius;
    TUINT32 uiCount;
    AEntityHashResult *apFound =
        AEntityHash::ms_pSingleton->FindInRadius(&vSphere, fRadius, &uiCount, TNULL, 0, 500, 0);
    for (TUINT32 i = 0; i < uiCount; i++) {
        if (apFound[i].m_pEntity->IsA(&ANTCharEntity::ms_oClass)) {
            ANTCharEntity *pChar = static_cast<ANTCharEntity *>(apFound[i].m_pEntity);
            if (pChar->GetPhasedOut() == m_pPhasedOut) {
                AMotorComponent *pMotor = (AMotorComponent *)pChar->m_oComponents.m_pMotor;
                if (pMotor->IsA(&AGndMotorComponent::ms_oClass) && pMotor->IsOnGround())
                    pChar->HandleMessage(static_cast<TObject *>(this), 0x55, &m_vTranslation);
            }
        } else if (apFound[i].m_pEntity->IsA(&AShield::ms_oClass)) {
            AShield *pShield = static_cast<AShield *>(apFound[i].m_pEntity);
            if ((void *)pShield->GetPhase() == m_pPhasedOut) {
                TVector4 vDirection = pShield->m_vTranslation;
                vDirection -= GetTranslation();
                vDirection.w = 0.0f;
                vDirection.Normalise();
                TVector4 vHit = m_vTranslation + vDirection * fRadius;
                pShield->HandleMessage(static_cast<TObject *>(this), 0x55, &vHit);
            }
        } else if (apFound[i].m_pEntity->IsA(&APropInteractable::ms_oClass)) {
            apFound[i].m_pEntity->HandleMessage(static_cast<TObject *>(this), 0x55, &m_vTranslation);
        } else if (apFound[i].m_pEntity->IsA(&AIceCube::ms_oClass)) {
            apFound[i].m_pEntity->HandleMessage(static_cast<TObject *>(this), 0x55, &m_vTranslation);
        }
    }
}

void AMiniFleabot::StopShockwave()
{
    AModelInstance *pShock = m_oModelRefs[0].Get();
    if (pShock) {
        m_oModelRefs[0] = TNULL;
        g_pModelManager->DestroyInstance(pShock);
    }
    AModelInstance *pLight = m_oModelRefs[1].Get();
    if (pLight) {
        m_oModelRefs[1] = TNULL;
        g_pModelManager->DestroyInstance(pLight);
    }
}

// Stripped from the original; its constant follows UpdateShockwave's.
TFLOAT AMiniFleabot::UnkStrippedMinusOne() { return -1.0f; }

// The original's remaining inline virtuals follow the static initialiser.
inline TINT AMiniFleabot::CanBeFrozen()
{
    TINT iResult = 0;
    if (m_iJumping == 0 && AEnemy::CanBeFrozen() != 0)
        iResult = 1;
    return iResult;
}
inline TINT AMiniFleabot::GetEnemyType() { return 0x15; }
inline TBOOL AMiniFleabot::CanBeKnockedDown() { return ((AEnemy *)this)->IsKnockedDown() ^ 1; }
inline TBOOL AMiniFleabot::CanBeLaunched() { return ((AEnemy *)this)->IsKnockedDown() ^ 1; }

