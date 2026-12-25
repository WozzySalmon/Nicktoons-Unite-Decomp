// Unit 0x7F18F4EC-0x7F18FBD8 (was game/AWeaponFlareGun.cpp): AWeaponFlareGun
// (include/game/AWeaponFlareGun.h).

#include <new>
// Nothing here uses them, but the original's .rodata has these strings after
// "bad_alloc", so the file includes it or a header that does.
#include "toshi/TTextureFactory.h"
#include "game/AModelManager.h"
#include "game/AProjectileManager.h"
#include "game/AGameplayData.h"
#include "game/AWeaponManager.h"
#include "game/AWeaponFlareGun.h"
#include "toshi/TString8.h"
#include "game/AProjectileFlare.h"

TDEFINE_CLASS(AWeaponFlareGun, AWeapon, 0x10000, 4);

AWeaponFlareGun::AWeaponFlareGun()
    : m_iCharged(0)
{
    AModelManager *pManager = AModelManager::ms_pSingleton;
    {
        TString8 oName("jimmy_flaregun", 0);
        m_pWeaponModel = pManager->CreateInstance(oName);
    }
    m_pWeaponModel->SetVisible(0);
    m_pWeaponModel->DisableMultiTexture();
    AModelManager *pManager2 = AModelManager::ms_pSingleton;
    {
        TString8 oName("jimmy_flaregoggles", 0);
        m_pGoggles = pManager2->CreateInstance(oName);
    }
    m_pGoggles->SetVisible(0);
    {
        AModelInstance *pGun = m_pWeaponModel;
        TString8 oName("nozzle", 0);
        m_iNozzleBone = pGun->GetBone(oName);
    }
}

// Each model is released and handed back to the manager; m_pUnk18's own
// destructor then runs (a third release, of a null pointer by now).
AWeaponFlareGun::~AWeaponFlareGun()
{
    AModelInstance *pModel = m_pWeaponModel;
    m_pWeaponModel = TNULL;
    AModelManager::ms_pSingleton->DestroyInstance(pModel);
    pModel = m_pGoggles;
    m_pGoggles = TNULL;
    AModelManager::ms_pSingleton->DestroyInstance(pModel);
}

void AWeaponFlareGun::Update(TFLOAT a_fDeltaTime)
{
}

void AWeaponFlareGun::FireFlare(const TVector4 &a_rDirection, const TVector4 *a_pOffset)
{
    TVector4 vPosition;
    TMatrix44 oMatrix;
    m_pWeaponModel->GetBoneMatrix(m_iNozzleBone, oMatrix);
    vPosition = oMatrix.GetTranslation();
    TVector4 vDirection(a_rDirection);
    vDirection.NormaliseXZ();
    TMatrix44 oDirectionMatrix;
    oDirectionMatrix.LookAtDirection(vDirection, TVector4::VEC_NEGY);
    // 0.017453294f (pi/180) is the float at lbl_8008D1A0 in the original.
    oDirectionMatrix.RotateX2(AGameplayData::ms_pSingleton->m_pEffects->m_fFlarePitch * 0.017453294f);
    oDirectionMatrix.GetTranslation() = vPosition;
    oDirectionMatrix.GetBasisVector4(BASISVECTOR_FORWARD, vDirection);

    AProjectileFlare *pProjectile = (AProjectileFlare *)AProjectileManager::ms_pSingleton->Fire(0xB, vPosition, vDirection);
    if (pProjectile != TNULL) {
        TINT iLevel = AWeaponManager::ms_pSingleton->GetLevel(AWeaponManager::GetWeaponOwner(0xA), 0xA);
        pProjectile->SetUp(static_cast<ANTWorldEntity *>(m_pEntity), m_iCharged, iLevel);
        if (a_pOffset) {
            pProjectile->m_vTargetPosition = *a_pOffset;
            pProjectile->m_iHasTarget = TTRUE;
        }
    }
    GetShotCost(m_iCharged, 1);
    Rumble(1, 2, 4);
}

void AWeaponFlareGun::SetVisible(TBOOL a_bVisible)
{
    m_pGoggles->SetVisible(a_bVisible);
    AWeapon::SetVisible(a_bVisible);
}
