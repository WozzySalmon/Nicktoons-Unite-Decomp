// Unit 0x7F219740-0x7F21A4EC: TUnk7F219740 (include/game/TUnk7F219FDC.h), a
// player's row in the end-of-level column.
#include <new>
#include "game/TUnk7F20EFA4.h"
#include "toshi/TSkeleton.h"
#include "toshi/TMath.h"
#include "toshi/PPropertyReader.h"
#include "game/T2GUIFont.h"
#include "game/TUnk8019565C.h"
#include "toshi/TMemory.h"
#include "game/ALoadingScreenState.h"
#include "game/AWeaponUpgradeState.h"
#include "game/ALetterBoxHudElement.h"
#include "game/TUnk7F21B410.h"
#include "game/TUnk7F21863C.h"
#include "game/TUnk7F219FDC.h"
#include "game/TUnk7F20E4B0.h"
#include "game/TUnk7F20E260.h"
#include "game/TUnk7F2AE5C0.h"
#include "game/TUnk80195DE0.h"
#include "game/T2GUITextureSectionManager.h"
#include "game/APlayerEntity.h"
#include "toshi/T2GUITransform.h"
#include "game/ASoundManager.h"
#include "game/AInputMapManager.h"
#include "game/TUnk801956C0.h"
#include "toshi/TStringManager.h"
#include "toshi/TString8.h"
#include "game/AParticle.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/TUnk7F218C84.h"

// ---- TUnk7F219740 ----

// The player's name (game/TUnk80195DE0.cpp).
const TWCHAR *Unk7F20A47C(TINT a_iPlayer) __asm__("Unk7F20A47C__Fi");

// Two of the game's fonts.
extern T2GUIFont *lbl_801956C4 __asm__("lbl_801956C4");

extern T2GUIFont *lbl_801956C8 __asm__("lbl_801956C8");

