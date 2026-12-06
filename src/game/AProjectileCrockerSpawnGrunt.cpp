// Unit 0x7F17031C-0x7F170D7C (was game/Unk7F17031C.cpp):
// AProjectileCrockerSpawnGrunt (include/game/AProjectileCrockerSpawnGrunt.h).

#include <new>
// Nothing here uses these strings directly, but the original's .rodata has
// them after "bad_alloc" and before this unit's effect names.
#include "toshi/TTextureFactory.h"
#include "game/AProjectileCrockerSpawnGrunt.h"
#include "game/ANTWorldEntity.h"
#include "game/AWeaponGhostPhaseableImpl.h"
#include "game/TUnk7F063540.h"
#include "game/TUnk7F1708AC.h"
#include "game/TUnk801958E8.h"
#include "game/TUnk80195AE0.h"
#include "toshi/TQuaternion.h"
#include "toshi/TString8.h"

// The manager singleton, and the two globals the collision call uses.
extern const TQuaternion lbl_8012EEC0 __asm__("lbl_8012EEC0");
extern const TINT lbl_80198068 __asm__("lbl_80198068");

TDEFINE_CLASS(AProjectileCrockerSpawnGrunt, AProjectile, 0x10000, 16);

AProjectileCrockerSpawnGrunt::AProjectileCrockerSpawnGrunt()
    : AProjectile(0x1B)
{
}

AProjectileCrockerSpawnGrunt::~AProjectileCrockerSpawnGrunt()
{
}

void AProjectileCrockerSpawnGrunt::Unk05(const TVector4 &a_rUnk10, const TVector4 &a_rUnk20)
{
    m_vUnk10 = a_rUnk10;
    m_vUnk20 = a_rUnk20;
    m_iUnk30 = 1;
    Unk7F16C540();

    {
        TUnk7F05EF50 *pManager = lbl_801958A0;
        TString8 sName("fx_crockerspawngrenade");
        m_pUnk90 = pManager->Unk7F05F25C(sName);
    }
    m_pUnk90->Unk7F05C010(1);
    m_pUnk90->Unk7F05CBEC();
    m_pUnk90->Unk7F05BEC0(a_rUnk10);
    m_pUnk90->Unk7F05BBDC(TMatrix44::IDENTITY);

    {
        TUnk7F05EF50 *pManager = lbl_801958A0;
        TString8 sName("fx_crockerspawngrenadeglow");
        m_pUnk94 = pManager->Unk7F05F25C(sName);
    }
    m_pUnk94->Unk7F05C010(1);
    m_pUnk94->Unk7F05C808();
    m_pUnk94->Unk7F05BEC0(a_rUnk10);
    m_pUnk94->Unk7F05BBDC(TMatrix44::IDENTITY);
    m_pUnk94->m_uiUnk14 |= 0x10;
}

void AProjectileCrockerSpawnGrunt::Unk03(TFLOAT a_fDeltaTime)
{
    AProjectileCrockerSpawnGrunt *pThis = this;
    TVector4 vPredict;
    TUnk7F1ACC00 *pPlanner = &pThis->m_oUnk50;
    pPlanner->Unk7F1ACF14(a_fDeltaTime);
    pPlanner->Unk7F1ACF3C(vPredict, 0.0f);

    if (!(pPlanner->m_fUnk30 <= pPlanner->m_fUnk34)) {
        TINT iMode = 1;
        if (pThis->m_pUnk40 && pThis->m_pUnk40->m_iUnk410 == 0)
            iMode = 2;
        TUnk80195AE0::ms_pSingleton->Unk7F0C4380(iMode, vPredict, lbl_8012EEC0, 1, 1, 0, 1, 0, 1);
    } else {
        TVector4 vDirection = vPredict - pThis->m_vUnk10;
        vDirection.Normalise();
        TFLOAT fDistance = TVector4::Distance(pThis->m_vUnk10, vPredict);

        TUnk7F1708AC aUnk[0x100];
        (void)aUnk;
        TINT iResult = 0;
        TINT iUnk8 = -0x93;
        TINT iUnkC = lbl_80198068;
        TUnk7F068444 *pRayHit = TUnk801958E8::ms_pSingleton->Unk7F063540(
            pThis->m_vUnk10, vDirection, fDistance, (void *)&iResult,
            pThis->m_pUnk40->m_pUnk30, TNULL, 0, iUnk8, iUnkC);
        if (pRayHit) {
            TINT iMode = 1;
            if (pThis->m_pUnk40 && pThis->m_pUnk40->m_iUnk410 == 0)
                iMode = 2;

            TUnk7F063540Result *pResult = (TUnk7F063540Result *)pRayHit;
            if (!pResult->GetClass()->IsA(&ANTWorldEntity::ms_oClass))
                TUnk80195AE0::ms_pSingleton->Unk7F0C4380(iMode, vPredict, lbl_8012EEC0, 1, 1, 0, 1, 0, 1);

            TVector4 vOffset;
            vOffset.Multiply(vDirection, fDistance);
            TVector4 vTarget(pThis->m_vUnk10.x + vOffset.x, vPredict.y + vOffset.y,
                             vPredict.z + vOffset.z, pThis->m_vUnk10.w);
            (void)vTarget;

            TVector4 vNeg(vDirection.x, vDirection.y, vDirection.z, vDirection.w);
            vNeg.x = -vNeg.x;
            vNeg.y = -vNeg.y;
            vNeg.z = -vNeg.z;
            (void)vNeg;
        } else {
            pThis->m_pUnk90->Unk7F05BEC0(pThis->m_vUnk10);
            pThis->m_pUnk94->Unk7F05BEC0(pThis->m_vUnk10);
            pThis->m_vUnk10 = vPredict;
        }
    }
    pThis->Unk06();
}

void AProjectileCrockerSpawnGrunt::Unk04()
{
    if (m_pUnk94)
        m_pUnk94->Unk7F05D8B4();
}

void AProjectileCrockerSpawnGrunt::Unk06()
{
    if (m_pUnk90) {
        AModelInstance *pOld = m_pUnk90.Get();
        m_pUnk90 = TNULL;
        lbl_801958A0->Unk7F05F410(pOld);
    }
    if (m_pUnk94) {
        AModelInstance *pOld = m_pUnk94.Get();
        m_pUnk94 = TNULL;
        lbl_801958A0->Unk7F05F410(pOld);
    }
    AProjectile::Unk06();
}

void AProjectileCrockerSpawnGrunt::Unk07()
{
    Unk06();
}

void AProjectileCrockerSpawnGrunt::Unk7F170C28(const TVector4 &a_rUnk)
{
    TVector4 vParams(0.0f, 9.8f, 0.0f, 1.0f);
    m_oUnk50.Unk7F1ACD90(vParams, m_vUnk10, a_rUnk, m_vUnk10.y - 1.0f);
}
