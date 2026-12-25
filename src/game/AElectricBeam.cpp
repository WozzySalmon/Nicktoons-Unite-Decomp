// Unit 0x7F14152C-0x7F141A64: the electric door's beams (AElectricBeam,
// include/game/AElectricBeam.h). A file of its own: its .rodata starts with
// its own "bad_alloc" at 0x8007BCF8, before APropDoorElectric's.

#include <new>
#include "toshi/TMath.h"
#include "game/AModelInstance.h"
#include "game/ARandom.h"
#include "game/AModelManager.h"
#include "game/AElectricBeam.h"

extern AModelManager *g_pModelManager __asm__("g_pModelManager");


// The beam state's destructor is inline here (out of line in
// game/ARandomKeyframedPair.cpp, which has its vtable); AKeyframedPair's is inline in
// its header.
inline ARandomKeyframedPair::~ARandomKeyframedPair() {}


AElectricBeam::AElectricBeam() : m_oState(1.0f / 15.0f)
{
    for (TINT i = 0; i < 3; i++)
        m_oState.Add(0.0f, (TFLOAT)i * (1.0f / 3.0f));
}

AElectricBeam::~AElectricBeam()
{
    AModelInstance *pModel = m_oModel;
    if (pModel) {
        m_oModel = TNULL;
        g_pModelManager->DestroyInstance(pModel);
    }

}

// The three beams' model names.
static const TCHAR *s_apszDoorBeamModels[3] = {"fx_doorbeam", "fx_doorbeam2", "fx_doorbeam3"};

void AElectricBeam::CreateBeam(TINT a_iIndex)
{
    AModelManager *pManager = g_pModelManager;
    {
        TString8 oName(s_apszDoorBeamModels[a_iIndex]);
        AModelInstance *pModel = pManager->CreateInstance(oName);
        m_oModel = pModel;
    }

    m_oModel->SetBlendModeAlpha();
    m_oModel->m_iFlags |= 0x10;
    m_oModel->SetUVWrap(0, 0);
    m_oModel->SetVisible(1);
    ARandomKeyframedPair *pState = &m_oState;
    pState->SetIndex(a_iIndex);
    pState->SetElapsed((TFLOAT)a_iIndex * 0.0222222246f);
}

void AElectricBeam::SetBeamMatrix(TMatrix44 &a_rMatrix)
{
    m_oModel->SetMatrix(a_rMatrix);

    TFLOAT fZero = 1.0f;
    TVector4 oVec = a_rMatrix.AsBasisVector4(BASISVECTOR_RIGHT);
    oVec.w = fZero;
    m_oModel->SetBillboardUp(oVec);
}

void AElectricBeam::SetBeamPosition(TVector4 &a_rOut)
{
    m_oModel->SetPosition(a_rOut);
}

void AElectricBeam::GetBeamPosition(TVector4 &a_rVector)
{
    m_oModel->GetModelPosition(a_rVector);
}

void AElectricBeam::UpdateBeam(TFLOAT a_fUnk)
{
    if (m_oModel->m_iFlags & 1) {
        ARandomKeyframedPair *pState = &m_oState;
        TINT iOldIndex = pState->m_iIndex;
        pState->ARandomKeyframedPair::Update(a_fUnk);
        m_oModel->SetFXMeshValues(pState->m_fValue1, 0, pState->m_fValue2, 0);

        if (iOldIndex != pState->m_iIndex && ARandom::GetSingleton()->m_oRandom.GetInt(2) == 0) {
            TVector4 oVec = m_oModel->m_vFacing;
            TVector3 &v = oVec.AsVector3();
            v.x = -v.x;
            v.y = -v.y;
            v.z = -v.z;
            m_oModel->SetBillboardUp(oVec);
        }
    }
}

void AElectricBeam::UpdateBeamBillboard()
{
    m_oModel->UpdateBillboard();
}

void AElectricBeam::HideBeam()
{
    m_oModel->SetVisible(0);
}
