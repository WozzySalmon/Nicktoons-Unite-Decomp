// Unit 0x7F142168-0x7F142FB4 (was game/APickup2.cpp): APickup2, the
// base of the game's pickups. The functions are in the original's order.

#include <new>
// The original's .rodata has these strings after "bad_alloc", though this
// file's code does not use them.
#include "toshi/TTextureFactory.h"
#include "toshi/TMath.h"
#include "toshi/TMatrix44.h"
#include "game/APickup2.h"
#include "game/ANTCharEntity.h"
#include "game/APlayerEntity.h"
#include "game/AModelInstance.h"
#include "game/AEntityParams.h"
#include "game/AStaticMeshManager.h"
#include "game/ACollisionManager2.h"
#include "game/AGameplayData.h"
#include "game/APlayerManager.h"
#include "game/ANickToonsWorldState.h"
#include "game/ACameraCollisionEdge.h"
#include "game/ASoundManager.h"

TDEFINE_CLASS_NORUNTIME(APickup2, AWorldPropStatic, 0x10000, 1);

TFLOAT g_fPickupMagnetRangeSq = -1.0f;

APickup2::APickup2(TINT a_iMessage, const TString8 &a_rName, TINT a_iUnk, TFLOAT a_fHeightOffset)
{
    AStaticMesh *pUnk = &m_oStaticMesh;
    m_fHeightOffset = a_fHeightOffset;
    m_vVelocity = TVector4::VEC_ZERO;
    m_iPickupState = 0;
    m_iUnk134 = 0;
    m_vStartPosition = TVector4::VEC_ZERO;
    m_fRespawnTime = 0.0f;
    m_fRespawn = -1.0f;
    m_uiCue = -1;
    m_fSpeed = 0.0f;
    m_iCharacter = 4;
    m_iFrozen = 0;
    m_pCollector = TNULL;
    m_pThrower = TNULL;
    m_iMessage = a_iMessage;

    APickupTuning *pInner = AGameplayData::ms_pSingleton->m_pPickups;
    TFLOAT fRadius = pInner->m_fSearchRadius;
    g_fPickupMagnetRangeSq = fRadius * fRadius;

    m_pCollision->m_iFlags = 0;
    AStaticMeshManager::ms_pSingleton->RegisterMesh(&a_rName, pUnk);

    if (a_iUnk != 0)
        pUnk->m_pModelInstance->SetBlendModeAlpha();
    if (pUnk->m_pModelInstance->HasFXMaterial() != TFALSE)
        pUnk->m_pModelInstance->SetFXMaterialFlag(1);

    AWorldPropStatic::SetMatrix(TMatrix44::IDENTITY);

    TVector4 vColour(0.25f, 0.25f, 0.25f);
    SetHalfSize(vColour);
    ANTWorldEntityStaticMesh::SetVisible(1);
}

APickup2::~APickup2()
{
}

void APickup2::Activate()
{
    m_vVelocity = TVector4::VEC_ZERO;
    m_iCharacter = 4;
    m_iPickupState = 0;
    m_iUnk134 = 0;
    m_fRespawnTime = 0.0f;
    m_iFrozen = 0;
    m_pCollector = TNULL;
    m_pThrower = TNULL;
    m_fSpeed = 0.0f;
}

void APickup2::Deactivate()
{
    m_iPickupState = 1;
}

void APickup2::ProcessParams(AEntityParams *a_pProperties)
{
    ANTWorldEntity::ProcessParams(a_pProperties);
    ATriggerUtil::ProcessParams(a_pProperties);
    a_pProperties->GetFloat(m_fRespawn, "Respawn");
}

void APickup2::PostCreate()
{
    GetPosition(m_vStartPosition);
}

void APickup2::SetHalfSize(const TVector4 &a_rcColour)
{
    m_pCollision->m_vHalfSize = a_rcColour;
    m_fEntityRadius = 2.0f;
    ANTWorldEntity::SetHalfSize(a_rcColour);
}

// Compute the product before overwriting the destination. Both homing
// calculations reuse the same stack slot for the product.
static inline void ScaleVector(TVector4 &a_rResult, const TVector4 &a_rcVector, TFLOAT a_fScale)
{
    TVector4 vProduct;
    vProduct.Multiply(a_rcVector, a_fScale);
    a_rResult = vProduct;
}

void APickup2::Tick(TFLOAT a_fDeltaTime)
{
    if (m_iFrozen != 0)
        return;

    ANTWorldEntity::Tick(a_fDeltaTime);

    switch (m_iPickupState) {
    case 2:
        UpdateFall(a_fDeltaTime);
        return;
    case 4:
        m_fRespawnTime -= a_fDeltaTime;
        if (m_fRespawnTime < 0.0f) {
            SetVisible(1);
            m_iPickupState = 0;
            Activate();
        }
        return;
    default:
        if (m_pCollector == TNULL) {
            if ((m_ucEntityBits & 0x10) != 0) {
                m_pCollector = APlayerManager::ms_pSingleton->GetClosestPlayerWithin(
                    m_vTranslation, TTRUE, TTRUE, g_fPickupMagnetRangeSq);
                if (m_pCollector != TNULL)
                    m_iCharacter = m_pCollector->m_iCharacterId;
            }
            return;
        }
        {
            TVector4 vDir = m_pCollector->GetCentre() - GetTranslation();
            vDir.Normalise();
            TVector4 vMove;
            TVector4 vVelocity;
            ScaleVector(vVelocity, vDir, m_fSpeed);
            ScaleVector(vMove, vVelocity, a_fDeltaTime);
            TFLOAT fDistance = vMove.Magnitude();
            TFLOAT fStep;
            ACollisionObject *pCollision = m_pCollector->m_pCollision;
            if (pCollision->CollideSweptBox(GetCentre(), *GetHalfSize(), vDir, &fDistance, &vVelocity, 0.0f, &fStep, 0x27,
                                            TNULL) != 0) {
                CollectByPlayer();
            } else {
                TVector4 vNew = m_vTranslation + vMove;
                APickup2::SetPosition(vNew);
                m_fSpeed += AGameplayData::ms_pSingleton->m_pPickups->m_fAcceleration * a_fDeltaTime;
            }
        }
    }
}

