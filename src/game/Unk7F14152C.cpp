// Unit 0x7F14152C-0x7F141A64: the electric door's beams (TUnk7F1415D0,
// include/game/TUnk7F14152C.h). A file of its own: its .rodata starts with
// its own "bad_alloc" at 0x8007BCF8, before APropDoorElectric's.

#include <new>
#include "toshi/TMath.h"
#include "game/AModelInstance.h"
#include "game/ARandom.h"
#include "game/TUnk7F05EF50.h"
#include "game/TUnk7F14152C.h"

extern TUnk7F05EF50 *lbl_801958A0 __asm__("lbl_801958A0");


// The beam state's destructors are inline here (out of line in
// game/AWalkerShield.cpp, which has their vtables).
inline TUnk7F1F6A24::~TUnk7F1F6A24() {}
inline TUnk7F1F6C94::~TUnk7F1F6C94() {}


TUnk7F1415D0::TUnk7F1415D0() : m_oState(1.0f / 15.0f)
{

    for (TINT i = 0; i < 3; i++) {
        TFLOAT fFirst = 0.0f;
        TFLOAT fSecond = (TFLOAT)i * (1.0f/3.0f);
        m_oState.Add(fFirst, fSecond);
    }
}

TUnk7F1415D0::~TUnk7F1415D0()
{
    AModelInstance *pModel = m_oModel;
    if (pModel) {
        m_oModel = TNULL;
        lbl_801958A0->Unk7F05F410(pModel);
    }

}

// The three beams' model names.
static const TCHAR *s_apszDoorBeamModels[3] = {"fx_doorbeam", "fx_doorbeam2", "fx_doorbeam3"};

void TUnk7F1415D0::Unk7F141738(TINT a_iIndex)
{
    TUnk7F05EF50 *pManager = lbl_801958A0;
    {
        TString8 oName(s_apszDoorBeamModels[a_iIndex]);
        AModelInstance *pModel = pManager->Unk7F05F25C(oName);
        m_oModel = pModel;
    }

    m_oModel->Unk7F05C808();
    m_oModel->m_uiUnk14 |= 0x10;
    m_oModel->Unk7F05CEC8(0, 0);
    m_oModel->Unk7F05C010(1);
    TUnk7F1F6C94 *pState = &m_oState;
    pState->SetIndex(a_iIndex);
    pState->SetElapsed((TFLOAT)a_iIndex * 0.0222222246f);
}

void TUnk7F1415D0::Unk7F141884(TMatrix44 &a_rMatrix)
{
    m_oModel->Unk7F05BBDC(a_rMatrix);

    TFLOAT fZero = 1.0f;
    TVector4 oVec = a_rMatrix.AsBasisVector4(BASISVECTOR_RIGHT);
    oVec.w = fZero;
    m_oModel->Unk7F05D584(oVec);
}

void TUnk7F1415D0::Unk7F1418F4(TVector4 &a_rOut)
{
    m_oModel->Unk7F05BEC0(a_rOut);
}

void TUnk7F1415D0::Unk7F141918(TVector4 &a_rVector)
{
    m_oModel->Unk7F05BF24();
}

void TUnk7F1415D0::Unk7F14193C(TFLOAT a_fUnk)
{
    if (m_oModel->m_uiUnk14 & 1) {
        TUnk7F1F6C94 *pState = &m_oState;
        TINT iOldIndex = pState->m_iIndex;
        pState->TUnk7F1F6C94::Unk7F1F6ED4(a_fUnk);
        m_oModel->Unk7F05CFAC(0, 0, pState->m_fUnk0, pState->m_fUnk4);

        if (iOldIndex != pState->m_iIndex && ARandom::GetSingleton()->m_oRandom.GetInt(2) == 0) {
            TVector4 oVec = m_oModel->m_vUnk40;
            TVector3 &v = oVec.AsVector3();
            v.x = -v.x;
            v.y = -v.y;
            v.z = -v.z;
            m_oModel->Unk7F05D584(oVec);
        }
    }
}

void TUnk7F1415D0::Unk7F141A18()
{
    m_oModel->Unk7F05D8B4();
}

void TUnk7F1415D0::Unk7F141A3C()
{
    m_oModel->Unk7F05C010(0);
}
