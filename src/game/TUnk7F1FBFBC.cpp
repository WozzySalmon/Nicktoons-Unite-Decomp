// Unit 0x7F1FBA84-0x7F1FBFF8: TUnk7F1FBFBC, the pool of ice and fire crystals (split from game/AIceCube.cpp).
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
#include "game/TUnk7F05EF50.h"
#include "game/TUnk8019599C.h"
#include "game/AEntityHash.h"
#include "game/ANTEntityManager.h"
#include "game/TUnk80195C20.h"
#include "game/TUnk7F1FBFBC.h"
#include "game/AProjectileDebris.h"
#include "game/Unk7F1AA84C.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "toshi/TMath.h"
#include "toshi/TString8.h"

extern TPString8 lbl_80196ED0 __asm__("lbl_80196ED0");
extern TPString8 lbl_8019700C __asm__("lbl_8019700C");
extern TPString8 lbl_80197094 __asm__("lbl_80197094");
extern TUnk7F05EF50 *lbl_801958A0 __asm__("lbl_801958A0");

TINT Unk7F0776EC(TINT a_iUnk) __asm__("fn_7F0776EC");
TINT Unk7F077714(TINT a_iUnk) __asm__("fn_7F077714");

TUnk7F1FBFBC::TUnk7F1FBFBC()
{
    m_pUnk284 = TNULL;

    for (TINT i = 0; i < 0x60; i++) {
        ACrystalIce *pIce = static_cast<ACrystalIce *>(ANTEntityManager::ms_pSingleton->Unk7F080774(&ACrystalIce::ms_oClass));
        m_apUnk04[i] = pIce;
        pIce->Unk7F1FA050(TString8("fx_icecrystal03"));
    }
    for (TINT i = 0; i < 0x20; i++) {
        ACrystalFire *pFire = static_cast<ACrystalFire *>(ANTEntityManager::ms_pSingleton->Unk7F080774(&ACrystalFire::ms_oClass));
        m_apUnk184[i] = pFire;
        pFire->Unk7F1FA050(TString8("fx_cleftguyfire"));
    }
    for (TINT i = 0; i < 0x20; i++) {
        ACrystalFireCrack *pCrack = static_cast<ACrystalFireCrack *>(ANTEntityManager::ms_pSingleton->Unk7F080774(&ACrystalFireCrack::ms_oClass));
        m_apUnk204[i] = pCrack;
        pCrack->Unk7F1FA050(TString8("fx_cleftguycrack"));
    }
}

void TUnk7F1FBFBC::Unk7F1FBC1C(const TVector4 &a_rUnk1, const TVector4 &a_rUnk2)
{
    ACrystalIce *pIce = Unk7F1FBEB4();
    if (pIce)
        pIce->Unk7F1FB784(a_rUnk1, a_rUnk2);
}

void TUnk7F1FBFBC::Unk7F1FBC74(const TVector4 &a_rUnk1, const TVector4 &a_rUnk2, const TVector4 &a_rUnk3)
{
    ACrystalFire *pFire = Unk7F1FBF64();
    if (!pFire)
        return;

    if (!m_pUnk284) {
        void *pEffect = TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(
            lbl_80196ED0, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
        if (pEffect)
            m_pUnk284 = static_cast<AParticleSystemGeneric *>(pEffect)->GetEmitter(lbl_80196ED0);
    }

    if (m_pUnk284) {
        AParticle *pParticle = m_pUnk284->Unk7F233D80();
        if (pParticle)
            pFire->Unk7F1FAB30(a_rUnk1, a_rUnk2, a_rUnk3, pParticle);
    }
}

void TUnk7F1FBFBC::Unk7F1FBD28(const TVector4 &a_rUnk1, const TVector4 &a_rUnk2, const TVector4 &a_rUnk3)
{
    ACrystalFireCrack *pCrack = Unk7F1FBF90();
    if (pCrack)
        pCrack->Unk7F1FB274(a_rUnk1, a_rUnk2, a_rUnk3);
}

void TUnk7F1FBFBC::Unk7F1FBD74(TFLOAT a_fDeltaTime)
{
    for (TINT i = 0; i < 0x60; i++)
        m_apUnk04[i]->Unk7F082B5C(a_fDeltaTime);
    for (TINT i = 0; i < 0x20; i++)
        m_apUnk204[i]->Unk7F082B5C(a_fDeltaTime);

    if (m_pUnk284) {
        for (TINT i = 0; i < 0x20; i++)
            m_apUnk184[i]->Unk7F082B5C(a_fDeltaTime);

        TBOOL bActive = TFALSE;
        ACrystalFire **ppFires = m_apUnk184;
        for (TINT i = 0; i < 0x20; i++) {
            if (ppFires[i]->m_iUnk188) {
                bActive = TTRUE;
                break;
            }
        }

        if (!bActive && m_pUnk284) {
            m_pUnk284->m_pUnkC->m_pUnk0->Unk7F22CF78();
            m_pUnk284 = TNULL;
        }
    }
}

ACrystalIce *TUnk7F1FBFBC::Unk7F1FBEB4()
{
    TINT iFree = 0;
    for (TINT i = 0; i < 0x60; i++) {
        if (!m_apUnk04[i]->m_iUnk188)
            iFree++;
    }
    if (!iFree)
        return TNULL;

    TINT iFreeIndex = 0;
    TINT iIndex = ARandom::GetSingleton()->m_oRandom.GetInt(iFree);
    for (TINT i = 0; i < 0x60; i++) {
        if (!m_apUnk04[i]->m_iUnk188) {
            if (iIndex == iFreeIndex)
                return m_apUnk04[i];
            iFreeIndex++;
        }
    }
    return TNULL;
}

ACrystalFire *TUnk7F1FBFBC::Unk7F1FBF64()
{
    for (TINT i = 0; i < 0x20; i++) {
        if (!m_apUnk184[i]->m_iUnk188)
            return m_apUnk184[i];
    }
    return TNULL;
}

ACrystalFireCrack *TUnk7F1FBFBC::Unk7F1FBF90()
{
    for (TINT i = 0; i < 0x20; i++) {
        if (!m_apUnk204[i]->m_iUnk188)
            return m_apUnk204[i];
    }
    return TNULL;
}

TUnk7F1FBFBC::~TUnk7F1FBFBC()
{
}
