// Unit 0x7F1684F4-0x7F16A238 (was game/APropPickupable.cpp): APropPickupable.
// The original's .rodata has second copies of these three headers' vtables
// (game/APropInteractable.cpp has the first) but not of their destructors, which
// the linker left out: compile those TSTRIPPED here.
#pragma implementation "ACarryableProp.h"
#pragma implementation "AThrownPropFunctor.h"
#pragma implementation "ASnapToCallback.h"
#define ACARRYABLEPROP_SECOND_COPY
#define ATHROWNPROPFUNCTOR_SECOND_COPY
#include <new>
// Nothing here calls them, but the original's .rodata has TRenderName.h's
// "[ERROR] %s is to long..." and TTextureFactory.h's two HAL names after
// "bad_alloc", so the file includes them or a header that does.
#include "toshi/TTextureFactory.h"
#include "game/APropPickupable.h"
#include "game/AModelInstance.h"
#include "game/AAnimatableObject.h"
#include "game/ANTWorldEntity.h"
#include "game/AEntityParams.h"
#include "game/ADefaultCollisionFlags.h"
#include "game/AWeaponShrinkGunTargets.h"
#include "game/AThrownPropFunctor.h"
#include "game/APropSnapTo.h"
#include "game/ACollisionObject.h"
#include "game/ASnapToCallback.h"
#include "game/ANTEntityManager.h"
#include "game/ACameraCollisionEdge.h"
#include "game/ACollisionManager2.h"
#include "game/AEntityHash.h"
#include "toshi/TMath.h"
#include "toshi/TQuaternion.h"
#include "toshi/TPString8.h"
#include "toshi/TMathFunctions.h"

TDEFINE_CLASS(APropPickupable, AWorldPropAnimated, 0x10000, 16);

extern TQuaternion g_oIdentityQuat;

extern const TFLOAT g_fEpsilon;

// The static initialiser builds this search volume from (4, -8, 4, 1).
static TVector4 s_vAPropPickupable(4.0f, -8.0f, 4.0f, 1.0f);

APropPickupable::APropPickupable(TINT a_i188, TINT a_i18C)
    : ACarryableProp()
{
    m_vPropVelocity = TVector4::VEC_ZERO;
    m_fObjectWeight = 18.0f;
    m_iDamageEnemies = a_i188;
    m_iBreakOnThrow = a_i18C;
    m_fWeight = 1.0f;
    m_iThrown = 0;
    m_pThrower = TNULL;
    m_iPickupState = 0;
    m_iIgnoresThrower = 0;
    m_iHeldLook = 0;
    m_iRespawns = 0;
    m_iRespawnOnBreak = 0;
    m_oMat1B0 = TMatrix44::IDENTITY;
    m_fRespawnTime = 5.0f;
    m_fDamping = 0.4f;
    m_iRespawnState = 0;
    m_iCanBeThrown = 1;
    m_iOnGround = 1;
    m_fGroundFriction = 0.1f;
    m_pHitEntity = TNULL;
    m_iPullingTarget = 0;
    m_qTargetRotation = g_oIdentityQuat;
    m_qStartRotation = g_oIdentityQuat;
    m_fPullRate = 1.0f;
    m_fPullTime = 0.0f;
    m_iBroken = 0;
}

APropPickupable::APropPickupable(TFLOAT a_f190, TINT a_i188, TINT a_i18C, TFLOAT a_f1F8, TFLOAT a_f200)
    : ACarryableProp()
{
    m_vPropVelocity = TVector4::VEC_ZERO;
    m_fObjectWeight = 18.0f;
    m_iDamageEnemies = a_i188;
    m_iBreakOnThrow = a_i18C;
    m_fWeight = a_f190;
    m_iThrown = 0;
    m_pThrower = TNULL;
    m_iPickupState = 0;
    m_iIgnoresThrower = 0;
    m_iHeldLook = 0;
    m_iRespawns = 0;
    m_iRespawnOnBreak = 0;
    m_oMat1B0 = TMatrix44::IDENTITY;
    m_iRespawnState = 0;
    m_iCanBeThrown = 1;
    m_fRespawnTime = 5.0f;
    m_fDamping = a_f1F8;
    m_fGroundFriction = a_f200;
    m_iOnGround = 1;
    m_pHitEntity = TNULL;
    m_iPullingTarget = 0;
    m_qTargetRotation = g_oIdentityQuat;
    m_qStartRotation = g_oIdentityQuat;
    m_fPullRate = 1.0f;
    m_fPullTime = 0.0f;
    m_iBroken = 0;
}

