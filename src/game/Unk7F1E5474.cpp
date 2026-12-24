// Unit 0x7F1E5474-0x7F1E5D34: the popper's vacuum, TUnk7F1E5474
// (include/game/TUnk7F1E5474.h).

#include <new>
#include "toshi/TMemory.h"
#include "toshi/TString8.h"
#include "toshi/TMatrix44.h"
#include "game/TUnk7F1E5474.h"
#include "game/AModelInstance.h"
#include "game/TUnk7F05EF50.h"
#include "game/TUnk8019599C.h"
#include "game/TUnk80195B1C.h"
#include "game/TUnk7F1DFF10.h"

// The model manager (AApplication+0x40).
extern TUnk7F05EF50 *lbl_801958A0 __asm__("lbl_801958A0");

// Left out by the original linker: only its constant (0.0f, before the
// model names) is left.
TSTRIPPED TFLOAT TUnk7F1E5474_UnkStripped()
{
    return 0.0f;
}

TUnk7F1E5474::TUnk7F1E5474()
    : m_iUnk00(0)
    , m_iUnk04(1)
    , m_fUnk08(0.0f)
    , m_oBurst(TUnk7F1DFF10::ms_strDustRing, TUnk8019599C::ms_pSingleton->m_pUnk34->m_iUnk04,
               TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk00)
{
    {
        TUnk7F05EF50 *pManager = lbl_801958A0;
        TString8 oName("fx_ppoppervacuum", 0);
        m_pModel1 = pManager->CreateInstance(oName);
    }
    m_pModel1->SetMatrix(TMatrix44::IDENTITY);
    m_pModel1->Unk7F05CD80(1);
    m_pModel1->Unk7F05CEC8(0, 0);
    m_pModel1->SetVisible(0);
    m_pModel1->SetOpacity(1.0f);
    m_pModel1->m_vUnk20.Set(1.0f, 1.0f, 1.0f, 1.0f);

    {
        TUnk7F05EF50 *pManager = lbl_801958A0;
        TString8 oName("fx_ppoppervacuumadd", 0);
        m_pModel2 = pManager->CreateInstance(oName);
    }
    m_pModel2->SetMatrix(TMatrix44::IDENTITY);
    m_pModel2->SetBlendModeAlpha();
    m_pModel2->Unk7F05CD80(1);
    m_pModel2->Unk7F05CEC8(0, 0);
    m_pModel2->SetVisible(0);
    m_pModel2->SetOpacity(1.0f);
    m_pModel2->m_vUnk20.Set(1.0f, 1.0f, 1.0f, 1.0f);

    m_aScales[0].Set(0.0f, TUnk80195B1C::ms_pUnk80195B1C->m_pUnk10->m_fUnk70 * 3.0f);
    m_aScales[1].Set(0.0f, TUnk80195B1C::ms_pUnk80195B1C->m_pUnk10->m_fUnk74 * 3.0f);
}

TUnk7F1E5474::~TUnk7F1E5474()
{
    AModelInstance *pModel = m_pModel1;
    if (pModel) {
        m_pModel1 = (AModelInstance *)TNULL;
        lbl_801958A0->DestroyInstance(pModel);
    }
    pModel = m_pModel2;
    if (pModel) {
        m_pModel2 = (AModelInstance *)TNULL;
        lbl_801958A0->DestroyInstance(pModel);
    }
}

void TUnk7F1E5474::Unk7F1E59D8(TVector4 *a_pPosition, TVector4 *a_pDirection, const TVector4 &a_rTarget)
{
    if (m_iUnk00 == 1)
        return;

    m_iUnk00 = 1;
    Unk7F1E5AF8();
    m_pModel1->SetVisible(1);
    m_pModel1->SetPosition(*a_pPosition);
    m_pModel1->SetDirection(*a_pDirection);
    m_pModel2->SetVisible(1);
    m_pModel2->SetPosition(*a_pPosition);
    m_pModel2->SetDirection(*a_pDirection);

    TMatrix44 oMatrix;
    m_pModel2->GetMatrix(oMatrix);
    TMatrix44::TransformVector(oMatrix.GetTranslation(), oMatrix, a_rTarget);
    m_oBurst.Unk7F1E70D4();
    m_oBurst.Unk7F1E6E70(oMatrix);
    m_fUnk08 = 0.0f;
}

void TUnk7F1E5474::Unk7F1E5AB0()
{
    m_iUnk00 = 0;
    m_pModel1->SetVisible(0);
    m_pModel2->SetVisible(0);
}

void TUnk7F1E5474::Unk7F1E5AF8()
{
    m_iUnk04 = 1;
    m_aScales[0].Set(0.0f, TUnk80195B1C::ms_pUnk80195B1C->m_pUnk10->m_fUnk70 * 3.0f);
    m_aScales[1].Set(0.0f, TUnk80195B1C::ms_pUnk80195B1C->m_pUnk10->m_fUnk74 * 3.0f);
}

void TUnk7F1E5474::Unk7F1E5B74()
{
    m_iUnk04 = 0;
    m_aScales[0].Set(0.0f, -TUnk80195B1C::ms_pUnk80195B1C->m_pUnk10->m_fUnk70 * 3.0f);
    m_aScales[1].Set(0.0f, -TUnk80195B1C::ms_pUnk80195B1C->m_pUnk10->m_fUnk74 * 3.0f);
}

void TUnk7F1E5474::Unk7F1E5BF8(TFLOAT a_fDeltaTime, TVector4 *a_pPosition, TVector4 *a_pDirection,
                               const TVector4 &a_rTarget)
{
    if (m_iUnk00 == 1) {
        TUnk7F1F6E64 *pScale1 = &m_aScales[0];
        TUnk7F1F6E64 *pScale2 = &m_aScales[1];
        m_aScales[0].Update(a_fDeltaTime);
        m_aScales[1].Update(a_fDeltaTime);
        m_pModel1->SetFXMeshValues(0.0f, 0, pScale1->m_fUnk4, 0);
        m_pModel1->SetPosition(*a_pPosition);
        m_pModel1->SetDirection(*a_pDirection);
        m_pModel2->SetFXMeshValues(0.0f, 0, pScale2->m_fUnk4, 0);
        m_pModel2->SetPosition(*a_pPosition);
        m_pModel2->SetDirection(*a_pDirection);
        m_oBurst.Unk7F1E7084(a_fDeltaTime);
    }
}

void TUnk7F1E5474::Unk7F1E5CEC()
{
    if (m_pModel1)
        m_pModel1->UpdateBillboard();
    if (m_pModel2)
        m_pModel2->UpdateBillboard();
}
