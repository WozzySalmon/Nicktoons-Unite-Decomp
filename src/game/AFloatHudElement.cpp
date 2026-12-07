// Unit 0x7F018898-0x7F01C4FC: the floating score HUD elements.
// The classes are in include/game/AFloatHudElement.h.
#include <new>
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

// The 1.0f the score-text width function reads by address.
static const TFLOAT s_f_800466DC = 1.0f;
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

void TUnk7F018898::Update(TFLOAT a_fDeltaTime)
{
}

void *TUnk7F018898::Unk7F019BCC()
{
    return (void *)(TUINT)m_iUnk18;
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

TUnk7F019BD4::TUnk7F019BD4(void *a_pUnk)
    : TUnk7F017890(a_pUnk)
{
    m_iUnkD0 = 1;
    m_iUnkD4 = 1;
    m_iUnkD8 = -1;

    // The record is passed on before its members are set, so OnAttach makes
    // nothing: the loops below make the four pictures and texts.
    TUnk8019565C00 *pBlock = TUnk8019565C::ms_pSingleton->m_pUnk18;
    TUnk24 oRecord;
    oRecord.m_p1C = TNULL;
    oRecord.m_p20 = TNULL;
    oRecord.m_p04 = TNULL;
    oRecord.m_p0C = TNULL;
    oRecord.m_p10 = TNULL;
    oRecord.m_p14 = TNULL;
    oRecord.m_p18 = TNULL;
    oRecord.m_p08 = TNULL;
    oRecord.m_p00 = TNULL;
    m_p8C = pBlock->m_pUnk00;
    m_p90 = pBlock->m_pUnk04;
    Unk7F018998(oRecord);
    oRecord.m_p0C = pBlock->m_pUnk08;
    oRecord.m_p10 = pBlock->m_pUnk0C;
    oRecord.m_p14 = oRecord.m_p18 = pBlock->m_pUnk14;
    oRecord.m_p08 = TUnk801956C4::ms_pValue;
    oRecord.m_p00 = T2Locale::ms_pSingleton->GetString(0xEF);

    TUnk8019565C00 *pCrocker = TUnk8019565C::ms_pSingleton->m_pUnk14;
    TUnk8019565C00 *pVlad = TUnk8019565C::ms_pSingleton->m_pUnk08;
    TUnk8019565C00 *pPlankton = TUnk8019565C::ms_pSingleton->m_pUnk10;
    for (TINT i = 0; i <= 3; i++) {
        const TCHAR *szName = TNULL;
        TINT iX = 0;
        TINT iY = 0;
        switch (i) {
        case 0:
            szName = "Vlad";
            iX = (TINT)pBlock->m_pUnk20;
            iY = (TINT)pVlad->m_pUnk24;
            break;
        case 1:
            szName = "Calamidus";
            iX = (TINT)pBlock->m_pUnk20;
            iY = (TINT)pBlock->m_pUnk24;
            break;
        case 2:
            szName = "Crocker";
            iX = (TINT)pBlock->m_pUnk20;
            iY = (TINT)pCrocker->m_pUnk24;
            break;
        case 3:
            szName = "Plankton";
            iX = (TINT)pBlock->m_pUnk20;
            iY = (TINT)pPlankton->m_pUnk24;
            break;
        }
        if (szName)
            Unk7F0192B0(szName, iX, iY);
    }

    T2GUIFont *pFont = (T2GUIFont *)TUnk801956C4::ms_pValue;
    TINT iTextX = (TINT)pBlock->m_pUnk08 - (TINT)pFont->GetTextWidth(T2Locale::ms_pSingleton->GetString(0xEF), 1.0f);
    for (TINT j = 0; j <= 3; j++) {
        const TWCHAR *wszText = TNULL;
        T2GUIFont *pTextFont = TNULL;
        TINT iX = 0;
        TINT iY = 0;
        TINT iShadowX = 0;
        TINT iShadowY = 0;
        switch (j) {
        case 0:
            wszText = T2Locale::ms_pSingleton->GetString(0xEA);
            pTextFont = (T2GUIFont *)TUnk801956C4::ms_pValue;
            iX = iTextX;
            iY = (TINT)pBlock->m_pUnk0C;
            iShadowX = (TINT)pBlock->m_pUnk10;
            iShadowY = (TINT)pBlock->m_pUnk14;
            break;
        case 1:
            wszText = T2Locale::ms_pSingleton->GetString(0xEF);
            pTextFont = (T2GUIFont *)TUnk801956C4::ms_pValue;
            iX = iTextX;
            iY = (TINT)pBlock->m_pUnk0C;
            iShadowX = (TINT)pBlock->m_pUnk10;
            iShadowY = (TINT)pBlock->m_pUnk14;
            break;
        case 2:
            wszText = T2Locale::ms_pSingleton->GetString(0xED);
            pTextFont = (T2GUIFont *)TUnk801956C4::ms_pValue;
            iX = iTextX;
            iY = (TINT)pBlock->m_pUnk0C;
            iShadowX = (TINT)pBlock->m_pUnk10;
            iShadowY = (TINT)pBlock->m_pUnk14;
            break;
        case 3:
            wszText = T2Locale::ms_pSingleton->GetString(0xEC);
            pTextFont = (T2GUIFont *)TUnk801956C4::ms_pValue;
            iX = iTextX;
            iY = (TINT)pBlock->m_pUnk0C;
            iShadowX = (TINT)pBlock->m_pUnk10;
            iShadowY = (TINT)pBlock->m_pUnk14;
            break;
        }
        if (wszText)
            Unk7F019610(wszText, pTextFont, iX, iY, iShadowX, iShadowY);
    }
}

TUnk7F019BD4::~TUnk7F019BD4()
{
}

void TUnk7F019BD4::Unk7F019ED0(TINT a_iIndex)
{
    if (a_iIndex == -1)
        return;
    if (a_iIndex >= -1) {
        if (a_iIndex < 4) {
            Unk7F019540(a_iIndex);
            Unk7F0199BC(a_iIndex);
        }
    }
}

void TUnk7F019BD4::Update(TFLOAT a_fDeltaTime)
{
    TFLOAT fSpeed = 6.0f;
    TFLOAT fMinSpeed = 1.5f;
    TFLOAT fSpeedUpTime = 1.0f;
    TFLOAT fSlowDownTime = 2.5f;
    if (m_iUnkD0 != m_iUnkD4) {
        // The empty case 1 gives the original's compare order.
        switch (m_iUnkD0) {
        case 1:
            break;
        case 2:
            m_fUnkC8 = 0.0f;
            m_fUnkCC = 0.0f;
            m_fUnkC4 = (TFLOAT)m_iUnkD8;
            break;
        case 3:
            m_fUnkCC = 0.0f;
            break;
        }
        m_iUnkD4 = m_iUnkD0;
    }

    // Calamitous's current character (m_pUnk88 is his ANTCharEntity part):
    // this element's pictures have characters 1 and 3 the other way round.
    TINT iCharacter;
    switch (((ACalamitous *)((TUINT8 *)m_pUnk88 - 0x10))->m_iUnk41C) {
    case 3:
        iCharacter = 1;
        break;
    case 1:
        iCharacter = 3;
        break;
    case 0:
        iCharacter = 0;
        break;
    case 2:
        iCharacter = 2;
        break;
    default:
        iCharacter = -1;
        break;
    }

    switch (m_iUnkD0) {
    case 1:
        m_iUnkD8 = iCharacter;
        break;
    case 2:
        m_fUnkC8 += a_fDeltaTime * fSpeed / fSpeedUpTime;
        if (!(m_fUnkC8 <= fSpeed))
            m_fUnkC8 = fSpeed;
        Unk7F01A148(a_fDeltaTime);
        break;
    case 3:
        m_fUnkC8 -= a_fDeltaTime * fSpeed / fSlowDownTime;
        if (!(m_fUnkC8 >= fMinSpeed))
            m_fUnkC8 = fMinSpeed;
        Unk7F01A148(a_fDeltaTime);
        if (m_fUnkC8 == fMinSpeed && m_iUnkD8 == iCharacter)
            m_iUnkD0 = 1;
        break;
    }
    Unk7F019ED0(m_iUnkD8);
    TUnk7F017890::Update(a_fDeltaTime);
}

void TUnk7F019BD4::Unk7F01A118()
{
    if (m_iUnkD0 == 1)
        m_iUnkD0 = 2;
}

void TUnk7F019BD4::Unk7F01A130()
{
    if (m_iUnkD0 == 2)
        m_iUnkD0 = 3;
}

void TUnk7F019BD4::Unk7F01A148(TFLOAT a_fDeltaTime)
{
    m_fUnkC4 += m_fUnkC8 * a_fDeltaTime;
    if (!(m_fUnkC4 < 4.0f)) {
        do {
            m_fUnkC4 -= 4.0f;
        } while (m_fUnkC4 >= 4.0f);
    }
    m_iUnkD8 = (TINT)m_fUnkC4;
}

TUnk801959B8::TUnk801959B8()
    : AHudElement(0x100), m_iUnk18(0), m_pUnk1C(TNULL), m_pUnk20(TNULL), m_pUnk24(TNULL)
{
    m_iUnk5C = 0;
    m_fUnk60 = 0.0f;
    m_iUnkE4 = 0;
    m_vUnkE8.x = 0.0f;
    m_iUnkF0 = 0;
    m_pUnk28 = TNULL;
    m_vUnkE8.y = 0.0f;
    m_pUnk2C = TNULL;
    Unk7F0124B0(m_wszText, 0x40, 0x5E, PPropertyValue(0));
}

TUnk801959B8::~TUnk801959B8()
{
}

TBOOL TUnk801959B8::OnAttach()
{
    m_oStyle.m_pFont = (T2GUIFont *)TUnk801956C4::ms_pValue;

    m_pUnk28 = new TUnk7F2AE940();
    m_pUnk28->SetFont(m_oStyle.m_pFont, m_oStyle.m_pFont->GetTextWidth(m_wszText, 1.0f));
    m_pUnk28->SetText(m_wszText);
    m_pUnk28->SetFlag(1, TFALSE);

    m_pUnk2C = new TUnk7F2AE940();
    m_pUnk2C->SetFont(m_oStyle.m_pFont, m_oStyle.m_pFont->GetTextWidth(m_wszText, 1.0f));
    m_pUnk2C->SetText(m_wszText);
    m_pUnk2C->m_iUnk3C = 0xFF;
    TFLOAT fZero = 0.0f;
    m_pUnk2C->SetFlag(1, TFALSE);

    m_pUnk20 = new TUnk7F2AE5C0();
    m_pUnk20->Unk7F2AE640(1.0f, 1.0f);
    m_pUnk20->SetFlag(1, TFALSE);

    TUnk7F2AECAC *pSection = T2GUITextureSectionManager::GetTextureSection("TickBit");
    m_pUnk24 = new TUnk7F20E260();
    m_pUnk24->Unk7F20E338((TFLOAT)(pSection->m_iUnk10 - pSection->m_iUnk08),
                          (TFLOAT)(pSection->m_iUnk14 - pSection->m_iUnk0C));
    m_pUnk24->SetAttachment(3, 5);
    m_pUnk24->Unk7F20E35C(pSection);
    TFLOAT fScale = 1.75f;
    m_pUnk24->SetFlag(1, TFALSE);
    m_pUnk24->m_fUnk84 = TUnk8019565C::ms_pSingleton->m_pUnk24->m_fUnk00;
    m_pUnk24->m_fUnk80 = TUnk8019565C::ms_pSingleton->m_pUnk24->m_fUnk04;
    T2GUITransform &rTransform = m_pUnk24->m_oTransform;
    T2GUITransform oScale;
    oScale.m_aVectors[0].x = fScale;
    oScale.m_aVectors[0].y = fZero;
    oScale.m_aVectors[1].x = fZero;
    oScale.m_aVectors[1].y = fScale;
    oScale.m_aVectors[2].x = fZero;
    oScale.m_aVectors[2].y = fZero;
    rTransform.PreMultiply(oScale);

    m_pUnk2C->RemoveFromParent();
    m_pUnk2C->SetAttachment(3, 3);
    m_pUnk28->RemoveFromParent();
    TUnkGUIElement *pRoot = TUnk80195DE0::ms_pSingleton->m_pUnk28;
    m_pUnk28->SetAttachment(3, 3);
    m_pUnk20->RemoveFromParent();
    m_pUnk20->SetAttachment(2, 2);

    m_pUnk1C = new TUnk7F2AE5C0();
    TFLOAT fWidth, fHeight;
    Unk7F01B0E8(fWidth, fHeight);
    m_pUnk1C->Unk7F2AE640(fWidth, fHeight);
    m_pUnk1C->Show();
    m_pUnk1C->SetAttachment(2, 2);
    m_pUnk1C->m_iUnk3C = 0;
    m_pUnk1C->AddChildTail(m_pUnk20);
    m_pUnk1C->AddChildTail(m_pUnk2C);
    m_pUnk1C->AddChildTail(m_pUnk28);
    m_pUnk20->AddChildTail(m_pUnk24);
    pRoot->AddChildTail(m_pUnk1C);
    m_pUnk2C->Unk7F2AC944((TFLOAT)m_oStyle.m_iX, (TFLOAT)m_oStyle.m_iY, fZero);

    m_pUnk1C->m_oTransform.GetTranslation(m_vUnkE8);
    return TTRUE;
}

void TUnk801959B8::Unk7F01A8DC(TINT a_iValue)
{
    if (m_pUnk28 && m_pUnk2C && m_pUnk20) {
        m_iUnk18 = a_iValue;
        if (a_iValue == 1) {
            m_pUnk20->Show();
            m_pUnk28->Show();
            m_pUnk2C->Show();
        } else {
            if (m_pUnk20->IsVisible() == TTRUE)
                m_pUnk20->SetFlag(1, TFALSE);
            if (m_pUnk28->IsVisible() == TTRUE)
                m_pUnk28->SetFlag(1, TFALSE);
            if (m_pUnk2C->IsVisible() == TTRUE)
                m_pUnk2C->SetFlag(1, TFALSE);
        }
    }
}

void TUnk801959B8::Unk7F01AA38(TINT a_iValue)
{
    m_iUnkF0 = a_iValue;
    if (a_iValue == 1) {
        m_pUnk28->SetFlag(1, TFALSE);
        m_pUnk2C->SetFlag(1, TFALSE);
    } else if (m_pUnk20 && m_pUnk20->IsVisible() == TTRUE) {
        m_pUnk28->Show();
        m_pUnk2C->Show();
    }
    m_pUnk24->SetFlag(1, a_iValue);
}

TBOOL TUnk801959B8::Show()
{
    Unk7F01A8DC(1);
    TUnk7F015928::ms_pSingleton->m_iUnk8 = 1;
    if (m_iUnkF0 == 1)
        Unk7F01AA38(1);
    m_bCurrentlyVisible = TTRUE;
    return TTRUE;
}

void TUnk801959B8::Hide()
{
    Unk7F01A8DC(0);
    TUnk7F015928::ms_pSingleton->m_iUnk8 = 0;
    TUnk80195958::ms_pSingleton->m_HUDParams.SetFlags(TUnk80195958::ms_pSingleton->m_HUDParams.m_uiFlags & 0xFFFFFEFF);
    if (m_pUnk24 != TNULL) {
        TINT iSaved = m_iUnkF0;
        Unk7F01AA38(0);
        m_iUnkF0 = iSaved;
    }
    m_bCurrentlyVisible = TFALSE;
}

void TUnk801959B8::Unk7F01AB14(TINT a_iValue)
{
    m_iUnk5C = a_iValue;
    m_fUnk60 = TUnk8019565C::ms_pSingleton->m_pUnk24->m_fUnk00;
    if (m_pUnk24)
        m_pUnk24->Unk14(a_iValue, 0, 1);
}

void TUnk801959B8::Unk7F01AB70(TFLOAT a_fDeltaTime)
{
    TUINT32 uiCountColour = m_pUnk28->m_iUnk3C;
    TINT iMax = 0xFF;
    TFLOAT fMax = (TFLOAT)iMax;
    TFLOAT fAlpha = (TFLOAT)(TINT)(uiCountColour & 0xFF) / fMax;
    TFLOAT fCountRed = (TFLOAT)(TINT)(uiCountColour >> 24) / fMax;
    TFLOAT fShadowRed = (TFLOAT)(TINT)((TUINT32)m_pUnk2C->m_iUnk3C >> 24) / fMax;
    TFLOAT fBackRed = (TFLOAT)(TINT)((TUINT32)m_pUnk20->m_iUnk3C >> 24) / fMax;
    fAlpha -= a_fDeltaTime * TUnk8019565C::ms_pSingleton->m_pUnk24->m_fUnk04;
    TMath::Clip(fAlpha, 0.0f, 1.0f);
    if (!(fAlpha > 0.0f)) {
        m_iUnk5C = 0;
        Hide();
        return;
    }

    TINT iCountRed = (TINT)(fCountRed * fMax);
    TINT iAlpha = (TINT)(fAlpha * fMax);
    TINT iShadowRed = (TINT)(fShadowRed * fMax);
    TINT iBackRed = (TINT)(fBackRed * fMax);
    m_pUnk20->m_iUnk3C = (iBackRed << 24) | (iBackRed << 16) | (iBackRed << 8) | iAlpha;
    m_pUnk28->m_iUnk3C = (iCountRed << 24) | (iCountRed << 16) | (iCountRed << 8) | iAlpha;
    m_pUnk2C->m_iUnk3C = (iShadowRed << 24) | (iShadowRed << 16) | (iShadowRed << 8) | iAlpha;
}

void TUnk801959B8::Unk7F01AD98(const TWCHAR *a_wszText)
{
    m_pUnk28->SetText(a_wszText);
    m_pUnk2C->SetText(a_wszText);
    m_pUnk28->SetLayoutWidth(m_oStyle.m_pFont->GetTextWidth(a_wszText, 1.0f));
    m_pUnk2C->SetLayoutWidth(m_oStyle.m_pFont->GetTextWidth(a_wszText, 1.0f));
}

void TUnk801959B8::Update(TFLOAT a_fDeltaTime)
{
    if (m_iUnk18 != 1)
        return;
    TBOOL bRaised = TUnk7F015928::ms_pSingleton->m_iUnk4 == 1 && TUnk7F015928::ms_pSingleton->m_iUnk8 == 1;
    if (bRaised == TTRUE) {
        m_pUnk1C->m_oTransform.SetTranslation(m_vUnkE8.x, m_vUnkE8.y + TUnk8019565C::ms_pSingleton->m_pUnk24->m_fUnk08);
    } else {
        m_pUnk1C->m_oTransform.SetTranslation(m_vUnkE8.x, m_vUnkE8.y);
    }
    if (!(m_fUnk60 < 0.0f)) {
        m_fUnk60 -= a_fDeltaTime;
        if (m_fUnk60 >= 0.0f)
            return;
    }
    if (m_iUnk5C == 1)
        Unk7F01AB70(a_fDeltaTime);
}

void TUnk801959B8::Unk7F01AEE8()
{
    TUnk80195958::ms_pSingleton->m_HUDParams.SetFlags(TUnk80195958::ms_pSingleton->m_HUDParams.m_uiFlags | 0x100);
    if (TUnk80195D08::IsSingletonCreated() == TTRUE) {
        m_iUnkE4 = TUnk80195D08::ms_pSingleton->Unk7F1C5084();
        Unk7F0124B0(m_wszText, 0x40, 0x5E, PPropertyValue(m_iUnkE4));
        Unk7F01AD98(m_wszText);
        m_oStyle.m_pUnk08 = TUnk80195D08::ms_pSingleton->Unk7F1C5104();
        m_oStyle.m_uiColour = TUnk80195D08::ms_pSingleton->Unk7F1C5268();
        if (m_oStyle.m_pUnk08) {
            m_pUnk20->Unk7F2AE640((TFLOAT)(m_oStyle.m_pUnk08->m_iUnk10 - m_oStyle.m_pUnk08->m_iUnk08),
                                  (TFLOAT)(m_oStyle.m_pUnk08->m_iUnk14 - m_oStyle.m_pUnk08->m_iUnk0C));
            m_pUnk20->Unk7F2AE710(m_oStyle.m_pUnk08);
        }
        if (m_pUnk28 && m_pUnk2C)
            m_pUnk28->m_iUnk3C = m_oStyle.m_uiColour;
        Unk7F01B090();
        m_pUnk20->SetAlpha(1.0f);
        m_pUnk28->SetAlpha(1.0f);
        m_pUnk2C->SetAlpha(1.0f);
        if (m_pUnk24)
            m_pUnk24->m_oPicture.SetAlpha(1.0f);
        m_iUnk5C = 0;
        m_fUnk60 = 0.0f;
    }
}

void TUnk801959B8::Unk7F01B0E8(TFLOAT &a_rfX, TFLOAT &a_rfY)
{
    TFLOAT fX1, fY1, fX2, fY2;
    m_pUnk28->GetDimensions(fX1, fY1);
    ((TUnk7F2AE940 *)m_pUnk20)->GetDimensions(fX2, fY2);
    a_rfX = fX1 + fX2 + 4.0f;
    a_rfY = fY2;
}

void TUnk801959B8::Unk7F01B090()
{
    TFLOAT fWidth, fHeight;
    Unk7F01B0E8(fWidth, fHeight);
    m_pUnk1C->SetDimensions(fWidth, fHeight);
}

void TUnk801959B8::OnDetach()
{
    if (m_pUnk24) {
        m_pUnk24->RemoveFromParent();
        delete m_pUnk24;
        m_pUnk24 = TNULL;
    }
    if (m_pUnk20) {
        m_pUnk20->RemoveFromParent();
        delete m_pUnk20;
        m_pUnk20 = TNULL;
    }
    if (m_pUnk28) {
        m_pUnk28->RemoveFromParent();
        delete m_pUnk28;
        m_pUnk28 = TNULL;
    }
    if (m_pUnk2C) {
        m_pUnk2C->RemoveFromParent();
        delete m_pUnk2C;
        m_pUnk2C = TNULL;
    }
    if (m_pUnk1C) {
        m_pUnk1C->RemoveFromParent();
        delete m_pUnk1C;
        m_pUnk1C = TNULL;
    }
}

// The record and the rectangle go through by-value copies, as if passed to
// inline setters.
static inline void SetRecord(TUnk7F016E88 *a_pBar, TUnk24 a_oRecord)
{
    a_pBar->Unk7F018998(a_oRecord);
}

static inline void SetRect(TUnk7F016E88 *a_pBar, TUnk7F016E88Rect a_oRect)
{
    a_pBar->m_oRectA8 = a_oRect;
}

TUnk7F01B184::TUnk7F01B184(ANTWorldEntity *a_pOwner)
    : TUnk7F016E88(a_pOwner)
{
    TUnk24 oRecord;
    TUnk8019565C00 *pUnk = TUnk8019565C::ms_pSingleton->m_pUnk14;
    oRecord.m_p1C = pUnk->m_pUnk20;
    oRecord.m_p20 = pUnk->m_pUnk24;
    oRecord.m_p0C = pUnk->m_pUnk08;
    oRecord.m_p10 = pUnk->m_pUnk0C;
    oRecord.m_p14 = pUnk->m_pUnk10;
    oRecord.m_p18 = pUnk->m_pUnk14;
    oRecord.m_p08 = TUnk801956C4::ms_pValue;
    oRecord.m_p00 = T2Locale::ms_pSingleton->GetString(0xED);
    oRecord.m_p04 = "Crocker";
    SetRecord(this, oRecord);
    TUnk7F016E88Rect oRect;
    oRect.m_iX = (TINT)pUnk->m_pUnk00;
    oRect.m_iY = (TINT)pUnk->m_pUnk04;
    oRect.m_iWidth = (TINT)pUnk->m_pUnk18;
    oRect.m_iHeight = (TINT)pUnk->m_pUnk14;
    SetRect(this, oRect);
}

TUnk7F01B184::~TUnk7F01B184()
{
}

TUnk7F01B398::TUnk7F01B398(ANTWorldEntity *a_pOwner)
    : TUnk7F016E88(a_pOwner)
{
    TUnk24 oRecord;
    TUnk8019565C00 *pUnk = TUnk8019565C::ms_pSingleton->m_pUnk0C;
    oRecord.m_p1C = pUnk->m_pUnk20;
    oRecord.m_p20 = pUnk->m_pUnk24;
    oRecord.m_p0C = pUnk->m_pUnk08;
    oRecord.m_p10 = pUnk->m_pUnk0C;
    oRecord.m_p14 = pUnk->m_pUnk10;
    oRecord.m_p18 = pUnk->m_pUnk14;
    oRecord.m_p08 = TUnk801956C4::ms_pValue;
    oRecord.m_p00 = T2Locale::ms_pSingleton->GetString(0xEE);
    oRecord.m_p04 = "FleeBot";
    SetRecord(this, oRecord);
    TUnk7F016E88Rect oRect;
    oRect.m_iX = (TINT)pUnk->m_pUnk00;
    oRect.m_iY = (TINT)pUnk->m_pUnk04;
    oRect.m_iWidth = (TINT)pUnk->m_pUnk18;
    oRect.m_iHeight = (TINT)pUnk->m_pUnk14;
    SetRect(this, oRect);
}

TUnk7F01B398::~TUnk7F01B398()
{
}

AFloatHudElement::AFloatHudElement()
    : AHudElement(0x10)
    , m_pFont(TNULL)
    , m_oVector61C(10, 0)
    , m_iUnk62C(0)
    , m_oVector650(10, 0)
    , m_iUnk660(0)
{
}

AFloatHudElement::~AFloatHudElement()
{
    m_oListener.Disconnect();
}

TBOOL AFloatHudElement::OnAttach()
{
    m_oVector61C.SetNumElements(64);
    m_oVector650.SetNumElements(64);
    for (TINT i = 0; i < 64; i++)
        m_oFree.InsertHead(new AFloatHudEntry);
    TPString8Pool *pPool = TUnk80196050::GetTPString8Pool();
    m_pFont = TGUIManager::ms_pSingleton->FindFont(TPString8::Create(pPool, "Speechfont_10pt"));
    return TTRUE;
}

void AFloatHudElement::OnDetach() {}

TBOOL AFloatHudElement::Show()
{
    m_oListener.Connect(&((TUnk801956D8 *)TUnk801956D8::ms_pSingleton)->m_pUnk4->m_oUnkC0,
                        this, Unk7F01BC78, 0);
    m_bCurrentlyVisible = TTRUE;
    return TTRUE;
}

void AFloatHudElement::Hide()
{
    m_oListener.Disconnect();
    m_bCurrentlyVisible = TFALSE;
}

void AFloatHudElement::Reset()
{
    Unk7F01BB5C();
}

TBOOL AFloatHudElement::Unk7F01BC78(void *a_pCaller, void *a_pOwner, void *a_pData)
{
    return ((AFloatHudElement *)a_pCaller)->Unk7F01BC98(a_pOwner, a_pData);
}

void AFloatHudElement::Unk7F01BB5C()
{
    if (m_oShown.IsEmpty())
        return;
    while (!m_oShown.IsEmpty())
        m_oFree.InsertTail(m_oShown.RemoveHead());
    m_oVector61C.SetSize(0);
    m_iUnk62C = 0;
}

// Near miss (93 vs 94 instructions): the original copies `this` back into r3
// for the Unk7F01BE10 call (`mr r3, r29`); ProDG reuses the incoming r3 here.
TBOOL AFloatHudElement::Unk7F01BC98(void *a_pOwner, void *a_pData)
{
    if (*(TINT *)a_pData == 0 && m_bForceHide != TTRUE) {
        Unk7F01BE10();
        // Draws the numbers of both sorted lists, the farthest first.
        TINT i = m_iUnk62C - 1;
        TINT j = m_iUnk660 - 1;
        while (i >= 0 || j >= 0) {
            AFloatHudItem *pItem;
            if (i < 0) {
                pItem = m_oVector650[j];
                j--;
            } else if (j < 0) {
                pItem = m_oVector61C[i];
                i--;
            } else {
                AFloatHudItem *pFirst = m_oVector61C[i];
                AFloatHudItem *pSecond = m_oVector650[j];
                if (!(pFirst->m_fDistanceSq <= pSecond->m_fDistanceSq)) {
                    pItem = pFirst;
                    i--;
                } else {
                    pItem = pSecond;
                    j--;
                }
            }
            TGUIRectangle oRect(pItem->m_iX, pItem->m_iY, 0, 0);
            ((TGUIScreen *)a_pOwner)->m_pDisplayContext->DrawLabel(&oRect, m_pFont, pItem->m_oColour,
                                                                   (const TWCHAR *)pItem->m_pUnkC);
        }
        m_oVector61C.Clear();
        m_iUnk62C = 0;
    }
    return TTRUE;
}

static inline TVector3 GetRow3(TMatrix44 &a_rMatrix, BASISVECTOR a_eRow)
{
    return a_rMatrix.AsBasisVector4(a_eRow).AsVector3();
}

// Moves the shown numbers up and counts their time down (freeing the ones
// whose time is up), then sorts the ones in front of the camera and within
// the fog distance into m_oVector650, nearest first, keeping at most 64.
void AFloatHudElement::Unk7F01BE10()
{
    TFLOAT fDeltaTime = TKernelInterface::ms_pSingleton->m_pScheduler->m_DeltaTime;
    if (g_oTheApp.m_unk78 == 1)
        fDeltaTime = 0.0f;

    TUnk7F055728 *pViewport = TUnk7F055728::ms_pSingleton;
    TFLOAT fMaxDistanceSq = pViewport->m_fUnk14 * pViewport->m_fUnk14;
    AFreeCamera *pCamera = TUnk7F01FCE8::GetSingleton()->GetUnk4();
    TVector3 vCameraPos = GetRow3(pCamera->GetMatrix(), BASISVECTOR_TRANSLATION);
    TVector3 vCameraDir = GetRow3(pCamera->GetMatrix(), BASISVECTOR_FORWARD);

    m_oVector650.Clear();
    m_iUnk660 = 0;

    TNodeList<AFloatHudEntry>::Iterator it = m_oShown.Begin();
    TNodeList<AFloatHudEntry>::Iterator itEnd = m_oShown.End();
    while (it != itEnd) {
        AFloatHudEntry *pEntry = it;
        it++;
        pEntry->m_vPosition.y += fDeltaTime * pEntry->m_fUnk34;
        pEntry->m_fUnk30 -= fDeltaTime;
        if (!(pEntry->m_fUnk30 > 0.0f)) {
            m_oShown.Remove(pEntry);
            m_oFree.InsertHead(pEntry);
            continue;
        }

        TVector3 vOffset = pEntry->GetPosition();
        vOffset.x -= vCameraPos.x;
        vOffset.y -= vCameraPos.y;
        vOffset.z -= vCameraPos.z;
        TFLOAT fDistanceSq = vOffset.MagnitudeSq();
        if (fDistanceSq > fMaxDistanceSq)
            continue;
        if (TVector3::DotProduct(vCameraDir, vOffset) <= 0.0f)
            continue;
        if (m_iUnk660 == 64) {
            if (m_oVector650[63]->m_fDistanceSq <= fDistanceSq)
                continue;
            m_oVector650.PopBack();
        }

        TVector3 vScreen = pEntry->GetPosition();
        pViewport->Unk7F0568A8(&vScreen);
        pEntry->m_fDistanceSq = fDistanceSq;
        pEntry->m_iX = (TINT16)vScreen.x;
        pEntry->m_iY = (TINT16)vScreen.y;
        pEntry->m_oColour.m_uiAlpha = (TUINT8)((1.0f - fDistanceSq / fMaxDistanceSq) * 255.0f);

        m_oVector650.Push(pEntry);
        m_iUnk660++;
    }
}

// TUnk7F01C4FC's function at 0x7F019B70 (its class is declared in
// game/ALetterBoxHudElement.h, with the label).
TBOOL TUnk7F01C4FC::Unk7F019B70()
{
    return TUnk7F0115C4::ms_pSingleton->GetUnk()->IsA(&ASSeqState::ms_oClass) == TFALSE;
}

TDEFINE_CLASS(AFloatHudElement, AHudElement, 0x10000, 4);
