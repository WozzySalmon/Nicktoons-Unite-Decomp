// Unit 0x7F16A238-0x7F16B3A8 (to become game/APropShakable.cpp):
// APropShakable (include/game/APropShakable.h).

#include <new>
#include "toshi/TObject.h"
#include "toshi/T2DynamicVector.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TStringManager.h"
// The original file also had TTextureFactory.h's two stripped HAL names in
// its .rodata, between the "[ERROR]" message and the property strings.
#include "toshi/TTextureFactory.h"
#include "toshi/TPString8.h"
#include "toshi/TQuaternion.h"
#include "game/APropShakable.h"
#include "game/AAnimatableObject.h"
#include "game/ANamedAnimationSet.h"
#include "game/ATimmyWeapon.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AEntityParams.h"
#include "game/ASpawnedEnemyView.h"
#include "game/ARewardPickups.h"
#include "game/AGhost.h"
#include "game/ANTEntityManager.h"
#include "game/AEntityParamList.h"
#include "game/AShakableSpawn.h"
#include "game/AEnemyManager.h"
#include "game/APlayerManager.h"
#include "game/TUnk80196F54.h"
#include "game/APlayerEntity.h"
#include "game/AModelInstance.h"
#include "toshi/TRef.h"
#include "game/APickup2.h"

// Declared void here, as in game/APropInteractable.cpp: this TU's caller saw it so
// in the original (the definition returns the vector), and only the void
// declaration sets up the arguments in the original's order (see
// docs/prodg_notes.md, "An unused return value changes the order of constant
// arguments"). The return type is not mangled.
void GetRandomInBox(TVector4 &a_rOut, const TVector4 *a_pcBox, TINT a_iUnk1, TINT a_iUnk2, TFLOAT a_fUnk1, TFLOAT a_fUnk2);

// The enemies the prop spawns (fn_7F16A9E8, slot 33): an AEnemy subclass
// that keeps the prop at 0x400. Its real class is unknown.
class AShakableEnemy : public AEnemy {
public:
    AShakableEnemy(const TPString8 &a_rName);

    APropShakable *m_pUnk400; // 0x400
};

// Data in other units: the animation name, the identity quaternion used for
// the spawn records and the global allocator.
extern TPString8 g_strAnimShake;
extern TPString8 g_strEmpty;
extern T2GlobalAllocator g_oGlobalAllocator;

// Helpers in other units (names from their addresses).
TINT PickRandomPickup(TINT a_iType) __asm__("PickRandomPickup__Fi");
TINT GetPickupKind(const TCHAR *a_szName) __asm__("GetPickupKind__FPCc");
TINT GetAttackPlayer(TINT a_iValue) __asm__("GetAttackPlayer__Fi");
TBOOL IsPlayerAttack(TINT a_iValue) __asm__("IsPlayerAttack__Fi");
TINT GetEnemyType(const TClass *a_pClass);

TDEFINE_CLASS(APropShakable, AWorldPropAnimated, 0x10000, 16);

APropShakable::APropShakable()
    : AWorldPropAnimated(),
      m_pShakeAnimation(TNULL),
      m_strType(g_strEmpty),
      m_iNoOfPickups(0),
      m_iShaking(0),
      m_pListener(TNULL),
      m_oVector(&g_oGlobalAllocator, 4, 4),
      m_fShakeTime(0.0f),
      m_iNumSpawned(0),
      m_iNumToSpawn(0)
{
    m_strParticleSystemType.m_oRef.m_pPtr = TNULL;
    m_iWasShaken = 0;
    m_iTriggerOnce = 0;
    m_iPickupType = 10;
    m_ucEntityBits |= 0x80;
    for (TINT i = 2; i >= 0; i--) {
        m_apSpawnedEnemies[i] = TNULL;
    }
}

APropShakable::~APropShakable()
{
    if (m_pAnimD0 && m_pShakeAnimation) {
        m_pAnimD0->m_oAnimations.GetNamedAnimationSet()->RemoveAnimation(m_pShakeAnimation);
        delete m_pShakeAnimation;
    }
    m_oVector.Clear();
}

