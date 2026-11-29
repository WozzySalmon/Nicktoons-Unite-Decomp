// Unit 0x7F1771B4-0x7F17845C (was game/Unk7F1771B4.cpp): AProjectileAirBlast
// (include/game/AProjectileAirBlast.h).

#include <new>
// The original's .rodata has TTextureFactory's strings after "bad_alloc",
// before this unit's strings and floats.
#include "toshi/TTextureFactory.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TMemory.h"
#include "toshi/TRef.h"
#include "toshi/TString8.h"
#include "game/ATimmyWeapon.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/TUnk801958E8.h"
#include "game/TUnk8019599C.h"
#include "game/AProjectileAirBlast.h"

// Pooled names filled in by a TPString8Initialiser table.
extern TPString8 lbl_801970C4;
extern TPString8 lbl_80196E60;
extern TPString8 lbl_80196E30;
extern TPString8 lbl_80196E34;

extern T2GlobalAllocator lbl_80197624;
extern TINT lbl_80198068 __asm__("lbl_80198068");

static TUnk80195678 *s_pUnk __asm__("lbl_80195678");

// The OPCODE cone trace. The arguments are the start, direction, a pointer
// the hit is returned through, a class filter and the remaining search
// parameters; the unit that owns it is still the original's code.
ANTWorldEntity *Unk7F064424(TUnk801958E8 *a_pWorld, const TVector4 &a_rStart,
                            const TVector4 &a_rDirection, void **a_ppUnk,
                            TINT a_iFilter, TINT a_iUnk1, TINT a_iUnk2,
                            TINT a_iUnk3, TINT a_iUnk4) __asm__("fn_7F064424");

TDEFINE_CLASS(AProjectileAirBlast, AProjectile, 0x10000, 16);

AProjectileAirBlast::AProjectileAirBlast()
    : AProjectile(8)
{
    TUnk80195678 *pUnk = s_pUnk;
    m_iUnk48 = 0;
    m_fUnk54 = -1.0f;
    void *pFound = pUnk->Unk7F021938(&lbl_801970C4);
    if (pFound == TNULL) {
        m_pUnk40 = (AAnimatableObject *)pUnk->Unk7F021524("jimmy_wpncone", 0, 0);
    } else {
        m_pUnk40 = (AAnimatableObject *)pUnk->Unk7F02149C(pFound, 0, 0);
    }

    {
        TRef<AModelInstance> oModel(m_pUnk40->GetModelRef());
        oModel->Unk7F05D2F0(TVector4(0.0f, 0.0f, 0.0f, 6.5f));
    }
    m_pUnk40->Unk7F021188(0);
    {
        TRef<AModelInstance> oModel(m_pUnk40->GetModelRef());
        oModel->Unk7F05CBEC();
    }
    {
        TRef<AModelInstance> oModel(m_pUnk40->GetModelRef());
        oModel->Unk7F05CD80(0);
    }
    {
        TRef<AModelInstance> oModel(m_pUnk40->GetModelRef());
        AModelInstance *pModel = oModel;
        TString8 strBone("clocator");
        m_iUnk50 = pModel->Unk7F05C1C0(strBone);
    }
    Unk7F1781D8();
}

AProjectileAirBlast::~AProjectileAirBlast()
{
    if (m_pUnk40) {
        {
            TRef<ANamedAnimationSet> oSet;
            oSet = m_pUnk40->m_oUnk18.m_pNamedAnimationSet;
            oSet->Unk7F023B6C(m_pUnk44);
        }
        s_pUnk->Unk7F0218E8(m_pUnk40);
    }
    if (m_pUnk44)
        delete m_pUnk44;
}

void AProjectileAirBlast::Unk7F1781D8()
{
    ANamedAnimationSet *pSet;
    {
        TRef<ANamedAnimationSet> oRef(m_pUnk40->m_oUnk18.m_pNamedAnimationSet);
        pSet = oRef.Get();
    }

    m_pUnk44 = new TUnk7F022F6C(&lbl_80197624);

    TUnk7F023748 oVec;
    oVec.Initialise();
    oVec.m_iUnk10 = 0;
    {
        TRef<AModelInstance> oModel(m_pUnk40->GetModelRef());
        m_pUnk44->Unk7F02322C(&lbl_80196E60, oModel->Unk7F05BBAC(), oVec);
    }
    pSet->Unk7F023B34(m_pUnk44);
}

