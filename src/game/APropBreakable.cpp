// Unit 0x7F1605DC-0x7F1617F0: APropBreakable, a prop that takes damage
// from particular attack kinds and spawns debris/pickups when it breaks.
#include <new>
#include "game/APropBreakable.h"
#include "game/AAnimatableObject.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AModelInstance.h"
#include "game/AProjectileDebris.h"
#include "game/ANTWorldEntity.h"
#include "game/APlayerEntity.h"
#include "game/AEntityParams.h"
#include "game/ARandom.h"
#include "game/ASoundManager.h"
#include "game/ARewardPickups.h"
#include "game/AProjectileManager.h"
#include "game/ANTEntityManager.h"
#include "toshi/TTextureFactory.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TMatrix44.h"
#include "toshi/TUtil.h"
#include "game/APickup2.h"

extern T2GlobalAllocator g_oGlobalAllocator __asm__("g_oGlobalAllocator");
extern TPString8 g_strAnimShake __asm__("g_strAnimShake");
extern TPString8 g_strExplosionBarrel __asm__("g_strExplosionBarrel");

TINT PickRandomPickup(TINT iType) __asm__("PickRandomPickup__Fi");
TINT GetPickupKind(const TCHAR *a_szName) __asm__("GetPickupKind__FPCc");
TINT GetMaterialKind(const TCHAR *a_szName) __asm__("GetMaterialKind__FPCc");
TINT GetPieceCount(TINT a_iUnk) __asm__("GetPieceCount__Fi");
TINT GetAttackDamage(TINT a_iUnk) __asm__("GetAttackDamage__Fi");
// The random-vector helper (game/ARandomHelpers.cpp) returns the vector by
// value: the caller passes the result's address as a hidden first argument.
TVector4 GetRandomThrowVelocity(TINT a_iUnk1, TFLOAT a_fUnk1, TFLOAT a_fUnk2, TINT a_iUnk2);
TDEFINE_CLASS(APropBreakable, APropPickupable, 0x10000, 16);

APropBreakable::APropBreakable()
    : APropPickupable(1, 1),
      m_fMinThrowSpeed(4.0f),
      m_fMaxThrowSpeed(7.0f),
      m_str258(),
      m_iHitPoints(1),
      m_pHitListener(TNULL),
      m_oVec270(&g_oGlobalAllocator, 4, 4),
      m_pBreakAnimation(TNULL),
      m_iBreakRequested(0),
      m_iPreviousBreakRequested(0),
      m_bPickupable(TTRUE)
{
    m_iBreakSound = 0x11D;
    m_ucEntityBits |= 0x80;
    m_iMaterialKind = 0xC;
    m_iHitPointsLeft = m_iHitPoints;
}

APropBreakable::~APropBreakable()
{
    m_oVec270.Clear();
    if (m_pAnimatable != TNULL && m_pBreakAnimation != 0) {
        m_pAnimatable->m_oAnimations.GetNamedAnimationSet()->RemoveAnimation(m_pBreakAnimation);
        delete m_pBreakAnimation;
    }
}

void APropBreakable::ProcessParams(AEntityParams *a_pProperties)
{
    APropPickupable::ProcessParams(a_pProperties);

    TPString8 oString;
    a_pProperties->GetString(oString, "Type");
    m_iPickup = PickRandomPickup(GetPickupKind(oString.GetString8().m_pBuffer));
    a_pProperties->GetString(oString, "DebrisType");
    m_iMaterialKind = GetMaterialKind(oString.GetString8().m_pBuffer);

    a_pProperties->GetInt(m_iHitPoints, "HitPoints");
    m_iHitPointsLeft = m_iHitPoints;
    a_pProperties->GetIntAsBool(m_bPickupable, "Pickupable");
}

void APropBreakable::CreateWithHealth(const TMatrix44 &a_rcMatrix, const TVector4 &a_rcVec, const TCHAR *a_szModel, TINT a_iUnk)
{
    TMatrix44 oMatrix = a_rcMatrix;
    TVector4 oVec = a_rcVec;
    APropPickupable::CreateAt((TVector4 *)&oMatrix, &oVec, a_szModel, 1, 1);

    PickRandomPickup(GetPickupKind("empty"));
    m_iPickup = 2;
    m_iBreakSound = 0x11C;
    m_iHitPoints = a_iUnk;
    m_iHitPointsLeft = a_iUnk;
    m_str258 = g_strExplosionBarrel;
    m_bPickupable = TTRUE;
}

TBOOL APropBreakable::CanBePickedUpBy(ANTWorldEntity *)
{
    TBOOL bResult = TFALSE;
    if (m_bPickupable && IsHeld() != 1)
        bResult = TTRUE;
    return bResult;
}

