// Unit 0x7F1FBA84-0x7F1FBFF8: ACrystalPool, the pool of ice and fire crystals (split from game/AIceCube.cpp).
#include <new>
#include "toshi/TTextureFactory.h"
#include "game/AIceCube.h"
#include "game/ANTCharEntity.h"
#include "game/ACameraCollisionEdge.h"
#include "game/ACrystalFire.h"
#include "game/ACrystalFireCrack.h"
#include "game/ACrystalIce.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AModelInstance.h"
#include "game/ARandom.h"
#include "game/ASoundManager.h"
#include "game/AModelManager.h"
#include "game/AGameplayData.h"
#include "game/AEntityHash.h"
#include "game/ANTEntityManager.h"
#include "game/AProjectileManager.h"
#include "game/ACrystalPool.h"
#include "game/AProjectileDebris.h"
#include "game/ARandomHelpers.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "toshi/TMath.h"
#include "toshi/TString8.h"

extern TPString8 lbl_80196ED0 __asm__("lbl_80196ED0");
extern TPString8 lbl_8019700C __asm__("lbl_8019700C");
extern TPString8 lbl_80197094 __asm__("lbl_80197094");
extern AModelManager *lbl_801958A0 __asm__("lbl_801958A0");

TINT IsPlayerAttack(TINT a_iUnk) __asm__("IsPlayerAttack__Fi");
TINT IsPropAttack(TINT a_iUnk) __asm__("IsPropAttack__Fi");

ACrystalPool::ACrystalPool()
{
    m_pUnk284 = TNULL;

    for (TINT i = 0; i < 0x60; i++) {
        ACrystalIce *pIce = static_cast<ACrystalIce *>(ANTEntityManager::ms_pSingleton->CreateEntity(&ACrystalIce::ms_oClass));
        m_apUnk04[i] = pIce;
        pIce->LoadModel(TString8("fx_icecrystal03"));
    }
    for (TINT i = 0; i < 0x20; i++) {
        ACrystalFire *pFire = static_cast<ACrystalFire *>(ANTEntityManager::ms_pSingleton->CreateEntity(&ACrystalFire::ms_oClass));
        m_apUnk184[i] = pFire;
        pFire->LoadModel(TString8("fx_cleftguyfire"));
    }
    for (TINT i = 0; i < 0x20; i++) {
        ACrystalFireCrack *pCrack = static_cast<ACrystalFireCrack *>(ANTEntityManager::ms_pSingleton->CreateEntity(&ACrystalFireCrack::ms_oClass));
        m_apUnk204[i] = pCrack;
        pCrack->LoadModel(TString8("fx_cleftguycrack"));
    }
}

void ACrystalPool::SpawnIce(const TVector4 &a_rUnk1, const TVector4 &a_rUnk2)
{
    ACrystalIce *pIce = FindFreeIce();
    if (pIce)
        pIce->Spawn(a_rUnk1, a_rUnk2);
}

void ACrystalPool::SpawnFire(const TVector4 &a_rUnk1, const TVector4 &a_rUnk2, const TVector4 &a_rUnk3)
{
    ACrystalFire *pFire = FindFreeFire();
    if (!pFire)
        return;

    if (!m_pUnk284) {
        void *pEffect = AParticleManager::ms_pSingleton->StartEffect(
            lbl_80196ED0, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
        if (pEffect)
            m_pUnk284 = static_cast<AParticleSystemGeneric *>(pEffect)->GetEmitter(lbl_80196ED0);
    }

    if (m_pUnk284) {
        AParticle *pParticle = m_pUnk284->EmitOne();
        if (pParticle)
            pFire->Spawn(a_rUnk1, a_rUnk2, a_rUnk3, pParticle);
    }
}

void ACrystalPool::SpawnFireCrack(const TVector4 &a_rUnk1, const TVector4 &a_rUnk2, const TVector4 &a_rUnk3)
{
    ACrystalFireCrack *pCrack = FindFreeFireCrack();
    if (pCrack)
        pCrack->Spawn(a_rUnk1, a_rUnk2, a_rUnk3);
}

void ACrystalPool::Update(TFLOAT a_fDeltaTime)
{
    for (TINT i = 0; i < 0x60; i++)
        m_apUnk04[i]->Tick(a_fDeltaTime);
    for (TINT i = 0; i < 0x20; i++)
        m_apUnk204[i]->Tick(a_fDeltaTime);

    if (m_pUnk284) {
        for (TINT i = 0; i < 0x20; i++)
            m_apUnk184[i]->Tick(a_fDeltaTime);

        TBOOL bActive = TFALSE;
        ACrystalFire **ppFires = m_apUnk184;
        for (TINT i = 0; i < 0x20; i++) {
            if (ppFires[i]->m_iActive) {
                bActive = TTRUE;
                break;
            }
        }

        if (!bActive && m_pUnk284) {
            m_pUnk284->m_pUnkC->m_pSystem->Kill();
            m_pUnk284 = TNULL;
        }
    }
}

ACrystalIce *ACrystalPool::FindFreeIce()
{
    TINT iFree = 0;
    for (TINT i = 0; i < 0x60; i++) {
        if (!m_apUnk04[i]->m_iActive)
            iFree++;
    }
    if (!iFree)
        return TNULL;

    TINT iFreeIndex = 0;
    TINT iIndex = ARandom::GetSingleton()->m_oRandom.GetInt(iFree);
    for (TINT i = 0; i < 0x60; i++) {
        if (!m_apUnk04[i]->m_iActive) {
            if (iIndex == iFreeIndex)
                return m_apUnk04[i];
            iFreeIndex++;
        }
    }
    return TNULL;
}

ACrystalFire *ACrystalPool::FindFreeFire()
{
    for (TINT i = 0; i < 0x20; i++) {
        if (!m_apUnk184[i]->m_iActive)
            return m_apUnk184[i];
    }
    return TNULL;
}

ACrystalFireCrack *ACrystalPool::FindFreeFireCrack()
{
    for (TINT i = 0; i < 0x20; i++) {
        if (!m_apUnk204[i]->m_iActive)
            return m_apUnk204[i];
    }
    return TNULL;
}

ACrystalPool::~ACrystalPool()
{
}
