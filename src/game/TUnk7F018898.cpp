// Unit 0x7F018898-0x7F019BD4: TUnk7F018898, the floating score text HUD
// element (include/game/AFloatHudElement.h).
#include <new>
#include "toshi/TRenderName.h" // its unused inline SetName writes "[ERROR] ..."
#include "game/AFloatHudElement.h"
#include "game/ALoadingScreenState.h"
#include "toshi/T2Locale.h"
#include "game/TUnk7F015928.h"
#include "game/TUnk80195958.h"
#include "toshi/TMath.h"
#include "toshi/TStringManager.h"
#include "toshi/TGUIManager.h"
#include "toshi/TGUIScreen.h"
#include "toshi/TScheduler.h"
#include "game/ASSeqState.h"
#include "toshi/TMemory.h"
#include "game/TUnk7F20E260.h"
#include "game/TUnk7F038DD8.h"
#include "game/TUnk7F2AE940.h"
#include "game/TUnk7F2AE5C0.h"
#include "game/TUnk7F2AECAC.h"
#include "game/TUnk80195D08.h"
#include "game/T2GUITextureSectionManager.h"
#include "game/T2GUIFont.h"
#include "game/ACalamitous.h"
#include "game/AFreeCamera.h"

// The 1.0f the score-text width function reads by address.
static const TFLOAT s_f_800466DC = 1.0f;

TUnk7F018898::TUnk7F018898(TUINT32 a_uiUnk)
    : AHudElement(2), m_iUnk18(0), m_pUnk1C((ANTCharEntity *)a_uiUnk), m_pUnk20(TNULL),
      m_oVector24(10, 0), m_pPair34(TNULL), m_oVector38(10, 0), m_iUnk48(0)
{
    m_iUnk70 = 0xFF;
    m_iUnk74 = -1;
    m_iUnk78 = -1;
}

TUnk7F018898::~TUnk7F018898()
{
}

void TUnk7F018898::Unk7F018998(TUnk24 a_oRecord)
{
    *(TUnk24 *)&m_oRecord = a_oRecord;
}

TBOOL TUnk7F018898::OnAttach()
{
    if (m_oRecord.m_wszText) {
        TINT iWidth = (TINT)m_oRecord.m_pFont->GetTextWidth(m_oRecord.m_wszText, s_f_800466DC);
        Unk7F019610(m_oRecord.m_wszText, m_oRecord.m_pFont, m_oRecord.m_iTextX - iWidth,
                    m_oRecord.m_iTextY, m_oRecord.m_iShadowX, m_oRecord.m_iShadowY);
        m_iUnk78 = 0;
        m_pPair34 = &m_oVector38[0];
    }
    if (m_oRecord.m_szPicture) {
        Unk7F0192B0(m_oRecord.m_szPicture, m_oRecord.m_iPictureX, m_oRecord.m_iPictureY);
        m_pUnk20 = m_oVector24[0];
        m_iUnk74 = 0;
    }
    if (m_pUnk20)
        m_iUnk70 = m_pUnk20->m_oPicture.m_iUnk3C;
    return TTRUE;
}

void TUnk7F018898::OnDetach()
{
    for (TArray<TUnk7F20E260 *>::Iterator it = m_oVector24.Begin(); it != m_oVector24.End(); ++it) {
        (*it)->RemoveFromParent();
        delete *it;
    }
    // DUMMYLOCAL: verified with a file-local ResetArray(array, 0) helper
    // (FreeData, then a dead `if (capacity > 0)` allocation) for both arrays:
    // its 0 stays in a saved register across TFree (li r28,0 before the
    // call; here li r9,0 after it). Rejected in review as a disguised dummy.
    m_oVector24.FreeData();
    m_pUnk20 = TNULL;

    for (TArray<TextPair>::Iterator it = m_oVector38.Begin(); it != m_oVector38.End(); ++it) {
        if (it->m_pText) {
            it->m_pText->RemoveFromParent();
            delete it->m_pText;
            it->m_pText = TNULL;
        }
        if (it->m_pShadow) {
            it->m_pShadow->RemoveFromParent();
            delete it->m_pShadow;
            it->m_pShadow = TNULL;
        }
    }
    m_oVector38.FreeData();
    m_pPair34 = TNULL;
}

