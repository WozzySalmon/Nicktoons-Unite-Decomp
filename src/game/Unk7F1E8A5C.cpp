// Unit 0x7F1E8A5C-0x7F1E8EDC: the invulnerability pickup's ripples,
// TUnk7F1E8A5C (include/game/TUnk7F1E8A5C.h).

#include <new>
#include "toshi/TMemory.h"
#include "toshi/TMath.h"
#include "toshi/TString8.h"
#include "toshi/TMatrix44.h"
#include "game/TUnk7F1E8A5C.h"
#include "game/TUnk7F05EF50.h"

// The model manager (AApplication+0x40).
extern TUnk7F05EF50 *lbl_801958A0 __asm__("lbl_801958A0");

// Left out by the original linker: only its "" (before the model's name)
// is left.
TSTRIPPED const TCHAR *TUnk7F1E8A5C_UnkStripped()
{
    return "";
}

TUnk7F1E8A5C::TUnk7F1E8A5C()
    : m_oAlpha(0.0f, 15.0f)
    , m_oScale(0.6f, 4.74f)
    , m_iUnk6C(0)
{
    {
        TUnk7F05EF50 *pManager = lbl_801958A0;
        TString8 oName("invulnerabilityripples", 0);
        m_oModel = pManager->CreateInstance(oName);
    }
    m_oModel->SetMatrix(TMatrix44::IDENTITY);
    m_oModel->SetBlendModeAlpha();
    m_oModel->Unk7F05CD80(1);
    m_oModel->SetVisible(0);
    m_oAlpha.Unk7F1E5128(0.0f, 1.0f);
    m_oAlpha.Unk7F1E5128(-4.0f, 0.0f);
    m_oScale.Unk7F1E5128(-6.48f, 2.34f);
}

TUnk7F1E8A5C::~TUnk7F1E8A5C()
{
    AModelInstance *pModel = m_oModel;
    if (pModel) {
        m_oModel = (AModelInstance *)TNULL;
        lbl_801958A0->DestroyInstance(pModel);
    }
}

void TUnk7F1E8A5C::Unk7F1E8D10(const TVector4 &a_rPosition)
{
    m_iUnk6C = 1;
    m_oModel->SetPosition(a_rPosition);
    m_oModel->SetOpacity(0.0f);
    m_oModel->m_vUnk20 = TVector4(0.6f, 0.6f, 0.6f, 1.0f);
    m_oModel->SetVisible(1);
    m_oAlpha.Unk7F1E51A8();
    m_oScale.Unk7F1E51A8();
}

void TUnk7F1E8A5C::Unk7F1E8DC0(TFLOAT a_fDeltaTime)
{
    if (m_iUnk6C == 1) {
        TUnk7F1E50DC *pAlpha = &m_oAlpha;
        pAlpha->Unk7F1E51C4(a_fDeltaTime);
        TFLOAT fAlpha = pAlpha->m_fUnk24;
        if (fAlpha <= 0.0f) {
            Unk7F1E8EA8();
        } else {
            TMath::Clip(fAlpha, 0.0f, 1.0f);
            m_oModel->SetOpacity(fAlpha);
            TUnk7F1E50DC *pScale = &m_oScale;
            pScale->Unk7F1E51C4(a_fDeltaTime);
            TFLOAT fScale = pScale->m_fUnk24;
            AModelInstance *pModel = m_oModel;
            const TFLOAT &rfScale = TMath::Max(fScale, 0.001f);
            pModel->m_vUnk20.Set(rfScale, rfScale, rfScale, 1.0f);
        }
    }
}

void TUnk7F1E8A5C::Unk7F1E8EA8()
{
    m_iUnk6C = 0;
    m_oModel->SetVisible(0);
}
