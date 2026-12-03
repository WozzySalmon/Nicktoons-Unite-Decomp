// Unit 0x7F219740-0x7F21A4EC: TUnk7F219FDC.


#include <new>
#include "toshi/TMath.h"
#include "toshi/PPropertyReader.h"
#include "game/T2GUIFont.h"
#include "game/TUnk8019565C.h"
#include "game/TUnk7F20EFA4.h"
#include "toshi/TMemory.h"
#include "game/ALoadingScreenState.h"
#include "game/AWeaponUpgradeState.h"
#include "game/ALetterBoxHudElement.h"
#include "game/TUnk7F21B410.h"
#include "game/TUnk7F21863C.h"
#include "game/TUnk7F219FDC.h"
#include "game/ASoundManager.h"
#include "game/AInputMapManager.h"
#include "game/TUnk801956C0.h"
#include "toshi/TStringManager.h"
#include "toshi/TString8.h"
#include "game/AParticle.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/TUnk7F218C84.h"


// ---- TUnk7F219FDC ----

TUnk7F219FDC::~TUnk7F219FDC()
{
    if (m_pUnkD0) {
        m_pUnkD0->RemoveFromParent();
        delete m_pUnkD0;
        m_pUnkD0 = TNULL;
    }
    if (m_pUnkD4) {
        m_pUnkD4->RemoveFromParent();
        delete m_pUnkD4;
        m_pUnkD4 = TNULL;
    }
    if (m_pUnkC8) {
        m_pUnkC8->RemoveFromParent();
        delete m_pUnkC8;
        m_pUnkC8 = TNULL;
    }
    if (m_pUnkCC) {
        m_pUnkCC->RemoveFromParent();
        delete m_pUnkCC;
        m_pUnkCC = TNULL;
    }
    if (m_pUnkC4) {
        m_pUnkC4->RemoveFromParent();
        delete m_pUnkC4;
        m_pUnkC4 = TNULL;
    }
    if (m_pUnkBC) {
        m_pUnkBC->RemoveFromParent();
        delete m_pUnkBC;
        m_pUnkBC = TNULL;
    }
    if (m_pUnkC0) {
        m_pUnkC0->RemoveFromParent();
        delete m_pUnkC0;
        m_pUnkC0 = TNULL;
    }
    if (m_pUnkB4) {
        m_pUnkB4->RemoveFromParent();
        delete m_pUnkB4;
        m_pUnkB4 = TNULL;
    }
    if (m_pUnkB8) {
        m_pUnkB8->RemoveFromParent();
        delete m_pUnkB8;
        m_pUnkB8 = TNULL;
    }
}

void TUnk7F219FDC::Tick(TFLOAT a_fDeltaTime)
{
    if (!(m_fUnkDC <= m_fUnkE0)) {
        SetSound(1);
        m_fUnkE0 = a_fDeltaTime * (TFLOAT)TUnk8019565C::ms_pSingleton->m_pUnk2C->m_iUnk124 + m_fUnkE0;
        TMath::Clip(m_fUnkE0, 0.0f, m_fUnkDC);
        Unk7F0124B0(m_awszUnkE4, 0x20, 0x171, PPropertyValue(TMath::Round(m_fUnkE0)));
        TUnk7F2AE940 *pText = (TUnk7F2AE940 *)((TUINT8 *)m_pUnkC8 + 0xB8);
        pText->m_pUnk4C = m_awszUnkE4;
        pText->m_iUnk5C = 1;
        if (m_pUnk124) {
            TFLOAT fUnused, fHeight;
            TUnk7F2AE940 *pBoxText = (TUnk7F2AE940 *)((TUINT8 *)m_pUnkC8 + 0xB8);
            pBoxText->GetDimensions(fUnused, fHeight);
            m_pUnkC8->SetDimensions(m_pUnk124->GetTextWidth(m_awszUnkE4, 1.0f), fHeight);
            TUnk7F2AE940 *pText2 = (TUnk7F2AE940 *)((TUINT8 *)m_pUnkC8 + 0xB8);
            pText2->m_fUnk34 = m_pUnk124->GetTextWidth(m_awszUnkE4, 1.0f);
            pText2->m_iUnk5C = 1;
        }
    } else {
        SetSound(0);
        if (m_iUnk12C == 1) {
            ASoundManager::ms_pSingleton->Unk7F03CBE8(3);
            m_iUnk12C = 0;
        }
    }
    TUnk7F20DA24::Tick(a_fDeltaTime);
}

void TUnk7F219FDC::Render()
{
    TUnkGUIElement::Render();
}

void TUnk7F219FDC::SetSound(TINT a_iOn)
{
    if (a_iOn == 1) {
        if (m_iSound == -1)
            m_iSound = ASoundManager::ms_pSingleton->Unk7F03CBE8(0xC);
    } else if (m_iSound != -1) {
        ASoundManager::ms_pSingleton->Unk7F03D078(m_iSound);
        m_iSound = -1;
    }
}
