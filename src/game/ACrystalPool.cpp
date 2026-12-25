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

extern TPString8 g_strCleftDecal __asm__("g_strCleftDecal");
extern TPString8 g_strFxIcecube __asm__("g_strFxIcecube");
extern TPString8 g_strIceShredsFreeze __asm__("g_strIceShredsFreeze");
extern AModelManager *g_pModelManager __asm__("g_pModelManager");

TINT IsPlayerAttack(TINT a_iUnk) __asm__("IsPlayerAttack__Fi");
TINT IsPropAttack(TINT a_iUnk) __asm__("IsPropAttack__Fi");

ACrystalPool::ACrystalPool()
{
    m_pEmitter = TNULL;

    for (TINT i = 0; i < 0x60; i++) {
        ACrystalIce *pIce = static_cast<ACrystalIce *>(ANTEntityManager::ms_pSingleton->CreateEntity(&ACrystalIce::ms_oClass));
        m_apIce[i] = pIce;
        pIce->LoadModel(TString8("fx_icecrystal03"));
    }
    for (TINT i = 0; i < 0x20; i++) {
        ACrystalFire *pFire = static_cast<ACrystalFire *>(ANTEntityManager::ms_pSingleton->CreateEntity(&ACrystalFire::ms_oClass));
        m_apFires[i] = pFire;
        pFire->LoadModel(TString8("fx_cleftguyfire"));
    }
    for (TINT i = 0; i < 0x20; i++) {
        ACrystalFireCrack *pCrack = static_cast<ACrystalFireCrack *>(ANTEntityManager::ms_pSingleton->CreateEntity(&ACrystalFireCrack::ms_oClass));
        m_apFireCracks[i] = pCrack;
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

    if (!m_pEmitter) {
        void *pEffect = AParticleManager::ms_pSingleton->StartEffect(
            g_strCleftDecal, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
        if (pEffect)
            m_pEmitter = static_cast<AParticleSystemGeneric *>(pEffect)->GetEmitter(g_strCleftDecal);
    }

    if (m_pEmitter) {
        AParticle *pParticle = m_pEmitter->EmitOne();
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
        m_apIce[i]->Tick(a_fDeltaTime);
    for (TINT i = 0; i < 0x20; i++)
        m_apFireCracks[i]->Tick(a_fDeltaTime);

    if (m_pEmitter) {
        for (TINT i = 0; i < 0x20; i++)
            m_apFires[i]->Tick(a_fDeltaTime);

        TBOOL bActive = TFALSE;
        ACrystalFire **ppFires = m_apFires;
        for (TINT i = 0; i < 0x20; i++) {
            if (ppFires[i]->m_iActive) {
                bActive = TTRUE;
                break;
            }
        }

        if (!bActive && m_pEmitter) {
            m_pEmitter->m_pData->m_pSystem->Kill();
            m_pEmitter = TNULL;
        }
    }
}

ACrystalIce *ACrystalPool::FindFreeIce()
{
    TINT iFree = 0;
    for (TINT i = 0; i < 0x60; i++) {
        if (!m_apIce[i]->m_iActive)
            iFree++;
    }
    if (!iFree)
        return TNULL;

    TINT iFreeIndex = 0;
    TINT iIndex = ARandom::GetSingleton()->m_oRandom.GetInt(iFree);
    for (TINT i = 0; i < 0x60; i++) {
        if (!m_apIce[i]->m_iActive) {
            if (iIndex == iFreeIndex)
                return m_apIce[i];
            iFreeIndex++;
        }
    }
    return TNULL;
}

ACrystalFire *ACrystalPool::FindFreeFire()
{
    for (TINT i = 0; i < 0x20; i++) {
        if (!m_apFires[i]->m_iActive)
            return m_apFires[i];
    }
    return TNULL;
}

ACrystalFireCrack *ACrystalPool::FindFreeFireCrack()
{
    for (TINT i = 0; i < 0x20; i++) {
        if (!m_apFireCracks[i]->m_iActive)
            return m_apFireCracks[i];
    }
    return TNULL;
}

ACrystalPool::~ACrystalPool()
{
}