APropPickupable::~APropPickupable()
{
}

void APropPickupable::ProcessParams(AEntityParams *a_pProperties)
{
    AWorldPropAnimated::ProcessParams(a_pProperties);

    TFLOAT fWeight;
    if (a_pProperties->GetFloat(fWeight, "ObjectWeight"))
        m_fWeight = fWeight;
    TINT iBreakOnThrow;
    if (a_pProperties->GetIntAsBool(iBreakOnThrow, "BreakOnThrow"))
        m_iBreakOnThrow = iBreakOnThrow;
    TINT iDamageEnemies;
    if (a_pProperties->GetIntAsBool(iDamageEnemies, "DamageEnemies"))
        m_iDamageEnemies = iDamageEnemies;
    TINT iRespawn;
    if (a_pProperties->GetIntAsBool(iRespawn, "Respawn"))
        m_iRespawns = iRespawn;
    TINT iRespawnOnBreak;
    if (a_pProperties->GetIntAsBool(iRespawnOnBreak, "RespawnOnBreak"))
        m_iRespawnOnBreak = iRespawnOnBreak;
    TINT iCanBeThrown;
    if (a_pProperties->GetIntAsBool(iCanBeThrown, "CanBeThrown"))
        m_iCanBeThrown = iCanBeThrown;
}

void APropPickupable::CreateAt(TVector4 *a_pVectors, TVector4 *a_pVector,
                            const TCHAR *a_szName, TINT a_iBreakOnThrow, TINT a_iCanBeThrown)
{
    TMatrix44 oMatrix = *reinterpret_cast<const TMatrix44 *>(a_pVectors);
    TVector4 oVec = *a_pVector;
    AWorldPropAnimated::Create(&oMatrix, &oVec, a_szName);
    m_iBreakOnThrow = a_iBreakOnThrow;
    m_iCanBeThrown = a_iCanBeThrown;
    PostCreate();
}

// The holder passed as a TObject. Casting a reference parameter leaves out
// the pointer cast's null test.
static inline ANTWorldEntity &AsWorldEntity(TObject &a_rObject)
{
    return static_cast<ANTWorldEntity &>(a_rObject);
}

