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
#include "toshi/TScheduler.h"
#include "game/ASSeqState.h"

// The 1.0f the score-text width function reads by address.
static const TFLOAT s_f_800466DC = 1.0f;
#include "game/ASSeqState.h"
#include "toshi/TMemory.h"
#include "game/TUnk7F20E260.h"
#include "game/TUnk7F038DD8.h"
#include "game/T2GUITextureSectionManager.h"
#include "game/T2GUIFont.h"
#include "game/ACalamitous.h"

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
    // Not decompiled yet: the original is 0x30 bytes.
}

void TUnk7F019BD4::Unk7F019ED0(TINT a_iIndex)
{
    if (a_iIndex == -1)
        return;
    if (a_iIndex > -1) {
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
    : AHudElement(0x100)
{
    // Not decompiled yet: the original is 0xD4 bytes.
}

TUnk801959B8::~TUnk801959B8()
{
}

TBOOL TUnk801959B8::OnAttach()
{
    // Not decompiled yet: the original is 0x3D8 bytes.
}

void TUnk801959B8::Unk7F01A8DC(TINT a_iValue)
{
    // Not decompiled yet: the original is 0x15C bytes.
}

void TUnk801959B8::Unk7F01AA38(TINT a_iValue)
{
    // Not decompiled yet: the original is 0xDC bytes.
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
    // Not decompiled yet: the original is 0x5C bytes.
}

void TUnk801959B8::Unk7F01AB70(TFLOAT a_fDeltaTime)
{
    // Not decompiled yet: the original is 0x228 bytes.
}

void TUnk801959B8::Unk7F01AD98(void *a_pText)
{
    // Not decompiled yet: the original is 0x80 bytes.
}

void TUnk801959B8::Update(TFLOAT a_fDeltaTime)
{
    // Not decompiled yet: the original is 0xD0 bytes.
}

void TUnk801959B8::Unk7F01AEE8()
{
    // Not decompiled yet: the original is 0x1A8 bytes.
}

void TUnk801959B8::Unk7F01B0E8(TFLOAT &a_rfX, TFLOAT &a_rfY)
{
    TFLOAT fX1, fY1, fX2, fY2;
    ((TUnk7F2AE940 *)m_pUnk28)->GetDimensions(fX1, fY1);
    ((TUnk7F2AE940 *)m_pUnk20)->GetDimensions(fX2, fY2);
    a_rfX = fX1 + fX2 + 4.0f;
    a_rfY = fY2;
}

void TUnk801959B8::Unk7F01B090()
{
    // Not decompiled yet: the original is 0x58 bytes.
}

void TUnk801959B8::OnDetach()
{
    // Not decompiled yet: the original is 0x190 bytes.
}

TUnk7F01B184::TUnk7F01B184(ANTWorldEntity *a_pOwner)
    : TUnk7F016E88(a_pOwner)
{
    // Not decompiled yet: the original is 0x1E4 bytes.
}

TUnk7F01B184::~TUnk7F01B184()
{
}

TUnk7F01B398::TUnk7F01B398(ANTWorldEntity *a_pOwner)
    : TUnk7F016E88(a_pOwner)
{
    // Not decompiled yet: the original is 0x1E4 bytes.
}

TUnk7F01B398::~TUnk7F01B398()
{
}

AFloatHudElement::AFloatHudElement()
    : AHudElement(0x10)
{
    // Not decompiled yet: the original is 0xE0 bytes.
}

AFloatHudElement::~AFloatHudElement()
{
    // Not decompiled yet: the original is 0x184 bytes.
}

TBOOL AFloatHudElement::OnAttach()
{
    // Not decompiled yet: the original is 0x228 bytes.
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
    // Not decompiled yet: the original is 0x11C bytes.
}

TBOOL AFloatHudElement::Unk7F01BC98(void *a_pOwner, void *a_pData)
{
    // Not decompiled yet: the original is 0x178 bytes.
}

void AFloatHudElement::Unk7F01BE10()
{
    // Not decompiled yet: the original is 0x5FC bytes.
}

// TUnk7F01C4FC's function at 0x7F019B70 (its class is declared in
// game/ALetterBoxHudElement.h, with the label).
TBOOL TUnk7F01C4FC::Unk7F019B70()
{
    // Not decompiled yet: the original is 0x5C bytes.
}

TDEFINE_CLASS(AFloatHudElement, AHudElement, 0x10000, 4);
