// Unit 0x7F1F0768-0x7F1F1AF4: the helper objects shared by the shields
// and AShieldBob. The ghost model helper's and the impact effect's strings,
// constants and vtable are in the preceding unit's .rodata; the arrays below
// refer to them by their original names.
#include <new>
#include "toshi/TRenderName.h" // its unused inline SetName writes "[ERROR] ..."
#include "toshi/TTextureFactory.h"
#include "game/TUnk7F1F0768.h"
#include "game/TUnk7F1F0CBC.h"
#include "toshi/TPString8.h"
#include "game/TUnk7F1F1AF4.h"
#include "game/AShieldBob.h"
#include "game/AWeaponGhostPhaseableImpl.h"
#include "game/ACameraCollisionEdge.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/ARandom.h"
#include "game/AAnimatableObject.h"
#include "game/AParticle.h"
#include "game/AShieldDoomsday.h"

extern TFLOAT Unk7F1EDE8C(TUnk7F1ED53C *a_pUnk) __asm__("fn_7F1EDE8C");
extern TPString8 lbl_80196EA4 __asm__("lbl_80196EA4");
extern TPString8 lbl_801971FC __asm__("lbl_801971FC");
extern TPString8 lbl_80197024 __asm__("lbl_80197024");

// Arrays, rather than scalar objects: GCC then reads their addresses with
// lis/addi, as the original does for its anonymous constants and strings.

TUnk7F1F0768::TUnk7F1F0768()
    : m_fUnk4(0.0f)
{
    TUnk7F05EF50 *pMgr = lbl_801958A0;
    {
        TString8 sName("fx_dpshieldghost");
        m_pModel0 = pMgr->Unk7F05F25C(sName);
    }
    m_pModel0->Unk7F05BBDC(TMatrix44::IDENTITY);
    m_pModel0->Unk7F05C010(0);
    m_pModel0->Unk7F05C808();
}

TUnk7F1F0768::~TUnk7F1F0768()
{
    AModelInstance *pModel = m_pModel0;
    if (pModel != TNULL) {
        m_pModel0 = TNULL;
        lbl_801958A0->Unk7F05F410(pModel);
    }
}

void TUnk7F1F0768::Unk7F1F0978(const TString8 &a_rName)
{
    AModelInstance *pModel = m_pModel0;
    if (pModel != TNULL) {
        m_pModel0 = TNULL;
        lbl_801958A0->Unk7F05F410(pModel);
    }
    m_pModel0 = lbl_801958A0->Unk7F05F25C(a_rName);
    m_pModel0->Unk7F05BBDC(TMatrix44::IDENTITY);
    m_pModel0->Unk7F05C010(0);
    m_pModel0->Unk7F05C808();
}

void TUnk7F1F0768::Unk7F1F0AB0(const TMatrix44 &a_rcMatrix, TFLOAT a_fUnk1, TFLOAT a_fUnk2)
{
    m_pModel0->Unk7F05BBDC(a_rcMatrix);
    m_fUnk4 = a_fUnk1 * 1.6f;
    TVector4 v(a_fUnk2, a_fUnk2, a_fUnk2, 1.0f);
    m_pModel0->m_vUnk20 = v;
}

void TUnk7F1F0768::Unk7F1F0B4C(const TVector4 &a_rcVec)
{
    m_pModel0->Unk7F05BEC0(a_rcVec);
    m_pModel0->Unk7F05C5A0(Unk7F1F0C58());
    m_pModel0->Unk7F05C010(1);
}

void TUnk7F1F0768::Unk7F1F0B9C()
{
    m_pModel0->Unk7F05C010(0);
}