void APropPickupable::Tick(TFLOAT a_fDeltaTime)
{
    AWorldPropAnimated::Tick(a_fDeltaTime);

    if (m_iRespawns == 1 || (m_iBroken == 1 && m_iRespawnOnBreak == 1)) {
        switch (m_iRespawnState) {
        case 1:
            m_fRespawnTime -= a_fDeltaTime;
            if (m_fRespawnTime < 0.0f) {
                SetVisible(0);
                m_iRespawnState = 2;
                m_fRespawnTime = 3.0f;
            }
            break;
        case 2:
            m_fRespawnTime -= a_fDeltaTime;
            if (m_fRespawnTime < 0.0f) {
                SetVisible(1);
                m_iRespawnState = 0;
                SetMatrix(m_oMat1B0);
                m_iBroken = 0;
                ClearEntityBit6();
            }
            break;
        }
    }

    if (m_iPickupState == 1)
        return;
    if ((m_ucEntityBits & 0x10) == 0 && m_iOnGround == 1)
        return;
    if (GetTranslation().y > 200.0f)
        return;

    // Turning towards the target while it is pulled in.
    if (m_iPullingTarget == 1 && m_fPullTime * m_fPullRate <= 1.0f) {
        m_fPullTime += a_fDeltaTime;
        TFLOAT fProgress = TMath::Min(1.0f, m_fPullTime * m_fPullRate);
        TQuaternion oQuat;
        TQuaternion::Slerp(oQuat, m_qStartRotation, m_qTargetRotation, fProgress);
        TMatrix44 oMatrix;
        oMatrix.SetFromQuaternion(oQuat);
        oMatrix.SetTranslation(GetTranslation());
        SetMatrix(oMatrix);
    }

    // y grows by the weight each second, up to 18.
    m_vPropVelocity.y += m_fObjectWeight * a_fDeltaTime;
    if (m_vPropVelocity.y > 18.0f)
        m_vPropVelocity.y = 18.0f;

    if (m_vPropVelocity.MagnitudeSq() <= 0.0f)
        return;

    TVector4 oHitNormal;
    TVector4 oDir = m_vPropVelocity * a_fDeltaTime;
    TFLOAT fDistance = oDir.Magnitude();
    oDir.Divide(fDistance);

    AThrownPropFunctor oCallback(this);
    if (m_iIgnoresThrower)
        oCallback.m_pThrower = m_pThrower;

    TINT iOut;
    ACollisionObject *pHit = static_cast<ACollisionObject *>(ACollisionManager2::GetSingleton()->CollideSweptAABB(
        GetCentre(), *GetHalfSize(), oDir, &fDistance, &oHitNormal, 0.0f, &iOut, GetCollision(), &oCallback, 0,
        GetCollisionFlags(), 0x27));
    if (m_iIgnoresThrower == 1 && oCallback.m_iHitThrower == 0)
        m_iIgnoresThrower = 0;

    if (pHit == TNULL) {
        // Nothing in the way: move the whole step (less a little).
        SetPosition(GetTranslation() + oDir * (fDistance * 0.95f));

        if (m_iPullingTarget == 1) {
            ANTWorldEntity *pTarget = m_pPulledTarget;
            if (TVector4::DistanceSqXZ(GetTranslation(), pTarget->GetTranslation()) < 0.01f) {
                m_vPropVelocity.x = m_vPropVelocity.z = 0.0f;
                pTarget->OnTriggered(this, 0);
                m_pPulledTarget = TNULL;
                m_iPullingTarget = 0;
            }
        }
    } else {
        // PickUpBy takes the collision object as a TObject.
        if (m_iThrown == 1) {
            if (m_iBreakOnThrow == 1) {
                PickUpBy(*reinterpret_cast<TObject *>(pHit));
                m_iBroken = 1;
            }
            if (m_iDamageEnemies == 1)
                NotifyNearby();
        } else if (IsBomb() == 1) {
            PickUpBy(*reinterpret_cast<TObject *>(pHit));
            m_iBroken = 1;
            if (m_iDamageEnemies == 1)
                NotifyNearby();
        }

        if (pHit->m_pOwner->IsA(&ANTWorldEntity::ms_oClass)) {
            ANTWorldEntity &rEntity = AsWorldEntity(*pHit->m_pOwner);
            TPString8 oName;
            rEntity.OnTouched(*this, &pHit->m_vCentre, &oHitNormal, &oName);
        }

        if (m_vPropVelocity.Magnitude() <= m_fObjectWeight * a_fDeltaTime) {
            m_vPropVelocity = TVector4::VEC_ZERO;
            m_iOnGround = 1;
        } else {
            // Bounce off the surface and lose some speed.
            TFLOAT fDot = 2.0f * TVector4::DotProduct3(m_vPropVelocity, oHitNormal);
            TVector4 oReflect = oHitNormal;
            oReflect *= fDot;
            m_vPropVelocity -= oReflect;
            m_vPropVelocity.Multiply(m_fDamping);
            TFLOAT fUp = TMath::Abs(oHitNormal.DotProduct3(TVector4(TVector4::VEC_NEGY)));
            if (fUp > g_fEpsilon) {
                m_vPropVelocity.x -= m_vPropVelocity.x * m_fGroundFriction * fUp;
                m_vPropVelocity.z -= m_vPropVelocity.z * m_fGroundFriction * fUp;
            }
        }
    }
}

// The dot product on the XZ plane. Through the references, the throw's
// direction keeps its address in a register across the two calls before it.
static inline TFLOAT DotProductXZ(const TVector4 &a_rcVec1, const TVector4 &a_rcVec2)
{
    return a_rcVec1.x * a_rcVec2.x + a_rcVec1.z * a_rcVec2.z;
}