void APropBreakable::HandleMessage(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    // The shared slot's first argument is main's void * to a TObject; the
    // entity's TObject base sits at 0x18.
    if (IsHeld() && a_iUnk != 0x89 && a_iUnk != 0x8A)
        return;

    // Each kind of hit counts once while its timer runs.
    ADamageTimer oEntry;
    oEntry.m_iAttacker = a_iUnk;
    oEntry.m_fTime = 0.75f;
    T2DynamicVector<ADamageTimer>::Iterator itFound = m_oVec270.Find(oEntry);
    if (m_oVec270.End() == itFound) {
        m_oVec270.PushBack(oEntry);
        m_iHitPointsLeft -= GetAttackDamage(a_iUnk);
    }

    switch (a_iUnk) {
    case 0x88:
    case 0x89:
    case 0x8A:
        APropPickupable::HandleMessage(a_pUnk, a_iUnk, a_pOut);
        return;
    case 0x1A:
    case 0x1B:
    case 0x1C: {
        TINT iResult = Unk7F0846C4();
        if (iResult == 1)
            m_iBreakRequested = iResult;
        return;
    }
    case 0x6A:
    case 0x6B:
    case 0x6C: {
        TObject &rObject = *static_cast<TObject *>(a_pUnk);
        ANTCharEntity &rChar = static_cast<ANTCharEntity &>(rObject);
        m_iHitPointsLeft -= rChar.IsShielding();
        break;
    }
    }
    if (m_iHitPointsLeft <= 0 && m_iHitPoints > 0 && Unk7F0846C4() == 0) {
        m_iBreakRequested = 1;
        HitOwner((ANTWorldEntity *)a_pUnk, a_iUnk);
    }
}

void APropBreakable::Break()
{
    if (m_iBreakSound != -1)
        ASoundManager::ms_pSingleton->PlayCue3D(m_iBreakSound, m_vTranslation.AsVector3(), -1.0f);

    SetVisible(0);
    TVector4 vDir = TVector4::VEC_ZERO;
    TVector4 vPos = GetTranslation();
    if (m_str258.GetString8().Length() != 0)
        AParticleManager::ms_pSingleton->StartEffect(m_str258, vPos, TVector4::VEC_NEGY, TTRUE);

    if (m_iMaterialKind != 0xC) {
        AProjectileDebris *aDebris[10];
        for (TINT i = 0; i < 10; i++) {
            vDir = GetRandomThrowVelocity(2, m_fMinThrowSpeed, m_fMaxThrowSpeed, 4);
            aDebris[i] = (AProjectileDebris *)AProjectileManager::ms_pSingleton->Fire(7, vPos, vDir);
            if (aDebris[i]) {
                aDebris[i]->SetMaterial(m_iMaterialKind, TVector4(1.0f, 1.0f, 1.0f, 1.0f));
                aDebris[i]->m_pThrower = this;
            }
            if (GetPieceCount(m_iMaterialKind) - 1 <= i)
                break;
        }
    }

    ATriggerUtil *pList = this;
    if (pList->GetFirstTarget() != TNULL) {
        ANTWorldEntity *pEntity = pList->GetFirstTarget();
        pEntity->OnTriggered(this, 0);
    }
    ANTEntityManager::ms_pSingleton->HideEntity(this);
}

void APropBreakable::HitOwner(ANTWorldEntity *a_pEntity, TINT a_iUnk)
{
    if (m_pHitListener) {
        m_pHitListener->OnPropHit(a_pEntity, a_iUnk, 0);
        SetHitListener(0);
    }
}

void APropBreakable::DropPickup()
{
    TVector4 vUnk = GetRandomThrowVelocity(2, 3.0f, 6.0f, 4);
    ANTWorldEntity *pPickup = ARewardPickups::ms_pSingleton->TakePickup(m_iPickup);
    if (pPickup) {
        // Slot 74 is the pickup's: it is passed this and the offset.
        APickup2 *pAnimated = static_cast<APickup2 *>(pPickup);
        pAnimated->SetMatrix(GetTransform());
        pAnimated->SetPosition(m_vTranslation);
        pAnimated->Throw(this, vUnk);
    }
}

TBOOL APropBreakable::SetHitListener(APropHitListener *a_pTarget)
{
    if (m_pHitListener != TNULL)
        return TFALSE;
    m_pHitListener = a_pTarget;
    return TTRUE;
}

void APropBreakable::Tick(TFLOAT a_fDeltaTime)
{
    APropPickupable::Tick(a_fDeltaTime);
    TINT iState = m_iBreakRequested;
    if (iState == 1) {
        if (m_pBreakAnimation != 0) {
            if (m_iPreviousBreakRequested == 0) {
                m_pAnimatable->PlayAnimation(g_strAnimShake);
                m_iPreviousBreakRequested = iState;
            }
            TBOOL bReady = m_pAnimatable->m_oAnimations.GetMainAnimation() != TNULL;
            if (!bReady) {
                Break();
                DropPickup();
            }
        } else {
            Break();
            DropPickup();
        }
    }
    for (TINT i = 0; i < m_oVec270.Size(); i++) {
        m_oVec270.At(i).m_fTime -= a_fDeltaTime;
        if (m_oVec270.At(i).m_fTime <= 0.0f) {
            m_oVec270.Erase(m_oVec270.Find(m_oVec270.At(i)));
        }
    }
}

TFLOAT APropBreakable::UnkStrippedZero2() { return 0.0f; }

void APropBreakable::ResetPickupState()
{
    m_iPreviousBreakRequested = 0;
    m_iBreakRequested = 0;
    RestoreHealth();
    APropPickupable::ResetPickupState();
}

void APropBreakable::PostCreate()
{
    ANamedAnimationSet *pSet = m_pAnimatable->m_oAnimations.GetNamedAnimationSet();
    m_pBreakAnimation = new ANamedAnimation(&g_oGlobalAllocator);
    ANamedAnimationSettings oVec;
    if (m_pBreakAnimation->Create(&g_strAnimShake, m_pAnimatable->GetModelRef()->GetSkeleton(), oVec) == 1) {
        pSet->AddAnimation(m_pBreakAnimation);
    } else {
        delete m_pBreakAnimation;
        m_pBreakAnimation = TNULL;
    }
    APropPickupable::PostCreate();
}
