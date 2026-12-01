// Unit 0x7F186D10-0x7F1875A8 (was game/Unk7F186D10.cpp): the
// AProjectilePocketPoofer projectile (include/game/AProjectilePocketPoofer.h).

#include <new>
// The original's .rodata has TTextureFactory's strings after "bad_alloc",
// before this unit's floats and vtable.
#include "toshi/TTextureFactory.h"
#include "game/AProjectilePocketPoofer.h"
#include "game/APlayerEntity.h"
#include "game/AWeaponFlareGunImpl.h"
#include "game/TUnk8019599C.h"
#include "game/TUnk80195C40.h"

// Pooled names (a TPString8Initialiser table fills them in).
extern TPString8 lbl_801971AC;
extern TPString8 lbl_801971B0;
extern TPString8 lbl_801971B4;
extern TPString8 lbl_80197254;

extern void *lbl_801958E8 __asm__("lbl_801958E8");
extern TINT lbl_80198068 __asm__("lbl_80198068");

// Searches the world for an entity; the arguments are a source vector, a
// direction, a nearest-distance output and a class filter. Its unit is still
// the original's code, so it keeps its address's name.
void *Unk7F0640D8(void *a_pUnk0, const TVector4 &a_rUnk1, const TVector4 &a_rUnk2,
                  TFLOAT *a_pfUnk3, const TVector4 &a_rUnk4, void **a_ppUnk6,
                  TINT a_iUnk7, void *a_pUnk8, TINT a_iStack9, TINT a_iStackA,
                  TINT a_iStackB, TFLOAT a_f0, TFLOAT a_f1) __asm__("fn_7F0640D8");

TDEFINE_CLASS(AProjectilePocketPoofer, AProjectile, 0x10000, 16);

AProjectilePocketPoofer::AProjectilePocketPoofer()
    : AProjectile(6)
{
    m_fUnk40 = 0.0f;
    m_pUnk44 = TNULL;
    m_pUnk48 = TNULL;
    m_pUnk4C = TNULL;
    m_pUnk50 = TNULL;
    m_iUnk54 = 0;
}

AProjectilePocketPoofer::~AProjectilePocketPoofer() {}

void AProjectilePocketPoofer::Unk05(const TVector4 &a_rUnk10, const TVector4 &a_rUnk20)
{
    m_vUnk10 = a_rUnk10;
    m_vUnk20 = a_rUnk20;
    m_iUnk30 = 1;
    Unk7F16C540();

    m_fUnk40 = 0.0f;
}

void AProjectilePocketPoofer::Unk7F186EC4(TUnk7F16D5C4 *a_pOwner, TINT a_iType)
{
    m_pUnk44 = a_pOwner;
    m_iUnk54 = a_iType;
    if (a_iType != 0)
        m_vUnk20.Multiply(2.0f);

    TVector4 oDirection(m_vUnk20);
    oDirection.Normalise();
    m_pUnk4C = (AParticleSystemGeneric *)TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(
        lbl_80197254, m_vUnk10, oDirection, TTRUE);
    m_pUnk48 = (AParticleSystemGeneric *)TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(
        lbl_801971B0, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
    if (m_pUnk48) {
        AParticleEmitter *pObj = ((AParticleSystemGeneric *)m_pUnk48)->Unk7F22CE88(lbl_801971B0);
        TINT iType = TUnk80195C40::ms_pSingleton->Unk7F196290(TUnk80195C40::Unk7F196500(0xC), 0xC);
        AParticle *pParticle = (AParticle *)pObj->Unk7F233D80();
        if ((m_pUnk50 = pParticle) != TNULL) {
            TFLOAT fUnk5C;
            if (a_iType != 0) {
                if (iType == 2)
                    fUnk5C = 2.0f;
                else
                    fUnk5C = 1.2f;
            } else {
                fUnk5C = 0.8f;
            }
            pParticle->m_fUnk5C = fUnk5C;
            m_pUnk50->m_vUnk10 = m_vUnk10;
        }
    }
}

void AProjectilePocketPoofer::Unk06()
{
    if (m_iUnk30 == 0)
        return;

    TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(
        lbl_801971B4, m_vUnk10, TVector4::VEC_NEGY, TTRUE);
    TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(
        lbl_801971AC, m_vUnk10, TVector4::VEC_NEGY, TTRUE);
    if (m_pUnk4C) {
        m_pUnk4C->Unk7F22CF48(0, 1);
        m_pUnk4C = TNULL;
    }
    if (m_pUnk50) {
        m_pUnk50->Reset();
        m_pUnk50 = TNULL;
    }
    if (m_pUnk48) {
        m_pUnk48->Unk7F22CF78();
        m_pUnk48 = TNULL;
    }
    m_pUnk44 = TNULL;
    AProjectile::Unk06();
}

void AProjectilePocketPoofer::Unk07()
{
    Unk06();
}

void AProjectilePocketPoofer::Unk03(TFLOAT a_fDeltaTime)
{
    TVector4 vPrev;
    TFLOAT fMag;

    if (m_fUnk40 > 1.0f) {
        Unk06();
        return;
    }
    m_fUnk40 = m_fUnk40 + a_fDeltaTime / TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk74;
    if (m_fUnk40 > 1.0f) {
        Unk06();
        return;
    }

    vPrev = m_vUnk10;
    AProjectile::Unk03(a_fDeltaTime);

    if (m_pUnk4C)
        m_pUnk4C->m_vUnk10 = m_vUnk10;
    if (m_pUnk50)
        m_pUnk50->m_vUnk10 = m_vUnk10;

    TVector4 vDelta = m_vUnk10 - vPrev;
    TVector4 oCopy = vDelta;
    fMag = oCopy.NormaliseMag();
    TINT iType = TUnk80195C40::ms_pSingleton->Unk7F196290(TUnk80195C40::Unk7F196500(0xC), 0xC);
    TINT iParam = 0;
    if (iType == 2)
        iParam = !(m_iUnk54 ^ 1);
    TINT iStack8 = iParam != 0 ? 0xD1 : 0xC1;

    void *pUnk;
    ANTWorldEntity *pEntity = (ANTWorldEntity *)Unk7F0640D8(
        lbl_801958E8, vPrev, oCopy, &fMag, vDelta, &pUnk, 0,
        m_pUnk44->m_pUnk20, iStack8, 0x20, lbl_80198068, 0.1f, 0.0f);
    if (pEntity) {
        TINT iValue = pEntity->m_iUnk3C;
        if ((TUINT32)(iValue - 1) <= 1U) {
            TObject *pObject = pEntity->m_pUnk34;
            // The entity whose TObject part (at 0x18) the hit holds. The
            // original has no null test, which a static_cast would add.
            ANTWorldEntity *pTarget = (ANTWorldEntity *)((char *)pObject - 0x18);
            if (!pTarget->GetClass()->IsA(&APlayerEntity::ms_oClass)) {
                TVector4 vSum = vPrev + (vPrev * fMag);
                TINT iFlag;
                if (iType == 2 && m_iUnk54 == 1)
                    iFlag = 0x10;
                else if ((iType == 1 && m_iUnk54 == 1) || iType == 2)
                    iFlag = 0xF;
                else
                    iFlag = 0xE;
                pTarget->Unk7F084650(static_cast<TObject *>(this), iFlag, &vSum);
            }
        }
    }

    Unk06();
}