void APropPickupable::HandleMessage(void *a_pSender, TINT a_iMessage, TVector4 *a_pPosition)
{
    switch (a_iMessage) {
    case 0x88:
        // Picked up: remember the holder.
        m_iPickupState = 1;
        m_pThrower = &AsWorldEntity(*static_cast<TObject *>(a_pSender));
        return;
    case 0x89:
    case 0x8A: {
        // Thrown: at the target in front of the holder if there is one,
        // otherwise forwards.
        TVector4 oDir;
        ANTWorldEntity *pEntity = FindSnapTo();
        if (pEntity != TNULL) {
            TBOOL bFound = TFALSE;
            oDir = pEntity->m_vTranslation - GetTranslation();
            oDir.NormaliseXZ();
            TVector4 oFacing = m_pThrower->GetFacing();
            if (DotProductXZ(oDir, oFacing) > 0.0f ||
                TVector4::DistanceXZ(pEntity->m_vTranslation, m_vTranslation) < 0.25f)
                bFound = TTRUE;
            if (bFound) {
                TFLOAT fTime = sqrtf(2.0f * TMath::Abs(GetTranslation().y - pEntity->GetTranslation().y) / m_fObjectWeight);
                m_vPropVelocity = pEntity->m_vTranslation - m_vTranslation;
                m_vPropVelocity.y = 0.0f;
                m_vPropVelocity.Divide(fTime);
                TFLOAT fSpeed = m_vPropVelocity.Magnitude();
                if (fSpeed > 5.0f || fSpeed < 0.5f) {
                    TMath::Clip(fSpeed, 0.5f, 5.0f);
                    fTime = TVector4::DistanceXZ(m_vTranslation, pEntity->m_vTranslation) / fSpeed;
                    m_vPropVelocity = (pEntity->m_vTranslation - m_vTranslation) / fTime;
                    m_vPropVelocity.y = TMath::Abs(GetTranslation().y - pEntity->GetTranslation().y) / fTime - fTime * 9.0f;
                }
                m_iPullingTarget = 1;
                m_pPulledTarget = pEntity;
                if (fTime > 0.3f) {
                    TMatrix44::MatToQuat(m_qStartRotation, GetTransform());
                    TMatrix44::MatToQuat(m_qTargetRotation, pEntity->GetTransform());
                    m_fPullTime = 0.0f;
                    m_fPullRate = 1.0f / fTime;
                } else {
                    TMatrix44 oMatrix = pEntity->GetTransform();
                    oMatrix.SetTranslation(m_vTranslation);
                    SetMatrix(oMatrix);
                }
                goto done;
            }
        }
        {
            // DEADLOCAL: the holder's facing is at 0x28 in the original's frame and
            // nothing touches the 16 bytes at 0x18 here; the type and name are guesses.
            TVector4 vUnused;
            m_iPullingTarget = 0;
            m_pPulledTarget = TNULL;
            m_vPropVelocity = m_pThrower->GetFacing();
            m_vPropVelocity.w = 1.0f;
            m_vPropVelocity.NormaliseXZ();
            if (a_iMessage == 0x89) {
                m_vPropVelocity.x *= 1.5f;
                m_vPropVelocity.z *= 1.5f;
                m_vPropVelocity.y = -1.5f;
            } else {
                TFLOAT fX = s_vAPropPickupable.x / m_fWeight;
                TFLOAT fZ = s_vAPropPickupable.z / m_fWeight;
                m_vPropVelocity.y = s_vAPropPickupable.y / m_fWeight;
                m_vPropVelocity.x *= fX;
                m_vPropVelocity.z *= fZ;
            }
        }
    done:
        m_ucEntityBits |= 0x40;
        m_iOnGround = 0;
        m_iThrown = a_iMessage == 0x8A;
        m_iIgnoresThrower = 1;
        m_fRespawnTime = 5.0f;
        m_iRespawnState = 1;
        m_iPickupState = 0;
        return;
    }
    case 0x68:
        SetVisible(0);
        m_iBroken = 1;
        return;
    }
}

void APropPickupable::SetHeldLook(TINT a_iHeld)
{
    m_iHeldLook = a_iHeld;
    TINT iFlag = a_iHeld;
    if (iFlag != 0) {
        TBOOL bPlain;
        {
            TRef<AModelInstance> oModel = m_pAnimatable->GetModelRef();
            bPlain = oModel->HasSkinMaterial() ^ 1;
        }
        if (bPlain)
            iFlag = 0;
    }
    {
        TRef<AModelInstance> oModel = m_pAnimatable->GetModelRef();
        AModelInstance *pModel = oModel;
        if (iFlag)
            pModel->m_iFlags |= 8;
        else
            pModel->m_iFlags &= ~8;
    }
    if (a_iHeld == 1) {
        m_pCollision->m_iFlags = 0x10;
        m_iCollisionFlags = 0x50;
    } else {
        m_pCollision->m_iFlags = g_uiSolidCollisionFlags & ~0x10;
        m_iCollisionFlags = ADefaultCollisionFlags::ms_iFlags & ~0x10;
    }
}