TBOOL TUnk7F018898::Show()
{
    // An enemy's ANTCharEntity part is 0x10 bytes into it; the original
    // converts without a null test.
    if (m_pUnk1C->Unk7F0846BC()) {
        AEnemy *pEnemy = (AEnemy *)((TUINT8 *)m_pUnk1C - 0x10);
        if (pEnemy->Unk7F0C0800() == TTRUE)
            Unk7F0181B0(1);
    }
    const TClass *pClass = &AFriendEntity::ms_oClass;
    if (m_pUnk1C->GetClass()->IsA(pClass) == TTRUE &&
        m_pUnk1C->Unk7F084614() == 1 && m_pUnk1C->Unk7F084688() == 0)
        Unk7F0181B0(1);
    m_bCurrentlyVisible = TTRUE;
    return TTRUE;
}

void TUnk7F018898::Hide()
{
    Unk7F0181B0(0);
    m_bCurrentlyVisible = TFALSE;
}

void TUnk7F018898::Unk7F0181B0(TINT a_iUnk)
{
    m_iUnk18 = a_iUnk;
    if (a_iUnk == 1) {
        if (m_pUnk20 && m_pUnk20->IsVisible() == TFALSE)
            m_pUnk20->Show();
        if (m_pPair34) {
            if (m_pPair34->m_pText->IsVisible() == TFALSE)
                m_pPair34->m_pText->Show();
            if (m_pPair34->m_pShadow->IsVisible() == TFALSE)
                m_pPair34->m_pShadow->Show();
        }
        if (TUnk7F015928::IsSingletonCreated() == TTRUE)
            TUnk7F015928::ms_pSingleton->m_iUnk4 = TTRUE;
    } else {
        if (m_pUnk20 && m_pUnk20->IsVisible() == TTRUE)
            m_pUnk20->SetFlag(1, TFALSE);
        if (m_pPair34) {
            if (m_pPair34->m_pText->IsVisible() == TTRUE)
                m_pPair34->m_pText->SetFlag(1, TFALSE);
            if (m_pPair34->m_pShadow->IsVisible() == TTRUE)
                m_pPair34->m_pShadow->SetFlag(1, TFALSE);
        }
        if (TUnk7F015928::IsSingletonCreated() == TTRUE)
            TUnk7F015928::ms_pSingleton->m_iUnk4 = TFALSE;
    }
}

void TUnk7F018898::Update(TFLOAT a_fDeltaTime)
{
}

void TUnk7F018898::Unk7F0192B0(const TCHAR *a_szName, TINT a_iX, TINT a_iY)
{
    TUnk7F2AECAC *pSection = T2GUITextureSectionManager::GetTextureSection(a_szName);
    TUnk7F20E260 *pPicture = new TUnk7F20E260();
    pPicture->Unk7F20E338((TFLOAT)(pSection->m_iUnk10 - pSection->m_iUnk08),
                          (TFLOAT)(pSection->m_iUnk14 - pSection->m_iUnk0C));
    pPicture->Unk7F20E35C(pSection);
    pPicture->m_uiUnk44 = 1;
    pPicture->SetFlag(1, TFALSE);
    pPicture->RemoveFromParent();
    pPicture->SetAttachment(0, 0);
    TUnkGUIElement *pRoot = TUnk80195DE0::ms_pSingleton->m_pUnk28;
    pRoot->AddChildTail(pPicture);
    TFLOAT fRootW, fRootH;
    pRoot->GetDimensions(fRootW, fRootH);
    pPicture->Unk7F2AC944((TFLOAT)((TINT)fRootW - a_iX), (TFLOAT)a_iY, 0.0f);
    m_oVector24.Push(pPicture);
}