void AProjectileAirBlast::Unk7F1776BC(ANTWorldEntity *a_pEntity, TINT a_iUnk2, const TMatrix44 &a_rcTransform)
{
    m_pUnk4C = a_pEntity;
    m_iUnk48 = a_iUnk2;
    m_vUnk10 = a_rcTransform.GetTranslation();

    {
        TRef<AModelInstance> oModel(m_pUnk40->GetModelRef());
        oModel->Unk7F05BBDC(a_rcTransform);
    }
    {
        TRef<AModelInstance> oModel(m_pUnk40->GetModelRef());
        oModel->Unk7F05C5A0(1.0f);
    }
    m_pUnk40->Unk7F021188(1);
    m_pUnk40->PlayAnimation(lbl_80196E60);

    TFLOAT fTime = m_pUnk40->Unk7F024674();
    m_fUnk54 = fTime;
    m_fUnk58 = fTime;
    if (m_iUnk48 != 0) {
        m_fUnk5C = TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk34;
        TVector4 vDirection;
        vDirection.Multiply(a_rcTransform.AsBasisVector4(BASISVECTOR_FORWARD),
                            -TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk38);
        m_vUnk20 = vDirection;
    } else {
        m_fUnk5C = 1.0f;
    }

    {
        TRef<AModelInstance> oModel(m_pUnk40->GetModelRef());
        TVector4 vColour(m_fUnk5C, m_fUnk5C, m_fUnk5C, 1.0f);
        oModel->m_vUnk20 = vColour;
    }
    {
        TRef<AModelInstance> oModel(m_pUnk40->GetModelRef());
        TMatrix44 oMatrix;
        oModel->Unk7F05C25C(m_iUnk50, oMatrix);
        m_vUnk20.Set(oMatrix.GetTranslation().x - m_vUnk10.x,
                     oMatrix.GetTranslation().z - m_vUnk10.z,
                     -(oMatrix.GetTranslation().y - m_vUnk10.y),
                     oMatrix.GetTranslation().w);
    }
}

void AProjectileAirBlast::Unk03(TFLOAT a_fDeltaTime)
{
    AProjectile::Unk03(a_fDeltaTime);

    if (m_iUnk48 != 0) {
        TRef<AModelInstance> oModel(m_pUnk40->GetModelRef());
        oModel->Unk7F05BEC0(m_vUnk10);
    }
    m_pUnk40->Unk7F0206E8(a_fDeltaTime);

    if (m_pUnk40->m_oUnk18.Unk7F024BC8() == 0) {
        Unk06();
        return;
    }

    TFLOAT fRemaining = m_fUnk58 - (m_iUnk48 != 0 ? TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk30
                                                  : TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk2C);
    m_fUnk54 -= a_fDeltaTime;
    if (fRemaining >= m_fUnk54) {
        TRef<AModelInstance> oModel(m_pUnk40->GetModelRef());
        TMatrix44 oMatrix;
        oModel->Unk7F05C25C(m_iUnk50, oMatrix);
        TVector4 vStart = oMatrix.GetTranslation();
        TVector4 vDirection(-oMatrix.m_f11, -oMatrix.m_f12, -oMatrix.m_f13, oMatrix.m_f14);
        TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(
            m_iUnk48 != 0 ? lbl_80196E34 : lbl_80196E30, vStart, vDirection, TTRUE);
    }

    TFLOAT fDuration = m_fUnk58 - TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk28;
    if (fDuration >= m_fUnk54) {
        TRef<AModelInstance> oModel(m_pUnk40->GetModelRef());
        oModel->Unk7F05C5A0(m_fUnk54 / fDuration);
    }

    TVector4 vNeg;
    {
        TRef<AModelInstance> oModel(m_pUnk40->GetModelRef());
        oModel->Unk7F05BFBC(vNeg);
    }
    TVector4 vFlipped(-vNeg.x, -vNeg.y, -vNeg.z, vNeg.w);

    TMatrix44 oMatrix;
    {
        TRef<AModelInstance> oModel(m_pUnk40->GetModelRef());
        oModel->Unk7F05C25C(m_iUnk50, oMatrix);
    }
    TVector4 vPos(oMatrix.m_f41, oMatrix.m_f42, oMatrix.m_f43, m_fUnk5C * 0.279f);

    TVector4 vScaled;
    vScaled.Multiply(vFlipped, -1.0f);
    void *pFound = TNULL;
    ANTWorldEntity *pEntity = Unk7F064424(TUnk801958E8::ms_pSingleton, vPos,
                                          TVector4::VEC_ZERO, &pFound,
                                          (TINT)m_pUnk4C->m_pUnk20, 0, 0x20, 0xC1,
                                          lbl_80198068);
    if (pEntity && (TUINT)(pEntity->m_iUnk3C - 1) <= 1U) {
        TVector4 vSum = vPos + vScaled;
        vSum.w = 1.0f;
        TObject &oObject = *pEntity->m_pUnk34;
        ANTWorldEntity *pTarget = &static_cast<ANTWorldEntity &>(oObject);
        pTarget->Unk7F084650(static_cast<TObject *>(this), m_iUnk48 != 0 ? 2 : 1, &vSum);
    }
}

void AProjectileAirBlast::Unk06()
{
    m_pUnk40->Unk7F021188(0);
    AProjectile::Unk06();
}

void AProjectileAirBlast::Unk07()
{
    m_pUnk40->Unk7F0210AC();
    Unk06();
}