void TUnk7F1F0768::Unk7F1F0BC4(TFLOAT a_fUnk)
{
    m_fUnk4 += a_fUnk;
    if (!(m_fUnk4 < 1.6f))
        m_fUnk4 -= 1.6f;
    m_pModel0->Unk7F05C5A0(Unk7F1F0C58());
    TMatrix44 matrix;
    m_pModel0->Unk7F05BDBC(matrix);
    matrix.Unk7F293218(lbl_801984CC * a_fUnk);
    m_pModel0->Unk7F05BBDC(matrix);
}
TFLOAT TUnk7F1F0768::Unk7F1F0C58()
{
    TFLOAT fResult;
    if (!(m_fUnk4 > 0.8f))
        fResult = m_fUnk4 * 0.85f;
    else
        fResult = (1.6f - m_fUnk4) * 0.85f;
    return fResult;
}

void TUnk7F1F0768::Unk7F1F0C98(const TVector4 &a_rcVec)
{
    m_pModel0->Unk7F05BEC0(a_rcVec);
}


TUnk7F1F0CBC::TUnk7F1F0CBC(TFLOAT a_fUnk)
    : TUnk7F1ED53C(TString8("fx_dpshieldimpact"), a_fUnk)
{
    m_iUnkC = 0x44;
}

TUnk7F1F0CBC::~TUnk7F1F0CBC()
{
}

TDEFINE_CLASS_NORUNTIME(AShieldBob, AShield, 0x10000, 1);

AShieldBob::AShieldBob(void *a_pUnk)
    : AShield(lbl_80197024, TString8("fx_sbshieldglow"), a_pUnk, 1.0f)
{
    m_pUnk18C = TNULL;
    for (TINT i = 0; i < 3; i++) {
        void *p = TMalloc(0x50);
        m_apUnk150[i] = new (p) TUnk7F1F1AF4();
    }
    TString8 sGlow("fx_sbshieldadd");
    m_aModel[0] = lbl_801958A0->Unk7F05F25C(sGlow);
    TString8 sAdd("fx_sbshieldadd2");
    m_aModel[1] = lbl_801958A0->Unk7F05F25C(sAdd);
    m_aModel[0]->Unk7F05BBDC(TMatrix44::IDENTITY);
    m_aModel[0]->Unk7F05C010(0);
    m_aModel[0]->Unk7F05C808();
    m_aModel[0]->Unk7F05CD80(1);
    m_aModel[1]->Unk7F05BBDC(TMatrix44::IDENTITY);
    m_aModel[1]->Unk7F05C010(0);
    m_aModel[1]->Unk7F05C808();
    m_aModel[1]->Unk7F05CD80(1);
    m_iUnk170 = 0x4A;
}


AShieldBob::~AShieldBob()
{
    TUnk7F1ED53C **pp = m_apUnk150;
    for (TINT i = 3; i != 0; i--) {
        TUnk7F1ED53C *p = *pp++;
        if (p != TNULL)
            delete p;
    }
    for (TINT i = 0; i < 2; i++) {
        if (m_aModel[i]) {
            AModelInstance *pModel = m_aModel[i].Get();
            m_aModel[i] = TNULL;
            lbl_801958A0->Unk7F05F410(pModel);
        }
    }
}

void AShieldBob::Unk7F1ECAC4()
{
    AShield::Unk7F1ECAC4();
    for (TINT i = 0; i < 2; i++) {
        m_aModel[i]->Unk7F05BEC0(m_vTranslation);
        m_aModel[i]->Unk7F05C010(1);
    }
    m_fUnk188 = 0.0f;
    TRandom *pRandom = &ARandom::GetSingleton()->m_oRandom;
    m_fUnk190 = pRandom->GetFloatMinMax(0.45f, 0.65f);
    m_pAnimD0->GetModelRef()->Unk7F05C5A0(0.2f);
    void *pEffect = TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_80196EA4, TVector4::VEC_ZERO, TVector4::VEC_NEGY, 1);
    if (pEffect != TNULL)
        m_pUnk18C = ((AParticleSystemGeneric *)pEffect)->GetEmitter(lbl_80196EA4);
}