void TUnk7F018898::Unk7F019540(TINT a_iIndex)
{
    if (a_iIndex == m_iUnk74)
        return;
    if (m_pUnk20 && m_pUnk20->IsVisible() == TTRUE)
        m_pUnk20->SetFlag(1, TFALSE);
    m_iUnk74 = a_iIndex;
    if (a_iIndex == -1)
        m_pUnk20 = TNULL;
    else
        m_pUnk20 = m_oVector24[a_iIndex];
    if (m_iUnk18 && m_pUnk20)
        m_pUnk20->Show();
}

void TUnk7F018898::Unk7F019610(const TWCHAR *a_wszText, T2GUIFont *a_pFont, TINT a_iX, TINT a_iY,
                                TINT a_iShadowX, TINT a_iShadowY)
{
    TextPair oPair;
    oPair.m_pText = new TUnk7F038DD8();
    TFLOAT fWidth = a_pFont->GetTextWidth(a_wszText, 1.0f);
    oPair.m_pText->Unk7F038E74(a_pFont, a_wszText, fWidth);
    oPair.m_pText->SetEnabled(TTRUE);
    oPair.m_pText->m_uiUnk44 = 1;
    oPair.m_pText->SetFlag(1, TFALSE);

    oPair.m_pShadow = new TUnk7F038DD8();
    oPair.m_pShadow->Unk7F038E74(a_pFont, a_wszText, fWidth);
    oPair.m_pShadow->m_oText.m_iUnk3C = 0xFF;
    TFLOAT fZ = 0.0f;
    oPair.m_pShadow->SetEnabled(TTRUE);
    oPair.m_pShadow->m_uiUnk44 = 1;
    oPair.m_pShadow->SetFlag(1, TFALSE);

    oPair.m_pShadow->RemoveFromParent();
    TUnkGUIElement *pParent = TUnk80195DE0::ms_pSingleton->m_pUnk28;
    oPair.m_pShadow->SetAttachment(0, 0);
    pParent->AddChildTail(oPair.m_pShadow);
    oPair.m_pText->RemoveFromParent();
    TUnkGUIElement *pRoot = TUnk80195DE0::ms_pSingleton->m_pUnk28;
    oPair.m_pText->SetAttachment(0, 0);
    pRoot->AddChildTail(oPair.m_pText);

    TFLOAT fRootW, fRootH;
    pRoot->GetDimensions(fRootW, fRootH);
    TINT iX = (TINT)fRootW - a_iX;
    oPair.m_pText->Unk7F2AC944((TFLOAT)iX - fWidth, (TFLOAT)a_iY, fZ);
    oPair.m_pShadow->Unk7F2AC944((TFLOAT)(iX + a_iShadowX) - fWidth, (TFLOAT)(a_iY + a_iShadowY), fZ);
    m_oVector38.Push(oPair);
}

void TUnk7F018898::Unk7F0199BC(TINT a_iIndex)
{
    if (a_iIndex == m_iUnk78)
        return;
    if (m_pPair34) {
        if (m_pPair34->m_pShadow->IsVisible() == TTRUE)
            m_pPair34->m_pShadow->SetFlag(1, TFALSE);
        if (m_pPair34->m_pText->IsVisible() == TTRUE)
            m_pPair34->m_pText->SetFlag(1, TFALSE);
    }
    m_iUnk78 = a_iIndex;
    if (a_iIndex == -1)
        m_pPair34 = TNULL;
    else
        m_pPair34 = &m_oVector38[a_iIndex];
    if (m_iUnk18 && m_pPair34) {
        if (m_pPair34->m_pShadow->IsVisible() == TFALSE)
            m_pPair34->m_pShadow->Show();
        if (m_pPair34->m_pText->IsVisible() == TFALSE)
            m_pPair34->m_pText->Show();
    }
}

// TUnk7F01C4FC's function at 0x7F019B70 (its class is declared in
// game/ALetterBoxHudElement.h, with the label).
TBOOL TUnk7F01C4FC::Unk7F019B70()
{
    return TUnk7F0115C4::ms_pSingleton->GetUnk()->IsA(&ASSeqState::ms_oClass) == TFALSE;
}

void *TUnk7F018898::Unk7F019BCC()
{
    return (void *)(TUINT)m_iUnk18;
}
