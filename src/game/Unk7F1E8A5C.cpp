// Unit 0x7F1E8A5C-0x7F1E8EDC: the invulnerability pickup's ripples,
// AInvulnerabilityRipples (include/game/AInvulnerabilityRipples.h).

#include <new>
#include "toshi/TMemory.h"
#include "toshi/TMath.h"
#include "toshi/TString8.h"
#include "toshi/TMatrix44.h"
#include "game/AInvulnerabilityRipples.h"
#include "game/AModelManager.h"

// The model manager (AApplication+0x40).
extern AModelManager *lbl_801958A0 __asm__("lbl_801958A0");

// Left out by the original linker: only its "" (before the model's name)
// is left.
TSTRIPPED const TCHAR *AInvulnerabilityRipples_UnkStripped()
{
    return "";
}

AInvulnerabilityRipples::AInvulnerabilityRipples()
    : m_oAlpha(0.0f, 15.0f)
    , m_oScale(0.6f, 4.74f)
    , m_iUnk6C(0)
{
    {
        AModelManager *pManager = lbl_801958A0;
        TString8 oName("invulnerabilityripples", 0);
        m_oModel = pManager->CreateInstance(oName);
    }
    m_oModel->SetMatrix(TMatrix44::IDENTITY);
    m_oModel->SetBlendModeAlpha();
    m_oModel->SetFXMaterialFlag(1);
    m_oModel->SetVisible(0);
    m_oAlpha.AddKey(0.0f, 1.0f);
    m_oAlpha.AddKey(-4.0f, 0.0f);
    m_oScale.AddKey(-6.48f, 2.34f);
}

AInvulnerabilityRipples::~AInvulnerabilityRipples()
{
    AModelInstance *pModel = m_oModel;
    if (pModel) {
        m_oModel = (AModelInstance *)TNULL;
        lbl_801958A0->DestroyInstance(pModel);
    }
}

void AInvulnerabilityRipples::Start(const TVector4 &a_rPosition)
{
    m_iUnk6C = 1;
    m_oModel->SetPosition(a_rPosition);
    m_oModel->SetOpacity(0.0f);
    m_oModel->m_vUnk20 = TVector4(0.6f, 0.6f, 0.6f, 1.0f);
    m_oModel->SetVisible(1);
    m_oAlpha.Reset();
    m_oScale.Reset();
}

void AInvulnerabilityRipples::Update(TFLOAT a_fDeltaTime)
{
    if (m_iUnk6C == 1) {
        AKeyframedSpeed *pAlpha = &m_oAlpha;
        pAlpha->Update(a_fDeltaTime);
        TFLOAT fAlpha = pAlpha->m_fUnk24;
        if (fAlpha <= 0.0f) {
            Stop();
        } else {
            TMath::Clip(fAlpha, 0.0f, 1.0f);
            m_oModel->SetOpacity(fAlpha);
            AKeyframedSpeed *pScale = &m_oScale;
            pScale->Update(a_fDeltaTime);
            TFLOAT fScale = pScale->m_fUnk24;
            AModelInstance *pModel = m_oModel;
            const TFLOAT &rfScale = TMath::Max(fScale, 0.001f);
            pModel->m_vUnk20.Set(rfScale, rfScale, rfScale, 1.0f);
        }
    }
}

void AInvulnerabilityRipples::Stop()
{
    m_iUnk6C = 0;
    m_oModel->SetVisible(0);
}