void APropShakable::ProcessParams(AEntityParams *a_pProperties)
{
    AWorldPropAnimated::ProcessParams(a_pProperties);
    CreateAnimations();

    a_pProperties->GetString(m_strType, "Type");
    a_pProperties->GetInt(m_iNoOfPickups, "NoOfPickups");
    a_pProperties->GetString(m_strParticleSystemType, "ParticleSystemType");
    a_pProperties->GetIntAsBool(m_iTriggerOnce, "TriggerOnce");

    TPString8 strPickup;
    a_pProperties->GetString(strPickup, "PickupType");
    const TString8 *pString;
    if (!strPickup.GetPtr())
        pString = &TPString8::ms_sEmpty;
    else
        pString = &strPickup.GetPtr()->m_oString;
    m_iPickupType = PickRandomPickup(GetPickupKind(pString->m_pBuffer));
    LoadTargets(a_pProperties);
}

void APropShakable::LoadTargets(AEntityParams *a_pProperties)
{
    AEntityParamList *pTargets = a_pProperties->GetList();
    if (!pTargets)
        return;
    for (TINT i = 0; i < pTargets->m_iCount; i++) {
        AEntityParams *pTarget = &pTargets->m_pEntries[i];
        TClass *pClass = (TClass *)TClass::Find(pTarget->m_szClassName, &ANTWorldEntity::ms_oClass);
        if (!pClass)
            continue;
        AShakableSpawn record;
        record.m_iEnemyType = GetEnemyType(pClass);
        record.m_qRotation.MatToQuat(*pTarget->m_pMatrix);
        record.m_vPosition = *pTarget->m_pVector;
        pTarget->GetBool((TBOOL &)record.m_ucMinPickups, "MinPickups");
        pTarget->GetBool((TBOOL &)record.m_ucMaxPickups, "MaxPickups");
        pTarget->GetString(record.m_strTargetName, "Target");
        record.m_ucPickupType = (TUINT8)m_iPickupType;
        m_iNumToSpawn++;
        m_oVector.PushBack(record);
    }
    if (m_iNumToSpawn > 0) {
        TINT iCount = m_iNumToSpawn;
        if (iCount > 3)
            iCount = 3;
        m_iNumToSpawn = iCount;
        ANTEntityManager::ms_pSingleton->ReserveEnemyType(0x13, iCount, 1);
    }
}

void APropShakable::PostCreate()
{
    for (TINT i = 0; i < m_oVector.Size(); i++) {
        if (!m_oVector.At(i).m_strTargetName.IsEmpty()) {
            m_oVector.Data()[i].m_pTarget = ANTWorldEntity::FindEntity(TPString8::Create(TStringPools::GetTPString8Pool(), m_oVector.At(i).m_strTargetName.GetString(), TNULL));
        } else {
            m_oVector.At(i).m_pTarget = TNULL;
        }
    }
    AWorldPropAnimated::PostCreate();
}

void APropShakable::Tick(TFLOAT a_fDeltaTime)
{
    if (m_fShakeTime > 0.0f)
        m_fShakeTime -= a_fDeltaTime;
    AWorldPropAnimated::Tick(a_fDeltaTime);
}

