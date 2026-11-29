// Unit 0x7F180A14-0x7F18146C: AProjectileFlareFalling
// (include/game/AProjectileFlareFalling.h).

#include <new>
// The original's .rodata has TTextureFactory's strings after "bad_alloc",
// before this unit's floats and vtable.
#include "toshi/TTextureFactory.h"
#include "toshi/TMath.h"
#include "game/AProjectileFlareFalling.h"
#include "game/AEnemy.h"
#include "game/ARandom.h"
#include "game/APropIgnitableBreakable.h"
#include "game/APropInteractable.h"
#include "game/TUnk801959A0.h"

// Pooled names (a TPString8Initialiser table fills them in) and the object
// the collision query takes.
extern TPString8 lbl_80196F94;
extern void *lbl_801958E8;

// A collision query in game/Unk7F063D0C.cpp (its unit is still the original's
// code, so the function keeps its address's name).
void *Unk7F063D0C(void *a_pUnk, TVector4 *a_pOld, TVector4 *a_pDirection, TFLOAT *a_pMagnitude,
                  TINT a_iUnk, void *a_pCallback, TINT a_iFlags1, TINT a_iFlags2,
                  TINT a_iUnk9)
    __asm__("fn_7F063D0C");

TDEFINE_CLASS(AProjectileFlareFalling, AProjectile, 0x10000, 16);

AProjectileFlareFalling::AProjectileFlareFalling()
    : AProjectile(0xC), m_iUnk40(0), m_pUnk44(TNULL), m_pUnk48(TNULL),
      m_oUnk4C(), m_oUnk5C(this, 0xFFD3FCFF, 3.0f), m_iUnk6C(0)
{
}

AProjectileFlareFalling::~AProjectileFlareFalling() {}

void AProjectileFlareFalling::Unk05(const TVector4 &a_rUnk10, const TVector4 &a_rUnk20)
{
    m_vUnk10 = a_rUnk10;
    m_vUnk20 = a_rUnk20;
    m_iUnk30 = 1;
    Unk7F16C540();

    m_fUnk58 = 4.0f;
    m_pUnk48 = (TUnk7F22CE90 *)TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(
        lbl_80196F94, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
    if (m_pUnk48) {
        TUnk7F22CE88Obj *pObj = ((TUnk7F22CE88Obj *)m_pUnk48)->Unk7F22CE88Ex(lbl_80196F94);
        m_pUnk44 = (AParticle *)pObj->Unk7F233D80();
        if (m_pUnk44) {
            m_pUnk44->m_vUnk10 = a_rUnk10;
            m_pUnk44->m_fUnk5C = 1.5625f;
        }
    }
    m_oUnk5C.Unk7F1E1740();
}

void AProjectileFlareFalling::Unk7F18105C(TFLOAT a_fUnk)
{
    TVector4 oBox(m_vUnk10);
    TUINT32 uiCount;
    TUnk7F075B94Result *apFound = TUnk801959A0::ms_pSingleton->Unk7F075B94(
        &oBox, &uiCount, TNULL, 0, 500, 0, a_fUnk);
    TClass *pIgnitableClass = &APropIgnitableBreakable::ms_oClass;
    TClass *pInteractableClass = &APropInteractable::ms_oClass;
    TClass *pEnemyClass = &AEnemy::ms_oClass;

    TUINT32 i = 0;
    TUINT32 iByte = 0;
    while (i < uiCount) {
        ANTWorldEntity *pEntity = apFound[iByte >> 3].m_pEntity;
        if (pEntity->GetClass()->IsA(pIgnitableClass) ||
            pEntity->GetClass()->IsA(pInteractableClass)) {
            pEntity->Unk7F084650(static_cast<TObject *>(this), 7, &oBox);
        } else if (pEntity->GetClass()->IsA(pEnemyClass)) {
            // The search result points at the ANTCharEntity part of the enemy,
            // whose AEnemy owner sits 0x10 before it. A reference cast avoids
            // the null check a pointer downcast would add here.
            AEnemy *pEnemy = &static_cast<AEnemy &>(*pEntity);
            ANTCharEntity *pChar = static_cast<ANTCharEntity *>(pEntity);
            if (pEnemy->Unk7F0BE9C8() != 0 || pChar->Unk7F08466C() != 0 ||
                pChar->Unk7F084664() != 0 || pChar->Unk7F0803B8() != TNULL) {
                pEntity->Unk7F084650(static_cast<TObject *>(this), 7, &oBox);
            }
        }
        i++;
        iByte += 8;
    }
}

void AProjectileFlareFalling::Unk03(TFLOAT a_fDeltaTime)
{
    if (m_iUnk30 == 0)
        return;

    m_fUnk58 -= a_fDeltaTime;
    if (m_fUnk58 <= 0.0f) {
        Unk07();
        return;
    }

    if (m_pUnk44) {
        TFLOAT fAlpha = Unk08();
        TINT iMask = 0xFFFFFF00;
        m_pUnk44->m_uiColour = (TINT)(fAlpha * 255.0f) | iMask;
    }

    if (m_iUnk6C != 0 && m_pUnk44) {
        TRandom *pRandom = &ARandom::GetSingleton()->m_oRandom;
        TFLOAT fMin = 0.75f;
        TFLOAT fMax = 1.25f;
        m_pUnk44->m_fUnk5C = (fMin + (fMax - fMin) * pRandom->GetFloat()) *
                             0.25f * m_fUnk58 * 1.5625f;
    }

    m_fUnk34 += a_fDeltaTime * 4.0f;
    m_iUnk6C ^= 1;

    TVector4 vDirection = m_vUnk20 * -4.0f;
    TVector4 vOffset = vDirection * a_fDeltaTime;
    m_vUnk20.Add(vOffset);

    TVector4 vOld(m_vUnk10);
    AProjectile::Unk03(a_fDeltaTime);

    TVector4 vDelta = m_vUnk10 - vOld;
    TFLOAT fMagnitude = vDelta.Magnitude();
    vDelta.Multiply(1.0f / fMagnitude);

    if (Unk7F063D0C(lbl_801958E8, &vOld, &vDelta, &fMagnitude, 0, TNULL, 8, 0x41, 0x27) != TNULL) {
        m_vUnk20 = TVector4::VEC_ZERO;
        m_vUnk10 = TVector4::VEC_ZERO;
        Unk07();
        return;
    }

    if (m_pUnk44) {
        m_pUnk44->m_vUnk10 = m_vUnk10;
    }
    m_oUnk5C.Unk7F1E18F0();
    Unk7F18105C(5.0f);
}

void AProjectileFlareFalling::Unk06()
{
    AProjectile::Unk06();

    if (m_pUnk44) {
        m_pUnk44->Reset();
        m_pUnk44 = TNULL;
    }
    if (m_pUnk48) {
        m_pUnk48->Unk7F22CF78();
        m_pUnk48 = TNULL;
    }
    m_oUnk5C.Unk7F1E187C();
    m_iUnk40 = 0;
}

void AProjectileFlareFalling::Unk07()
{
    Unk06();
}

TFLOAT AProjectileFlareFalling::Unk08()
{
    if (m_pUnk44 != TNULL)
        return m_pUnk44->m_fUnk5C;
    return 0.0f;
}

TFLOAT AProjectileFlareFalling::Unk09()
{
    TFLOAT fMin = 1.0f;
    TFLOAT fValue = (m_fUnk58 + m_fUnk58) * 0.25f;
    return TMath::Min(fMin, fValue);
}
