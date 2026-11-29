// Unit 0x7F18F4EC-0x7F18FBD8 (was game/Unk7F18F4EC.cpp): AWeaponFlareGun
// (include/game/AWeaponFlareGun.h).

#include <new>
// Nothing here uses them, but the original's .rodata has these strings after
// "bad_alloc", so the file includes it or a header that does.
#include "toshi/TTextureFactory.h"
#include "game/AWeaponGhostPhaseableImpl.h"
#include "game/TUnk80195C20.h"
#include "game/AWeaponFlareGunImpl.h"
#include "game/AWeaponFlareGun.h"
#include "toshi/TString8.h"

TDEFINE_CLASS(AWeaponFlareGun, AWeapon, 0x10000, 4);

AWeaponFlareGun::AWeaponFlareGun()
{
    m_iUnk10 = 0;
    m_pUnk18 = TNULL;
    TUnk7F05EF50 *pManager = lbl_801958A0;
    {
        TString8 oName("jimmy_flaregun", 0);
        AModelInstance **ppModel = &m_pUnk04;
        AModelInstance *pModel = pManager->Unk7F05F25C(oName);
        AModelInstance *pOld = *ppModel;
        if (pOld != pModel) {
            if (pOld) {
                if (pOld->m_iRefCount-- == 1)
                    delete (TUnk7F05D870Delete *)m_pUnk04;
            }
            *ppModel = pModel;
            if (pModel)
                pModel->m_iRefCount++;
        }
    }
    m_pUnk04->Unk7F05C010(0);
    m_pUnk04->Unk7F05D0AC();
    TUnk7F05EF50 *pManager2 = lbl_801958A0;
    {
        TString8 oName("jimmy_flaregoggles", 0);
        AModelInstance **ppModel = &m_pUnk18;
        AModelInstance *pModel = pManager2->Unk7F05F25C(oName);
        AModelInstance *pOld = *ppModel;
        if (pOld != pModel) {
            if (pOld) {
                if (pOld->m_iRefCount-- == 1)
                    delete (TUnk7F05D870Delete *)m_pUnk18;
            }
            *ppModel = pModel;
            if (pModel)
                pModel->m_iRefCount++;
        }
    }
    m_pUnk18->Unk7F05C010(0);
    {
        AModelInstance *pGun = m_pUnk04;
        TString8 oName("nozzle", 0);
        m_iUnk14 = pGun->Unk7F05C1C0(oName);
    }
}

AWeaponFlareGun::~AWeaponFlareGun()
{
    AModelInstance **ppModel = &m_pUnk04;
    AModelInstance **ppModel2 = &m_pUnk04;
    AModelInstance *pOld = TNULL;
    AModelInstance *pModel = *ppModel;
    AModelInstance *pNull = TNULL;
    if (pModel != pNull) {
        if (pModel->m_iRefCount-- == 1)
            delete (TUnk7F05D870Delete *)m_pUnk04;
        *ppModel = pNull;
        if (pNull)
            pNull->m_iRefCount++;
    }
    lbl_801958A0->Unk7F05F410(pModel);
    ppModel = &m_pUnk18;
    pModel = *ppModel;
    pNull = TNULL;
    if (pModel != pNull) {
        if (pModel->m_iRefCount-- == 1)
            delete (TUnk7F05D870Delete *)m_pUnk18;
        *ppModel = pNull;
        if (pNull)
            pNull->m_iRefCount++;
    }
    lbl_801958A0->Unk7F05F410(pModel);
    pModel = TNULL;
    ppModel2 = &m_pUnk18;
    pOld = m_pUnk18;
    if (pOld != pModel) {
        if (pOld->m_iRefCount-- == 1)
            delete (TUnk7F05D870Delete *)m_pUnk18;
        *ppModel2 = pModel;
        if (pModel)
            pModel->m_iRefCount++;
    }
}
void AWeaponFlareGun::Unk7F18BA0C(TFLOAT a_fDeltaTime)
{
}

void AWeaponFlareGun::Unk7F18B490(TBOOL a_bUnk)
{
    m_pUnk18->Unk7F05C010(a_bUnk);
    AWeapon::Unk7F18B490(a_bUnk);
}

void AWeaponFlareGun::Unk7F18F8D0(const TVector4 &a_rDirection, const TVector4 *a_pOffset)
{
    TVector4 vPosition;
    TMatrix44 oMatrix;
    TVector4 vDirection;
    TMatrix44 oDirectionMatrix;

    m_pUnk04->Unk7F05C25C(m_iUnk14, oMatrix);
    vPosition = *(const TVector4 *)&oMatrix.m_f41;
    vDirection = a_rDirection;
    vDirection.NormaliseXZ();
    oDirectionMatrix.Unk7F2933F8(vDirection, TVector4::VEC_NEGY);
    // 0.017453294f (pi/180) is the float at lbl_8008D1A0 in the original.
    oDirectionMatrix.Unk7F293218(TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk68 * 0.017453294f);
    *(TVector4 *)&oDirectionMatrix.m_f41 = vPosition;
    vDirection = *(const TVector4 *)&oDirectionMatrix.m_f31;

    TUnk7F16D7CC *pProjectile = TUnk80195C20::ms_pSingleton->Unk7F16D5C4(0xB, vPosition, vDirection);
    if (pProjectile != TNULL) {
        void *pEffect = (void *)TUnk80195C40::ms_pSingleton->Unk7F196290(Unk7F196500(0xA), 0xA);
        pProjectile->m_pUnk40 = m_pEntity;
        pProjectile->m_iUnk84 = m_iUnk10;
        pProjectile->m_pUnkB0 = pEffect;
        pProjectile->m_bUnkB4 = TFALSE;
        if (a_pOffset) {
            pProjectile->m_vUnkC0 = *a_pOffset;
            pProjectile->m_bUnkB4 = TTRUE;
        }
    }
    Unk7F18B524(m_iUnk10, 1);
    Unk7F18B8E0(1, 2, 4);
}