void APropShakable::HandleMessage(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    if (m_iTriggerOnce != 0 && !(m_iTriggerOnce == 1 && m_iWasShaken == 0))
        return;
    if (m_pShakeAnimation)
        m_pAnimD0->PlayAnimation(g_strAnimShake);
    if (m_iShaking == 0 && IsPlayerAttack(a_iUnk)) {
        APlayerManager *pPlayers = APlayerManager::ms_pSingleton;
        APlayerEntity *pPlayer = pPlayers->GetPlayer(GetAttackPlayer(a_iUnk));
        TVector4 vecDir = pPlayer->GetTranslation() - GetTranslation();
        vecDir.Normalise();
        for (TINT i = 0; i < m_iNoOfPickups; i++) {
            TINT iType = PickRandomPickup(GetPickupKind(m_strType.GetString8().m_pBuffer));
            TVector4 vecTo;
            TVector4 vecFrom = vecDir;
            GetRandomInBox(vecTo, &vecFrom, 2, 4, 4.0f, 10.0f);
            // The asm calls slot 74 on the pickup with this and the offset.
            APickup2 *pSpawned = static_cast<APickup2 *>(ARewardPickups::ms_pSingleton->TakePickup(iType));
            if (pSpawned) {
                pSpawned->SetPosition(m_vTranslation);
                pSpawned->SetMatrix(GetTransform());
                pSpawned->Throw((ACollisionManager2 *)this, vecTo);
            }
        }
        m_iShaking = 1;
    } else if (m_iNumSpawned < m_iNumToSpawn) {
        if (m_fShakeTime > 0.0f)
            return;
        T2DynamicVector<AShakableSpawn>::Iterator itStart = m_oVector.Begin();
        T2DynamicVector<AShakableSpawn>::Iterator itEnd = m_oVector.End();
        TINT i = 0;
        for (;;) {
            TBOOL bDifferent = itStart != itEnd;
            if (!bDifferent || i >= m_iNumToSpawn || i == m_iNumSpawned)
                break;
            i++;
            itStart.m_iIndex++;
        }
        AShakableSpawn *pRecord = &itStart.Value();
        m_apSpawnedEnemies[m_iNumSpawned] = reinterpret_cast<AShakableEnemy *>(AEnemyManager::ms_pSingleton->SpawnEnemy(
            pRecord->m_iEnemyType, pRecord->m_vPosition, pRecord->m_qRotation, (TINT8)pRecord->m_ucMinPickups,
            (TINT8)pRecord->m_ucMaxPickups, TNULL, (TINT8)pRecord->m_ucPickupType, pRecord->m_pTarget, 0));
        if (m_apSpawnedEnemies[m_iNumSpawned]) {
            m_apSpawnedEnemies[m_iNumSpawned]->m_pUnk400 = this;
            m_apSpawnedEnemies[m_iNumSpawned]->AddTarget(GetFirstTarget());
            m_apSpawnedEnemies[m_iNumSpawned]->m_oEnemyFlags2.Set(7, TFALSE);
            m_apSpawnedEnemies[m_iNumSpawned]->ClearEntityBit6();
            if (m_strParticleSystemType.GetString8().Compare("", -1) != 0) {
                AParticleManager::ms_pSingleton->StartEffect(
                    m_strParticleSystemType, m_apSpawnedEnemies[m_iNumSpawned]->GetTranslation(),
                    TVector4::VEC_NEGY, 1);
            }
            m_iNumSpawned++;
        }
        m_fShakeTime = 1.6f;
    } else if (m_pListener) {
        // The prop holds a ghost (its vtable is at +0x24, as in every AEnemy)
        // and passes the event on to it, then clears its target.
        reinterpret_cast<AGhost *>(m_pListener)->OnShieldHit((TINT)a_pUnk, a_iUnk, a_pOut);
        ClaimBy(TNULL);
    }
    m_iWasShaken = 1;
}

void APropShakable::CreateAnimations()
{
    ANamedAnimationSet *pSet = m_pAnimD0->m_oAnimations.GetNamedAnimationSet();

    m_pShakeAnimation = new ANamedAnimation(&g_oGlobalAllocator);

    ANamedAnimationSettings oVec;
    if (m_pShakeAnimation->Create(&g_strAnimShake, m_pAnimD0->GetModelRef()->GetSkeleton(), oVec) == 1) {
        pSet->AddAnimation(m_pShakeAnimation);
    } else {
        delete m_pShakeAnimation;
        m_pShakeAnimation = TNULL;
    }
}

TBOOL APropShakable::ClaimBy(ANTWorldEntity *a_pTarget)
{
    if (m_pListener)
        return TFALSE;
    m_pListener = a_pTarget;
    return TTRUE;
}