void APropPickupable::PostCreate()
{
    if (CanBePickedUpBy(TNULL)) {
        TRef<AModelInstance> oModel = m_pAnimatable->GetModelRef();
        oModel->HasSkinMaterial();
    }
    {
        TRef<AModelInstance> oModel = m_pAnimatable->GetModelRef();
        oModel->SetPhase1();
    }
    {
        TRef<AModelInstance> oModel = m_pAnimatable->GetModelRef();
        oModel->m_iFlags &= ~8;
    }
    m_oMat1B0 = GetTransform();
    AWorldPropAnimated::PostCreate();
}

void APropPickupable::SetHolder(TObject &a_rObject)
{
    TClass *pClass = &ANTWorldEntity::ms_oClass;
    if (a_rObject.GetClass()->IsA(pClass) == 1)
        m_pHitEntity = &static_cast<ANTWorldEntity &>(a_rObject);
}

ANTWorldEntity *APropPickupable::FindSnapTo()
{
    ASnapToCallback oFilter;
    TUINT32 uiCount;
    AEntityHashResult *pResults =
        AEntityHash::ms_pSingleton->FindNearEntity(this, &uiCount, &oFilter, 1, 0x1F4);
    ANTWorldEntity *pFound = TNULL;
    TFLOAT fMaxDistSq = g_fMaxFloat;
    for (TUINT32 i = 0; i < uiCount; i++) {
        if (static_cast<APropSnapTo *>(pResults[i].m_pEntity)->CanSnap() != TTRUE)
            continue;
        if (TVector4::DistanceSq(m_pThrower->m_vTranslation, pResults[i].m_pEntity->m_vTranslation) >= fMaxDistSq)
            continue;
        TVector4 vA = m_pThrower->GetCentre();
        TVector4 vB = pResults[i].m_pEntity->GetCentre();
        if (IsInsideBox(&vA, &vB, pResults[i].m_pEntity->GetHalfSize()))
            pFound = pResults[i].m_pEntity;
    }
    return pFound;
}

TBOOL APropPickupable::IsInsideBox(TVector4 *a_pA, TVector4 *a_pB, TVector4 *a_pC)
{
    TBOOL bResult = TFALSE;
    if (!(a_pA->x < a_pB->x - a_pC->x || a_pA->x > a_pB->x + a_pC->x ||
          a_pA->y < a_pB->y - a_pC->y || a_pA->y > a_pB->y + a_pC->y ||
          a_pA->z < a_pB->z - a_pC->z))
        bResult = a_pA->z <= a_pB->z + a_pC->z;
    return bResult;
}

void APropPickupable::PickUpBy(TObject &a_rObject)
{
    SetHolder(*((ACollisionObject *)&a_rObject)->m_pOwner);
    HandleMessage(static_cast<TObject *>(this), 0x6E, TNULL);
    m_pHitEntity = TNULL;
}

void APropPickupable::NotifyNearby()
{
    TUINT32 uiCount = 0;
    AEntityHashResult *pResults = AEntityHash::ms_pSingleton->FindInRadius(&m_vTranslation, 1.0f, &uiCount,
                                                                          TNULL, 0, 0x1F4, 0);
    // The original tests the first result on every pass (a game bug).
    for (TUINT32 i = 0; i < uiCount; i++) {
        if (pResults->m_pEntity != this)
            pResults[i].m_pEntity->HandleMessage(static_cast<TObject *>(this), 0x6F, &m_vTranslation);
    }
}

void APropPickupable::ResetPickupState()
{
    m_iCanBeThrown = 1;
    m_iRespawnState = 0;
    m_iPickupState = 0;
    m_iThrown = 0;
    m_iPullingTarget = 0;
}

inline TBOOL APropPickupable::CanBePickedUpBy(ANTWorldEntity *)
{
    return IsHeld() ^ 1;
}

inline TBOOL APropPickupable::CanInteract()
{
    return CanBePickedUpBy(TNULL);
}

inline TBOOL APropPickupable::CanBeThrown()
{
    return m_iCanBeThrown;
}

inline TBOOL APropPickupable::IsHeld()
{
    return m_iPickupState;
}

inline TINT APropPickupable::IsThrown()
{
    return m_iThrown;
}

inline TBOOL APropPickupable::IsBomb()
{
    return TFALSE;
}

inline void APropPickupable::OnReleased()
{
    ResetPickupState();
}

// Stand-in for a stripped function: its -1.0f sits after NotifyNearby's
// constants, before the vtables.
static TSTRIPPED void APropPickupable_Stripped01(TFLOAT *a_pOut) { a_pOut[0] = -1.0f; }
