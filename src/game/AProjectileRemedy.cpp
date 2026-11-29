// Unit 0x7F1891C8-0x7F1896A4 (was game/Unk7F1891C8.cpp): AProjectileRemedy
// (include/game/AProjectileRemedy.h).

#include <new>
// The original's .rodata has TTextureFactory's strings after "bad_alloc",
// before this unit's floats and vtable.
#include "toshi/TTextureFactory.h"
#include "game/AProjectileRemedy.h"

// Pooled names (a TPString8Initialiser table fills them in).
extern TPString8 lbl_801971DC;

TDEFINE_CLASS(AProjectileRemedy, AProjectile, 0x10000, 16);

AProjectileRemedy::AProjectileRemedy()
    : AProjectile((void *)1)
{
    m_pUnk44 = TNULL;
    m_pUnk4C = TNULL;
}

AProjectileRemedy::~AProjectileRemedy() {}

void AProjectileRemedy::Unk05(const TVector4 &a_rUnk10, const TVector4 &a_rUnk20)
{
    m_vUnk10 = a_rUnk10;
    m_vUnk20 = a_rUnk20;
    m_iUnk30 = 1;
    Unk7F16C540();

    m_fUnk40 = 1.0f;

    TVector4 oDirection(a_rUnk20);
    oDirection.Normalise();
    m_pUnk44 = (TUnk7F22CE90 *)TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(
        lbl_801971DC, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
    if (m_pUnk44) {
        TUnk7F22CE88Obj *pObj = ((TUnk7F22CE88Obj *)m_pUnk44)->Unk7F22CE88Ex(lbl_801971DC);
        m_pUnk4C = (AParticle *)pObj->Unk7F233D80();
        if (m_pUnk4C) {
            m_pUnk4C->m_vUnk10 = a_rUnk10;
            m_pUnk4C->m_uiColour = 0xFFFFFFFF;
        }
    }
}

void AProjectileRemedy::Unk06()
{
    if (m_iUnk30 == 0)
        return;

    if (m_pUnk4C) {
        m_pUnk4C->Reset();
        m_pUnk4C = TNULL;
    }
    if (m_pUnk44) {
        m_pUnk44->Unk7F22CF78();
        m_pUnk44 = TNULL;
    }
    AProjectile::Unk06();
}

void AProjectileRemedy::Unk07()
{
    Unk06();
}

void AProjectileRemedy::Unk03(TFLOAT a_fDeltaTime)
{
    if (m_iUnk30 == 0)
        return;

    m_fUnk40 -= a_fDeltaTime;
    if (m_fUnk40 > 0.0f)
        goto update;

    Unk06();
    return;

update:
    m_vUnk20.y += a_fDeltaTime * 4.0f;
    AProjectile::Unk03(a_fDeltaTime);

    if (m_pUnk4C) {
        m_pUnk4C->m_vUnk10 = m_vUnk10;
        if (!(m_fUnk40 >= 0.5f)) {
            TINT iMask = 0xFFFFFF00;
            m_pUnk4C->m_uiColour = (TINT)((m_fUnk40 + m_fUnk40) * 255.0f) | iMask;
        }
    }
}