void AShieldBob::Unk7F1ECBF8()
{
    if (m_iUnk15C != 0) {
        AShield::Unk7F1ECBF8();
        for (TINT i = 0; i < 2; i++)
            m_aModel[i]->Unk7F05C010(0);
        if (m_pUnk18C != TNULL) {
            m_pUnk18C->m_pUnkC->m_pUnk0->Unk7F22CF48(0, 1);
            m_pUnk18C = TNULL;
        }
    }
}

void AShieldBob::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    if (m_iUnk15C == 0)
        return;
    Unk7F084650(m_pUnk160, 0, &m_vTranslation);
    ANTWorldEntityAnimated::Unk7F082B5C(a_fDeltaTime);
    m_fUnk188 += a_fDeltaTime;
    if (!(m_fUnk188 < 6.0f))
        m_fUnk188 -= 6.0f;
    TFLOAT fMin = Unk7F1EDE8C(m_apUnk150[0]);
    for (TINT i = 1; i < 3; i++) {
        TFLOAT f = Unk7F1EDE8C(m_apUnk150[i]);
        if (f < fMin)
            fMin = f;
    }
    if (0.5f == fMin)
        fMin = Unk7F1F18F4();
    TRef<AModelInstance> refModel = m_pAnimD0->GetModelRef();
    refModel->Unk7F05C5A0(fMin);
    for (TINT i = 0; i < 2; i++)
        m_apUnk150[i]->Unk7F1EDC80();
    m_fUnk190 -= a_fDeltaTime;
    if (!(m_fUnk190 > 0.0f)) {
        m_fUnk190 = (0.65f - 0.45f) * ARandom::ms_pSingleton->m_oRandom.GetFloat() + 0.45f;
        if (m_pUnk18C != TNULL) {
            AParticle *pParticle = m_pUnk18C->Unk7F233D80();
            if (pParticle != TNULL) {
                TVector4 vDir;
                TFLOAT r1 = ARandom::ms_pSingleton->m_oRandom.GetFloat();
                TFLOAT r2 = ARandom::ms_pSingleton->m_oRandom.GetFloat();
                TFLOAT r3 = ARandom::ms_pSingleton->m_oRandom.GetFloat();
                vDir.x = r1 + r1 + -1.0f;
                vDir.y = r2 + -1.0f;
                vDir.z = r3 + r3 + -1.0f;
                vDir.w = 1.0f;
                vDir.Normalise();
                TVector4 vPos = m_vTranslation;
                vPos.y += -0.65f;
                TVector4 vScaled;
                vScaled.Multiply(vDir, 0.775f);
                TVector4 vResult = vPos + vScaled;
                pParticle->m_vUnk10 = vResult;
            }
        }
    }
    Unk7F1ED048();
}


TFLOAT AShieldBob::Unk7F1F18F4()
{
    TFLOAT fResult;
    if (!(m_fUnk188 > 3.0f))
        fResult = m_fUnk188 * (1.0f / 6.0f) + 0.2f;
    else
        fResult = ((1.0f - (m_fUnk188 - 3.0f) * (1.0f / 3.0f)) * 0.5f) + 0.2f;
    return fResult;
}

void AShieldBob::Unk7F084118(const TVector4 &a_rcPosition)
{
    AShield::Unk7F084118(a_rcPosition);
    m_aModel[0]->Unk7F05BEC0(a_rcPosition);
    m_aModel[1]->Unk7F05BEC0(a_rcPosition);
}

void AShieldBob::Unk7F1ECD24(const TVector4 &a_rcPosition, const TVector4 &a_rcDirection)
{
    AShield::Unk7F1ECD24(a_rcPosition, a_rcDirection);
    void *pEffect = TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_801971FC, a_rcPosition, a_rcDirection, 1);
    if (pEffect != TNULL) {
        AParticleEmitter *pEmitter = ((AParticleSystemGeneric *)pEffect)->GetEmitter(lbl_801971FC);
        pEmitter->Unk7F233DBC(pEmitter->m_pUnkC->m_pUnk4->m_iUnkA8);
    }
}

