// Unit 0x7F17F2C4-0x7F17F9E4 (was game/Unk7F17F2C4.cpp): AProjectileDrip
// (include/game/AProjectileDrip.h).

#include <new>
// The original's .rodata has TTextureFactory's strings after "bad_alloc",
// before this unit's floats and vtable.
#include "toshi/TTextureFactory.h"
#include "game/ASoundManager.h"
#include "game/TUnk801958E8.h"
#include "game/TUnk80195D60.h"
#include "game/AProjectileDrip.h"

TDEFINE_CLASS(AProjectileDrip, AProjectile, 0x10000, 16);

AProjectileDrip::AProjectileDrip()
    : AProjectile(3)
{
    m_iUnk40 = 0;
    m_pUnk44 = TNULL;
}

AProjectileDrip::~AProjectileDrip() {}

void AProjectileDrip::Unk05(const TVector4 &a_rUnk10, const TVector4 &a_rUnk20)
{
    m_vUnk10 = a_rUnk10;
    m_vUnk20 = a_rUnk20;
    m_iUnk30 = 1;
    Unk7F16C540();
}

void AProjectileDrip::Unk7F17F828(TINT a_iUnk, AParticle *a_pUnk, TFLOAT a_fUnk1, TFLOAT a_fUnk2, TINT a_iUnk2)
{
    m_iUnk40 = a_iUnk;
    m_fUnk48 = a_fUnk1;
    m_fUnk4C = a_fUnk2;
    m_iUnk50 = a_iUnk2;
    m_pUnk44 = a_pUnk;
    a_pUnk->m_vUnk10 = m_vUnk10;
}

void AProjectileDrip::Unk06()
{
    if (m_iUnk30 == 0)
        return;

    if (m_pUnk44) {
        m_pUnk44->Reset();
        m_pUnk44 = TNULL;
        m_iUnk40 = 0;
    }
    AProjectile::Unk06();
}

void AProjectileDrip::Unk07()
{
    Unk06();
}

void AProjectileDrip::Unk03(TFLOAT a_fDeltaTime)
{
    if (m_pUnk44 == TNULL) {
        Unk06();
        return;
    }

    TFLOAT fOldY = m_vUnk20.y;
    m_vUnk20.y = m_fUnk48 * a_fDeltaTime + fOldY;

    TVector4 vTmp;
    vTmp.Multiply(m_vUnk20, -m_fUnk4C);
    TVector4 vDirection(vTmp);
    vDirection.Multiply(vTmp, a_fDeltaTime);
    m_vUnk20 = m_vUnk20 + vDirection;

    TVector4 vStart(m_vUnk10);
    AProjectile::Unk03(a_fDeltaTime);

    m_pUnk44->m_vUnk10 = m_vUnk10;
    vDirection.Normalise();
    TFLOAT fDistance = TVector4::Distance(vStart, m_vUnk10);

    TUnk7F0649List oList;
    TUnk7F0649Hit aHits[256];
    oList.m_pUnk0 = TNULL;
    for (TINT i = 0; i < 256; ++i) {
        aHits[i].m_iUnk0 = 0;
        aHits[i].m_iUnk4 = -1;
        aHits[i].m_iUnk8 = -1;
        aHits[i].m_fUnkC = -1.0f;
        aHits[i].m_iUnk10 = 0;
    }

    if (TUnk801958E8::ms_pSingleton->Unk7F063540(vStart, vDirection, fDistance, aHits, (void *)m_iUnk40, TNULL, TNULL, -0xB1, 0x27)) {
        TUnk7F0649Iterator oCur;
        TUnk7F0649Iterator oEnd;
        ASoundManager::ms_pSingleton->Unk7F03CE84(100, m_vUnk10.AsVector3(), -1.0f);
        oEnd.m_iUnk0 = 0;
        oEnd.m_pUnk4 = TNULL;
        Unk7F0649E0(&oCur, &oList);
        oEnd = oCur;

        for (;;) {
            Unk7F0649F4(&oCur, &oList);
            if (oEnd.m_iUnk0 == oCur.m_iUnk0 && oEnd.m_pUnk4 == oCur.m_pUnk4)
                break;

            TUnk7F0649Node *pNode = &((TUnk7F0649Node *)oCur.m_pUnk4)[oCur.m_iUnk0];
            TVector4 vNormal;
            if (pNode->m_oHit.m_iUnk10 != 0 ||
                ((vNormal = Unk7F067D3C(&pNode->m_oHit)),
                 fabs(vNormal.Unk7F299154(TVector4::VEC_NEGY)) >= 0.75f)) {
                TVector4 vScaled;
                vScaled.Multiply(vDirection, fDistance);
                TUnk80195D60::ms_pSingleton->Unk7F1E1590(vStart + vScaled, vNormal, m_iUnk50, 2.0f * m_pUnk44->m_fUnk5C);
                Unk06();
                return;
            }
            ++oEnd.m_iUnk0;
        }
    }

    Unk06();
}
