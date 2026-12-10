// Unit 0x7F1F1AF4-0x7F1F1F3C: TUnk7F1F1AF4, AShieldBob's large
// shield-impact effect (include/game/TUnk7F1F1AF4.h). Its .rodata
// (0x8009E250-0x8009E318) has its own "bad_alloc", ending with the vtable.

#include <new>
// Unused here: AShieldVlad.h's stripped inline writes the empty string
// after "bad_alloc", TRenderName.h the "[ERROR] ..." message and
// TTextureFactory.h the two TTexture...HAL names, as in the original.
#include "game/AShieldVlad.h"
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "game/AParticle.h"
#include "game/TUnk7F1ED53C.h"
#include "game/TUnk7F1F1AF4.h"
#include "game/AAnimationBreakpointParticles.h"

TUnk7F1F1AF4::TUnk7F1F1AF4()
    : TUnk7F1ED53C(TString8("fx_sbshieldimpact", TNULL), 1.0f)
{
    m_pUnk40 = TNULL;
    m_iUnk48 = 0;
    // The 15 records the particle effect's particles point into.
    m_pUnk44 = new TUnk7F1F1AF4Record[15];
}

TUnk7F1F1AF4::~TUnk7F1F1AF4()
{
    if (m_pUnk40 != TNULL) {
        TNodeList<AParticle> *pList = &m_pUnk40->m_oParticleList;
        TNodeList<AParticle>::Iterator it;
        for (it = pList->Begin(); it != pList->End(); it++)
            it->m_iUnk6C = 0;
    }
    if (m_pUnk44) {
        delete[] m_pUnk44;
        m_pUnk44 = TNULL;
    }
}

void TUnk7F1F1AF4::Unk7F1ED9E0(const TVector4 &a_rPosition, TVector4 *a_pUnk, void *a_pUnk2)
{
    TUnk7F1ED53C::Unk7F1ED9E0(a_rPosition, a_pUnk, a_pUnk2);
    m_iUnk48 = 1;
    TVector4 vDir = *a_pUnk;
    vDir.Substract(a_rPosition);
    vDir.Normalise();
    vDir.w = 1.0f;
    TVector4 vPos = a_rPosition + vDir * lbl_80198388;
    AParticleSystemGeneric *pEffect = TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_8019724C, vPos, vDir, 1);
    if (pEffect != TNULL) {
        m_pUnk40 = pEffect->GetEmitter(lbl_8019724C);
        m_pUnk40->Unk7F233DBC(0xF);
        TNodeList<AParticle> *pList = &m_pUnk40->m_oParticleList;
        TINT j = 0;
        TNodeList<AParticle>::Iterator it;
        for (it = pList->Begin(); it != pList->End(); it++, j++)
            it->m_iUnk6C = j * sizeof(TUnk7F1F1AF4Record) + (TINT)m_pUnk44;
        m_pUnk40->Unk7F233FCC();
    }
}

void TUnk7F1F1AF4::Unk7F1EDCD8(TFLOAT a_fDeltaTime)
{
    TUnk7F1ED53C::Unk7F1EDCD8(a_fDeltaTime);
    if (m_pUnk40 != TNULL) {
        AParticleSystemGeneric *pEffect = m_pUnk40->m_pUnkC->m_pUnk0;
        if (m_iUnk48 == 0 && pEffect->m_pEmitter->Unk7F233E20() == 0) {
            TNodeList<AParticle> *pList = &m_pUnk40->m_oParticleList;
            TNodeList<AParticle>::Iterator it;
            for (it = pList->Begin(); it != pList->End(); it++)
                it->m_iUnk6C = 0;
            pEffect->Unk7F22CF78();
            m_pUnk40 = TNULL;
        } else {
            TNodeList<AParticle> *pList = &m_pUnk40->m_oParticleList;
            TINT j = 0;
            TNodeList<AParticle>::Iterator it;
            for (it = pList->Begin(); it != pList->End(); it++, j++)
                it->m_iUnk6C = j * sizeof(TUnk7F1F1AF4Record) + (TINT)m_pUnk44;
            m_pUnk40->Unk7F233FCC();
        }
    }
    m_iUnk48 = 0;
}
