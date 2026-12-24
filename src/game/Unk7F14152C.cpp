// Unit 0x7F14152C-0x7F141A64: the electric door's beams (TUnk7F1415D0,
// include/game/TUnk7F14152C.h). A file of its own: its .rodata starts with
// its own "bad_alloc" at 0x8007BCF8, before APropDoorElectric's.

#include <new>
#include "toshi/TMath.h"
#include "game/AModelInstance.h"
#include "game/ARandom.h"
#include "game/AModelManager.h"
#include "game/TUnk7F14152C.h"

extern AModelManager *lbl_801958A0 __asm__("lbl_801958A0");


// The beam state's destructor is inline here (out of line in
// game/TUnk7F1F6C94.cpp, which has its vtable); TUnk7F1F6A24's is inline in
// its header.
inline TUnk7F1F6C94::~TUnk7F1F6C94() {}


TUnk7F1415D0::TUnk7F1415D0() : m_oState(1.0f / 15.0f)
{
    for (TINT i = 0; i < 3; i++)
        m_oState.Add(0.0f, (TFLOAT)i * (1.0f / 3.0f));
}

TUnk7F1415D0::~TUnk7F1415D0()
{
    AModelInstance *pModel = m_oModel;
    if (pModel) {
        m_oModel = TNULL;
        lbl_801958A0->DestroyInstance(pModel);
    }

}

// The three beams' model names.
static const TCHAR *s_apszDoorBeamModels[3] = {"fx_doorbeam", "fx_doorbeam2", "fx_doorbeam3"};

void TUnk7F1415D0::CreateBeam(TINT a_iIndex)
{
    AModelManager *pManager = lbl_801958A0;
    {
        TString8 oName(s_apszDoorBeamModels[a_iIndex]);
        AModelInstance *pModel = pManager->CreateInstance(oName);
        m_oModel = pModel;
    }

    m_oModel->SetBlendModeAlpha();
    m_oModel->m_uiUnk14 |= 0x10;
    m_oModel->SetUVWrap(0, 0);
    m_oModel->SetVisible(1);
    TUnk7F1F6C94 *pState = &m_oState;
    pState->SetIndex(a_iIndex);
    pState->SetElapsed((TFLOAT)a_iIndex * 0.0222222246f);
}

void TUnk7F1415D0::SetBeamMatrix(TMatrix44 &a_rMatrix)
{
    m_oModel->SetMatrix(a_rMatrix);

    TFLOAT fZero = 1.0f;
    TVector4 oVec = a_rMatrix.AsBasisVector4(BASISVECTOR_RIGHT);
    oVec.w = fZero;
    m_oModel->SetBillboardUp(oVec);
}

void TUnk7F1415D0::SetBeamPosition(TVector4 &a_rOut)
{
    m_oModel->SetPosition(a_rOut);
}

void TUnk7F1415D0::GetBeamPosition(TVector4 &a_rVector)
{
    m_oModel->GetModelPosition();
}

void TUnk7F1415D0::UpdateBeam(TFLOAT a_fUnk)
{
    if (m_oModel->m_uiUnk14 & 1) {
        TUnk7F1F6C94 *pState = &m_oState;
        TINT iOldIndex = pState->m_iIndex;
        pState->TUnk7F1F6C94::Update(a_fUnk);
        m_oModel->SetFXMeshValues(pState->m_fUnk0, 0, pState->m_fUnk4, 0);

        if (iOldIndex != pState->m_iIndex && ARandom::GetSingleton()->m_oRandom.GetInt(2) == 0) {
            TVector4 oVec = m_oModel->m_vUnk40;
            TVector3 &v = oVec.AsVector3();
            v.x = -v.x;
            v.y = -v.y;
            v.z = -v.z;
            m_oModel->SetBillboardUp(oVec);
        }
    }
}

void TUnk7F1415D0::UpdateBeamBillboard()
{
    m_oModel->UpdateBillboard();
}

void TUnk7F1415D0::HideBeam()
{
    m_oModel->SetVisible(0);
}