void APickup2::CollectByPlayer()
{
    APlayerEntity *pPlayer = APlayerManager::ms_pSingleton->FindByCharacter(m_iCharacter);
    if (pPlayer != TNULL) {
        OnTouched((*pPlayer), TNULL, TNULL, TNULL);
        if (pPlayer->IsPlayerControlled() != 0) {
            if (pPlayer->IsDead() == 0)
                return;
        }
    }
    OnCollected();
}

void APickup2::SetPosition(const TVector4 &a_rcPosition)
{
    AWorldPropStatic::SetPosition(a_rcPosition);
}

void APickup2::OnCollected()
{
    ATriggerUtil *pBase;
    if (m_uiCue == 0xFFFFFFFF)
        SetPickupCue(1);
    else
        ASoundManager::ms_pSingleton->PlayCue(m_uiCue);

    pBase = this;
    if (pBase->GetFirstTarget() != TNULL) {
        ANTWorldEntity *pOther = pBase->GetFirstTarget();
        pOther->OnTriggered(this, TNULL);
    }

    SetVisible(0);
    if (m_fRespawn > 0.0f) {
        Deactivate();
        m_iPickupState = 4;
        m_fRespawnTime = m_fRespawn;
        m_pCollector = TNULL;
        SetPosition(m_vStartPosition);
    } else {
        SetInHash(TFALSE);
        Deactivate();
    }
}

void APickup2::Throw(ANTWorldEntity *a_pThrower, const TVector4 &a_rOffset)
{
    m_pThrower = a_pThrower;
    m_iPickupState = 2;
    TVector4 *pVelocity = &m_vVelocity;
    m_vVelocity.x += a_rOffset.x;
    pVelocity->y += a_rOffset.y;
    pVelocity->z += a_rOffset.z;
}

void APickup2::UpdateFall(TFLOAT a_fDeltaTime)
{
    m_vVelocity.y += a_fDeltaTime * 10.0f;

    TVector4 vScaled = m_vVelocity * a_fDeltaTime;
    TFLOAT fMag = vScaled.Magnitude();
    vScaled.Normalise();
    ACollisionManager2 *pWorld = ACollisionManager2::ms_pSingleton;
    TVector4 vResult;
    TINT iOut;

    void *pHit = pWorld->CollideSweptAABB(
            GetCentre() + TVector4(0.0f, m_fHeightOffset, 0.0f), *GetHalfSize(), vScaled, &fMag, &vResult, 0.0f, &iOut,
            m_pThrower->m_pCollision,
            TNULL, 8, -0xB1, 0x27);
    if (pHit != TNULL) {
        if (m_vVelocity.Magnitude() <= 1.5f) {
            m_vVelocity = TVector4::VEC_ZERO;
            EndTrail();
            m_iPickupState = 0;
        } else {
            TFLOAT fDot = m_vVelocity.DotProduct3(vResult);
            TVector4 vPush = vResult;
            vPush.Multiply(2.0f * fDot);
            m_vVelocity -= vPush;
            m_vVelocity.Multiply(0.4f);
        }
    }

    TVector4 vPos = GetTranslation() + m_vVelocity * a_fDeltaTime;
    APickup2::SetPosition(vPos);
}

TSTRIPPED TFLOAT APickup2::UnkStripped() { return -1.0f; }

void APickup2::OnTouched(TObject &a_rObject, TVector4 *a_pPosition, TVector4 *a_pNormal, TPString8 *a_pGroup)
{
    TObject *pObject = &a_rObject;
    if (m_iFrozen != 0 || m_iPickupState == 4 || pObject == TNULL)
        return;

    TClass *pCharClass = &ANTCharEntity::ms_oClass;
    if (pObject->GetClass()->IsA(pCharClass) == TFALSE)
        return;

    ANTWorldEntity &rEntity = static_cast<ANTWorldEntity &>(*pObject);
    ANTWorldEntity *pEntity = &rEntity;
    if (pEntity->IsDead() != 0)
        return;
    if (((ANTCharEntity *)pEntity)->IsPlayerControlled() == 1) {
        TObject *pThisObject = this;
        pEntity->HandleMessage(pThisObject, m_iMessage, TNULL);
        OnCollected();
    }
}

void APickup2::SetPickupCue(TINT a_iPickupCue)
{
    if (a_iPickupCue == 1)
        m_uiCue = 2;
}

void APickup2::SetPickupFrozen(TINT a_iFrozen)
{
    if (m_pCollector != TNULL)
        CollectByPlayer();

    TINT iState = m_iPickupState;
    m_iFrozen = a_iFrozen;
    TBOOL bSet = TFALSE;
    if (iState != 4 && iState != 1)
        bSet = TTRUE;
    if (bSet != TFALSE)
        ANTWorldEntityStaticMesh::SetVisible(a_iFrozen ^ 1);
}