TUnk7F219740::TUnk7F219740(APlayerEntity *a_pPlayer, TFLOAT a_fScale, TINT a_iCount)
    : m_pUnkB4(TNULL), m_pUnkB8(TNULL), m_pUnkBC(TNULL), m_pUnkC0(TNULL), m_pUnkC4(TNULL), m_pUnkC8(TNULL),
      m_pUnkCC(TNULL), m_pUnkD0(TNULL), m_pUnkD4(TNULL)
{
    m_pPlayer = a_pPlayer;
    m_iSound = -1;
    m_iUnk12C = 1;
    m_fUnkDC = (TFLOAT)a_iCount;
    m_fUnkE0 = 0.0f;
    m_pUnk124 = TNULL;

    const TFLOAT fTextScale = 1.0f;
    TUnk8019565C2C *pData = TUnk8019565C::ms_pSingleton->m_pUnk2C;
    T2GUIFont *pFont = lbl_801956C8;
    TUINT32 uiColour = ((TINT)(pData->m_afUnkE8[0] * 255.0f) << 24) | ((TINT)(pData->m_afUnkE8[1] * 255.0f) << 16) |
                       ((TINT)(pData->m_afUnkE8[2] * 255.0f) << 8) | 0xFF;

    // The name.
    m_pUnkB4 = new TUnk7F20E4B0();
    const TWCHAR *wszName = Unk7F20A47C(a_pPlayer->m_iUnk314);
    m_pUnkB4->Unk7F20E544((TINT)pFont, wszName, pData->m_fUnk110);
    m_pUnkB4->SetAttachment(3, 3);
    m_pUnkB4->m_oText.SetAttachment(3, 3);
    m_pUnkB4->m_oText.m_iUnk3C = uiColour;
    m_pUnkB4->m_oText.SetUnk58(0);
    m_pUnkB4->Show();
    TFLOAT fNameWidth, fNameHeight;
    m_pUnkB4->GetDimensions(fNameWidth, fNameHeight);

    m_pUnkB8 = new TUnk7F2AE5C0();
    m_pUnkB8->Unk7F2AE640(pData->m_fUnk110, pFont->GetLineHeight());
    m_pUnkB8->SetAttachment(3, 3);
    m_pUnkB8->Show();
    m_pUnkB8->m_iUnk3C = 0;

    // The character's picture.
    TUnk7F2AECAC *pSection = TUnk80195DE0::ms_pSingleton->Unk7F209A9C(m_pPlayer->m_pUnk318);
    m_pUnkBC = new TUnk7F20E260();
    m_pUnkBC->Unk7F20E338((TFLOAT)(pSection->m_iUnk10 - pSection->m_iUnk08),
                          (TFLOAT)(pSection->m_iUnk14 - pSection->m_iUnk0C));
    m_pUnkBC->SetAttachment(4, 4);
    m_pUnkBC->Unk7F20E35C(pSection);
    m_pUnkBC->Show();
    {
        T2GUITransform &rTransform = m_pUnkBC->m_oTransform;
        T2GUITransform oScale;
        oScale.m_aVectors[0].x = a_fScale;
        oScale.m_aVectors[0].y = 0.0f;
        oScale.m_aVectors[1].x = 0.0f;
        oScale.m_aVectors[1].y = a_fScale;
        oScale.m_aVectors[2].x = 0.0f;
        oScale.m_aVectors[2].y = 0.0f;
        rTransform.PreMultiply(oScale);
    }
    TFLOAT fPictureWidth, fPictureHeight;
    m_pUnkBC->GetDimensions(fPictureWidth, fPictureHeight);

    m_pUnkC0 = new TUnk7F2AE5C0();
    m_pUnkC0->Unk7F2AE640(pData->m_fUnk170, fPictureHeight);
    m_pUnkC0->SetAttachment(5, 3);
    m_pUnkC0->Show();
    m_pUnkC0->m_iUnk3C = 0;

    // The counter.
    Unk7F0124B0(m_awszUnkE4, 0x20, 0x171, PPropertyValue(0));
    m_pUnk124 = lbl_801956C4;
    TUINT32 uiCounterColour = ((TINT)(pData->m_afUnkF4[0] * 255.0f) << 24) |
                              ((TINT)(pData->m_afUnkF4[1] * 255.0f) << 16) |
                              ((TINT)(pData->m_afUnkF4[2] * 255.0f) << 8) | 0xFF;
    m_pUnkC8 = new TUnk7F20E4B0();
    m_pUnkC8->Unk7F20E544((TINT)m_pUnk124, m_awszUnkE4, m_pUnk124->GetTextWidth(m_awszUnkE4, fTextScale));
    m_pUnkC8->SetAttachment(3, 5);
    m_pUnkC8->Show();
    m_pUnkC8->m_oText.m_iUnk3C = uiCounterColour;
    m_pUnkC8->m_oText.SetUnk58(0);

    pSection = T2GUITextureSectionManager::GetTextureSection("NickTokenBit");
    m_pUnkCC = new TUnk7F20E260();
    m_pUnkCC->Unk7F20E338((TFLOAT)(pSection->m_iUnk10 - pSection->m_iUnk08),
                          (TFLOAT)(pSection->m_iUnk14 - pSection->m_iUnk0C));
    m_pUnkCC->SetAttachment(5, 5);
    m_pUnkCC->Unk7F20E35C(pSection);
    m_pUnkCC->Show();
    {
        T2GUITransform &rTokenTransform = m_pUnkCC->m_oTransform;
        TFLOAT fTokenScale = pData->m_fUnk118;
        T2GUITransform oTokenScale;
        oTokenScale.m_aVectors[0].x = fTokenScale;
        oTokenScale.m_aVectors[0].y = 0.0f;
        oTokenScale.m_aVectors[1].x = 0.0f;
        oTokenScale.m_aVectors[1].y = fTokenScale;
        oTokenScale.m_aVectors[2].x = 0.0f;
        oTokenScale.m_aVectors[2].y = 0.0f;
        rTokenTransform.PreMultiply(oTokenScale);
    }
    TFLOAT fCounterWidth, fCounterHeight;
    m_pUnkC8->GetDimensions(fCounterWidth, fCounterHeight);
    TFLOAT fTokenWidth, fTokenHeight;
    m_pUnkCC->GetDimensions(fTokenWidth, fTokenHeight);

    m_pUnkC4 = new TUnk7F2AE5C0();
    m_pUnkC4->Unk7F2AE640(pData->m_fUnk114, TMath::Max(fCounterHeight, fTokenHeight));
    m_pUnkC4->SetAttachment(5, 3);
    m_pUnkC4->Show();
    m_pUnkC4->m_iUnk3C = 0;

    pSection = T2GUITextureSectionManager::GetTextureSection("StarBit");
    m_pUnkD0 = new TUnk7F20E260();
    m_pUnkD0->Unk7F20E338((TFLOAT)(pSection->m_iUnk10 - pSection->m_iUnk08),
                          (TFLOAT)(pSection->m_iUnk14 - pSection->m_iUnk0C));
    m_pUnkD0->SetAttachment(4, 4);
    m_pUnkD0->Unk7F20E35C(pSection);
    m_pUnkD0->Show();
    {
        T2GUITransform &rStarTransform = m_pUnkD0->m_oTransform;
        TFLOAT fStarScale = pData->m_fUnk11C;
        T2GUITransform oStarScale;
        oStarScale.m_aVectors[0].x = fStarScale;
        oStarScale.m_aVectors[0].y = 0.0f;
        oStarScale.m_aVectors[1].x = 0.0f;
        oStarScale.m_aVectors[1].y = fStarScale;
        oStarScale.m_aVectors[2].x = 0.0f;
        oStarScale.m_aVectors[2].y = 0.0f;
        rStarTransform.PreMultiply(oStarScale);
    }
    TFLOAT fStarWidth, fStarHeight;
    m_pUnkD0->GetDimensions(fStarWidth, fStarHeight);

    m_pUnkD4 = new TUnk7F2AE5C0();
    m_pUnkD4->Unk7F2AE640(pData->m_fUnk168, fStarHeight);
    m_pUnkD4->SetAttachment(5, 3);
    m_pUnkD4->Show();
    m_pUnkD4->m_iUnk3C = 0;

    m_pUnkC0->AddChildTail(m_pUnkBC);
    m_pUnkB8->AddChildTail(m_pUnkB4);
    m_pUnkB8->AddChildTail(m_pUnkC0);
    m_pUnkCC->AddChildTail(m_pUnkC8);
    m_pUnkC4->AddChildTail(m_pUnkCC);
    m_pUnkC0->AddChildTail(m_pUnkC4);
    AddChildTail(m_pUnkB8);

    TFLOAT fWidth = 0.0f;
    TFLOAT fW, fH;
    m_pUnkB8->GetDimensions(fW, fH);
    if (!(fH <= fWidth))
        fWidth = fW;
    m_pUnkC0->GetDimensions(fW, fH);
    fWidth += fW;
    m_pUnkC4->GetDimensions(fW, fH);
    SetDimensions(fWidth + fW, pData->m_fUnk198);
    Show();
}

TUnk7F219740::~TUnk7F219740()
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

void TUnk7F219740::Tick(TFLOAT a_fDeltaTime)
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

void TUnk7F219740::SetSound(TINT a_iOn)
{
    if (a_iOn == 1) {
        if (m_iSound == -1)
            m_iSound = ASoundManager::ms_pSingleton->Unk7F03CBE8(0xC);
    } else if (m_iSound != -1) {
        ASoundManager::ms_pSingleton->Unk7F03D078(m_iSound);
        m_iSound = -1;
    }
}

void TUnk7F219740::Render()
{
    TUnkGUIElement::Render();
}
