// Unit 0x7F20EFA4-0x7F2107E0: TUnk7F20EFA4.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TMemory.h"
#include "toshi/TUtil.h"
#include "toshi/TColor.h"
#include "game/ALoadingScreenState.h"
#include "game/TUnk7F202744.h"
#include "game/TUnk7F2029D8.h"
#include "game/TUnk7F219FDC.h"
#include "game/TUnk7F20E260.h"
#include "game/TUnk7F20E4B0.h"
#include "game/TUnk7F203F38.h"
#include "game/TUnk7F204B5C.h"
#include "game/TUnk7F204C60.h"
#include "game/TUnk7F20A894.h"
#include "game/TUnk7F20B2E8.h"
#include "game/TUnk7F20C4B8.h"
#include "game/TUnk7F20B0CC.h"
#include "game/TUnk7F20CD9C.h"
#include "game/TUnk7F204E20.h"
#include "game/TUnk7F20E668.h"
#include "game/TUnk7F203B2C.h"
#include "game/TUnk7F20EFA4.h"
#include "game/TUnk7F2034D0.h"
#include "game/TUnk7F20BF94.h"
#include "game/ARandom.h"
#include "game/TUnk7F21171C.h"
#include "game/TUnk7F2132F0.h"
#include "toshi/TStringManager.h"
#include "game/TUnk80195C40.h"
#include "game/AInputMapManager.h"
#include "game/AApplication.h"
#include "game/AGameState.h"
#include "game/ASoundManager.h"
#include "game/TUnk8019565C.h"
#include "game/TUnk7F2AE338.h"
#include "game/TUnk7F215A70.h"
#include "game/T2GUITextureSectionManager.h"
#include "game/ANickToonsWorldState.h"
#include "game/AAINetworkCreationState.h"
#include "toshi/TMath.h"
#include "toshi/TVector2.h"
#include "game/TUnk801956C0.h"
#include "toshi/T2Locale.h"
#include "game/TUnk80195DE0.h"
#include "game/APlayerEntity.h"
#include "game/TUnk80195D1C.h"
#include "game/TUnk7F20D7D0.h"
#include "game/TUnk80195D0C.h"
#include "toshi/PPropertyReader.h"
#include "game/TUnk7F21A4EC.h"
#include "game/AGUISystem.h"
#include "toshi/TGUIScreen.h"
#include "toshi/TInputDeviceMouse.h"
#include "toshi/TInputInterface.h"
#include "toshi/T2GUITransform.h"
#include "game/TUnk7F038FFC.h"

// ---- TUnk7F20EFA4: the front-end menu ----

extern TCHAR lbl_800A5004[];

extern void *lbl_80195DE4;

extern TFLOAT lbl_80195DE8;

// The colour's four bytes (0xRRGGBBAA); OpenBarnyard's TColor::GetComponents
// with this game's byte order.
static inline void GetComponents(TUINT32 a_uiColour, TINT &a_riR, TINT &a_riG, TINT &a_riB, TINT &a_riA)
{
    a_riR = (a_uiColour >> 24) & 0xFF;
    a_riG = (a_uiColour >> 16) & 0xFF;
    a_riB = (a_uiColour >> 8) & 0xFF;
    a_riA = a_uiColour & 0xFF;
}

TUnk7F20EFA4::TUnk7F20EFA4(TINT a_iCapacity, TUnkGUIElement *a_pParent, TINT a_iUnk2, TINT a_iUnk3,
                           TUINT32 a_uiColour, TINT a_iUnk5, TFLOAT a_fUnk6, TFLOAT a_fWidth,
                           TFLOAT a_fHeight)
    : m_iCount(0), m_iCapacity(a_iCapacity), m_iUnk14(0), m_fUnk18(0.0f), m_fUnk1C(0.0f), m_fUnk20(a_fUnk6),
      m_fUnk24(0.9f), m_fUnk28(1.0f), m_pUnk30(TNULL), m_pUnk38(TNULL), m_pUnk68(TNULL), m_iUnk6C(1)
{
    m_pFont = TUnk801956C0::ms_pUnk801956C4;
    TINT iR, iG, iB, iA;
    GetComponents(a_uiColour, iR, iG, iB, iA);
    iA = iA * 0.75f;
    m_pUnkC = new TUnk7F038698(iR << 24 | iG << 16 | iB << 8 | iA, a_iUnk5);
    m_pSlots = new TUnk7F20EFA4Slot[a_iCapacity];
    m_pUnkC->SetAttachment(a_iUnk2, a_iUnk3);
    m_pUnkC->SetDimensions(a_fWidth, a_fHeight);
    // White and opaque black as float colours: their 0.0f stays in f31 for
    // the fonts' widths below.
    m_pUnk38 = new TUnk7F21A4EC(Unk7F211480Colour(1.0f, 1.0f, 1.0f, 1.0f), Unk7F211480Colour(0.0f, 0.0f, 0.0f, 1.0f),
                                1, 0, (const TCHAR **)lbl_800A5004);
    m_pUnk38->Unk7F21B3FC();
    m_pUnk38->m_fUnkA8 = 0.2f;
    m_pUnk2C = new TUnk7F2AE940();
    Unk7F2AE9D0(m_pUnk2C, TUnk801956C0::ms_pUnk801956CC, 0.0f);
    m_pUnk30 = new TUnk7F2AE940();
    Unk7F2AE9D0(m_pUnk30, TUnk801956C0::ms_pSingleton, 0.0f);
    m_pUnk34 = new TUnk7F2AE5C0();
    m_pUnk58 = new TUnk7F2AE5C0();
    m_pUnk54 = new TUnk7F2AE940();
    Unk7F2AE9D0(m_pUnk54, TUnk801956C0::ms_pSingleton, 0.0f);
    a_pParent->AddChildTail(m_pUnkC);
    a_pParent->AddChildTail(m_pUnk38);
}

TUnk7F20EFA4::~TUnk7F20EFA4()
{
    for (TINT i = 0; i < m_iCapacity; i++) {
        TUnk7F038B90 *pEntry = m_pSlots[i].m_pEntry;
        if (pEntry) {
            pEntry->RemoveFromParent();
            if (m_pSlots[i].m_pEntry)
                delete m_pSlots[i].m_pEntry;
        }
    }
    if (m_pUnk68) {
        m_pUnk68->RemoveFromParent();
        if (m_pUnk68)
            delete m_pUnk68;
        m_pUnk68 = TNULL;
    }
    if (m_pUnk54) {
        m_pUnk54->RemoveFromParent();
        if (m_pUnk54)
            delete m_pUnk54;
        m_pUnk54 = TNULL;
    }
    if (m_pUnk30) {
        m_pUnk30->RemoveFromParent();
        if (m_pUnk30)
            delete m_pUnk30;
        m_pUnk30 = TNULL;
    }
    if (m_pUnk34) {
        m_pUnk34->RemoveFromParent();
        if (m_pUnk34)
            delete m_pUnk34;
        m_pUnk34 = TNULL;
    }
    if (m_pUnk58) {
        m_pUnk58->RemoveFromParent();
        if (m_pUnk58)
            delete m_pUnk58;
        m_pUnk58 = TNULL;
    }
    m_pUnk2C->RemoveFromParent();
    delete m_pUnk2C;
    m_pUnk38->RemoveFromParent();
    delete m_pUnk38;
    if (m_pSlots)
        TFree(m_pSlots);
    m_pUnkC->RemoveFromParent();
    if (m_pUnkC)
        delete m_pUnkC;
}

void TUnk7F20EFA4::Unk7F20F5D0(TFLOAT a_f0, TFLOAT a_f1)
{
    m_fUnk24 = a_f0;
    m_fUnk28 = a_f1;
}

TUnk7F038B90 *TUnk7F20EFA4::Unk7F20F5DC(const TWCHAR *a_wszText, void (*a_pCallback)(void *), void *a_pData,
                                        TUnk801956C0 *a_pFont, TFLOAT a_fUnk1, TFLOAT a_fUnk2)
{
    TUnk7F214FF0 *pEntry = new TUnk7F214FF0();
    TUnk801956C0 *pFont;
    if (!a_pFont)
        pFont = m_pFont;
    else
        pFont = a_pFont;
    TFLOAT fWidth, fHeight;
    m_pUnkC->GetDimensions(fWidth, fHeight);
    TFLOAT fUnk1 = m_fUnk20;
    if (a_fUnk1 != -1.0f)
        fUnk1 = a_fUnk1;
    TFLOAT fUnk2;
    if (a_fUnk2 == -1.0f) {
        TFLOAT fTextWidth = m_pFont->GetWidth(a_wszText, 1.0f);
        fUnk2 = TMath::Min(fTextWidth, fWidth);
    } else {
        fUnk2 = a_fUnk2;
    }
    pEntry->SetText(pFont, a_wszText, fUnk2, fUnk1, m_fUnk24, m_fUnk28);
    m_pSlots[m_iCount].m_pCallback = a_pCallback;
    m_pSlots[m_iCount].m_pData = a_pData;
    m_pSlots[m_iCount].m_pEntry = pEntry;
    m_pUnkC->Unk7F038730(pEntry);
    m_iCount++;
    if (a_fUnk1 != -1.0f)
        pEntry->m_iUnkE8 = 1;
    return pEntry;
}

TUnk7F213EE8 *TUnk7F20EFA4::Unk7F20F76C(const TUnk7F213EE8Record *a_pRecord, void (*a_pCallback)(void *), void *a_pData)
{
    TUnk7F213EE8 *pEntry = new TUnk7F213EE8();
    pEntry->Init(a_pRecord);
    m_pSlots[m_iCount].m_pCallback = a_pCallback;
    m_pSlots[m_iCount].m_pData = a_pData;
    m_pSlots[m_iCount].m_pEntry = pEntry;
    m_pUnkC->Unk7F038730(pEntry);
    m_iCount++;
    return pEntry;
}

TUnk7F2107E0 *TUnk7F20EFA4::Unk7F20F818(const TUnk7F20F818 &a_rEntry, void (*a_pCallback)(void *), void *a_pData)
{
    TUnk7F2107E0 *pEntry = new TUnk7F2107E0();
    pEntry->Unk7F2109F4(a_rEntry);
    m_pSlots[m_iCount].m_pCallback = a_pCallback;
    m_pSlots[m_iCount].m_pData = a_pData;
    m_pSlots[m_iCount].m_pEntry = pEntry;
    m_pUnkC->Unk7F038730(pEntry);
    m_iCount++;
    return pEntry;
}

class TUnk7F211DF8 *TUnk7F20EFA4::Unk7F20F8C4(const TUnk7F1D7E78 *a_pRecord, void (*a_pCallback)(void *), void *a_pData)
{
    TUnk7F211DF8 *pEntry = new TUnk7F211DF8();
    pEntry->Unk7F2121AC(a_pRecord);
    m_pSlots[m_iCount].m_pCallback = a_pCallback;
    m_pSlots[m_iCount].m_pData = a_pData;
    m_pSlots[m_iCount].m_pEntry = pEntry;
    m_pUnkC->Unk7F038730(pEntry);
    m_iCount++;
    return pEntry;
}

void TUnk7F20EFA4::Unk7F20F970(TINT a_iUnk, TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3, TFLOAT a_f4)
{
    if (m_iUnk6C == 1)
        ASoundManager::ms_pSingleton->Unk7F03CBE8(0);
    m_pUnkC->Unk7F038784(a_f1, a_f2, a_f3);
    TFLOAT fTotal = a_f2;
    TFLOAT fWidthA = 0.0f;
    TFLOAT fWidthB = 0.0f;
    TFLOAT fWidth, fHeight;
    for (TINT i = 0; i < m_iCapacity; i++) {
        TUnk7F038B90 *pEntry = m_pSlots[i].m_pEntry;
        if (pEntry) {
            pEntry->GetDimensions(fWidth, fHeight);
            fWidthA = TMath::Max(fWidth, fWidthA);
            if (m_pSlots[i].m_pEntry->m_bEnabled)
                fWidthB = TMath::Max(fWidth, fWidthB);
            fTotal += fHeight;
            fTotal += m_pSlots[i].m_pEntry->Unk18();
            fTotal += m_pSlots[i].m_pEntry->Unk17();
        }
    }
    fWidthA += 20.0f;
    fWidthB += 20.0f;
    for (TINT i = 0; i < m_iCapacity; i++) {
        TUnk7F038B90 *pEntry = m_pSlots[i].m_pEntry;
        if (pEntry)
            pEntry->Unk19(fWidthB);
    }
    TFLOAT fBarWidth, fBarHeight;
    m_pUnkC->Unk7F21AF44(fBarWidth, fBarHeight);
    fWidthA += 120.0f;
    fTotal += fBarHeight + a_f1;
    TFLOAT fTitleWidth = 0.0f;
    if (m_oUnk3C.Length()) {
        fTitleWidth = TUnk801956C0::ms_pUnk801956CC->GetWidth(m_oUnk3C.GetString(0), 1.0f) + a_f4;
        if (!(fTitleWidth <= fWidthA))
            fWidthA = fTitleWidth + a_f4;
    }
    if (a_f3 != -1.0f)
        fWidthA = a_f3;
    m_pUnkC->SetDimensions(fWidthA, fTotal);
    TFLOAT fTitleHeight = Unk7F2AD1B8(TUnk801956C0::ms_pUnk801956CC) * 1.25f + lbl_80195DE8;
    TFLOAT fTitleW, fTitleH;
    m_pUnk38->Unk7F21AF44(fTitleW, fTitleH);
    fTitleHeight += fTitleH + fTitleH;
    m_pUnk38->SetDimensions(fTitleWidth, fTitleHeight);
    fTitleHeight = fTitleHeight * 0.5f;
    m_pUnk38->Unk7F2AC944(0.0f, -fTotal * 0.5f - fTitleHeight + fTitleH, 0.0f);
    if (!m_oUnk3C.Length())
        m_pUnk38->m_uiFlags &= ~1;
    if (a_iUnk != -1 && m_pSlots[a_iUnk].m_pEntry->m_bEnabled != 0) {
        m_pUnkC->Unk7F038AAC(m_pSlots[a_iUnk].m_pEntry);
        for (TINT i = 0; i < m_iCapacity; i++) {
            if (i != a_iUnk)
                m_pSlots[i].m_pEntry->Unk12();
        }
    } else {
        TBOOL bFound = TFALSE;
        for (TINT i = 0; i < m_iCapacity; i++) {
            if (m_pSlots[i].m_pEntry->m_bEnabled != 0) {
                m_pUnkC->Unk7F038AAC(m_pSlots[i].m_pEntry);
                bFound = TTRUE;
                break;
            }
        }
        if (!bFound) {
            for (TINT i = 0; i < m_iCapacity; i++)
                m_pSlots[i].m_pEntry->Unk12();
        }
    }
}

TINT TUnk7F20EFA4::Unk7F20FE48(TFLOAT a_fDeltaTime)
{
    TINT iResult = m_pUnkC->Unk7F0388EC(a_fDeltaTime, &m_iUnk14);
    m_iUnk14 = 0;
    TUnk7F20EFA4Slot *pFound = TNULL;
    void *pSelected = m_pUnkC->m_pUnkB8;
    for (TINT i = 0; i < m_iCapacity; i++) {
        if (m_pSlots[i].m_pEntry == pSelected)
            pFound = &m_pSlots[i];
    }
    if (iResult == 1 && pFound && pFound->m_pEntry->m_bEnabled != 0 && pFound->m_pCallback)
        pFound->m_pCallback(pFound->m_pData);
    return iResult;
}

TBOOL TUnk7F20EFA4::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent)
{
    // A const local: its constant's high half is formed once at the top
    // and each case loads the value (a literal is formed in each case).
    const TFLOAT fDelay = 0.5f;
    if (a_pEvent->m_eEventType == 0 || a_pEvent->m_eEventType == 2) {
        switch (a_iCommand) {
        case 0x10:
            m_iUnk14 |= 1;
            a_pEvent->StartRepeat(fDelay, 0.1f);
            ASoundManager::ms_pSingleton->Unk7F03CBE8(7);
            return TTRUE;
        case 0x11:
            m_iUnk14 |= 2;
            a_pEvent->StartRepeat(fDelay, 0.1f);
            ASoundManager::ms_pSingleton->Unk7F03CBE8(7);
            return TTRUE;
        case 0x12:
            m_iUnk14 |= 4;
            a_pEvent->StartRepeat(fDelay, 0.1f);
            return TTRUE;
        case 0x13:
            m_iUnk14 |= 8;
            a_pEvent->StartRepeat(fDelay, 0.1f);
            return TTRUE;
        case 1:
            m_iUnk14 |= 0x10;
            lbl_80195DE4 = a_pEvent->m_pSource;
            ASoundManager::ms_pSingleton->Unk7F03CBE8(5);
            return TTRUE;
        case 2:
            m_iUnk14 |= 0x20;
            ASoundManager::ms_pSingleton->Unk7F03CBE8(6);
            return TTRUE;
        }
    }
    return TFALSE;
}

TBOOL TUnk7F20EFA4::ProcessInput(const TInputInterface::InputEvent *a_pEvent)
{
    if (a_pEvent->m_eEventType == 2) {
        TINT iCommand = Unk7F2100B8(a_pEvent);
        if (iCommand)
            return ProcessCommand(iCommand, a_pEvent);
    }
    return TFALSE;
}

TINT TUnk7F20EFA4::Unk7F2100B8(const TInputInterface::InputEvent *a_pEvent)
{
    TINT iResult = 0;
    switch (a_pEvent->m_iDoodad) {
    case 0x10001:
    case 0x10011:
        iResult = 0x10;
        break;
    case 0x10003:
    case 0x10013:
        iResult = 0x11;
        break;
    case 0x10004:
    case 0x10014:
        iResult = 0x12;
        break;
    case 0x10002:
    case 0x10012:
        iResult = 0x13;
        break;
    }
    return iResult;
}

void TUnk7F20EFA4::Unk7F210164(TINT a_iUnk0, TINT a_iUnk1, TINT a_iUnk2)
{
    if (a_iUnk0 >= 0 && a_iUnk0 < m_iCapacity) {
        TUnk7F038B90 *pEntry = m_pSlots[a_iUnk0].m_pEntry;
        if (pEntry->Unk16())
            ((TUnk7F214FF0 *)m_pSlots[a_iUnk0].m_pEntry)->Unk7F215634(a_iUnk1, a_iUnk2);
    }
}

TUnk7F038B90 *TUnk7F20EFA4::Unk7F2101F0(TINT a_iIndex)
{
    if (a_iIndex >= 0 && a_iIndex < m_iCapacity)
        return m_pSlots[a_iIndex].m_pEntry;
    return TNULL;
}

void TUnk7F20EFA4::Unk7F210220(TINT a_bOn)
{
    if (m_pUnkC) {
        if (a_bOn == 1)
            m_pUnkC->m_uiFlags |= 1;
        else
            m_pUnkC->m_uiFlags &= ~1;
    }
    if (m_pUnk38) {
        if (a_bOn) {
            if (m_oUnk3C.Length())
                m_pUnk38->m_uiFlags |= 1;
        } else {
            m_pUnk38->m_uiFlags &= ~1;
        }
    }
    if (m_pUnk68) {
        if (a_bOn == 1)
            m_pUnk68->m_uiFlags |= 1;
        else
            m_pUnk68->m_uiFlags &= ~1;
    }
}

void TUnk7F20EFA4::Unk7F2102B8(TINT a_bOn)
{
    if (m_pUnkC) {
        if (a_bOn == 1)
            m_pUnkC->m_uiFlags |= 1;
        else
            m_pUnkC->m_uiFlags &= ~1;
    }
}

void TUnk7F20EFA4::Unk7F2102EC(const TWCHAR *a_wszText)
{
    m_oUnk3C = a_wszText;
    const TWCHAR *wszString = m_oUnk3C.GetString(0);
    TUnk7F2AE940 *pText = m_pUnk2C;
    pText->m_pUnk4C = (void *)wszString;
    pText->m_iUnk5C = 1;
    TFLOAT fWidth = TUnk801956C0::ms_pUnk801956CC->GetWidth(m_oUnk3C.GetString(0), 1.0f);
    TUnk7F2AE940 *pText2 = m_pUnk2C;
    pText2->m_fUnk34 = fWidth;
    pText2->m_iUnk5C = 1;
    m_pUnk2C->m_iUnk30 = m_pUnk2C->m_iUnk2C = 4;
    m_pUnk38->m_pUnk9C->AddChildTail(m_pUnk2C);
}

void TUnk7F20EFA4::Unk7F21038C(TFLOAT a_fUnk)
{
    TFLOAT *pfUnk = &m_pUnk2C->m_oTransform.m_aVectors[0].x;
    pfUnk[5] += a_fUnk;
}

void TUnk7F20EFA4::Unk7F2103A4(const TUnk7F2103A4 *a_pData)
{
    TUnk7F2034D0 *pText = new TUnk7F2034D0(*a_pData, TUnk8019565C::ms_pSingleton->m_pUnk2C->m_fUnk1C);
    m_pUnk68 = pText;
    pText->m_iUnk2C = 4;
    pText->m_iUnk30 = 1;
    m_pUnkC->AddChildTail(m_pUnk68);
    TFLOAT fHeight, fWidth;
    m_pUnkC->GetDimensions(fWidth, fHeight);
    TFLOAT *pfPos = &m_pUnkC->m_oTransform.m_aVectors[0].x;
    TFLOAT fY = fHeight * 0.5f + pfPos[5] + TUnk8019565C::ms_pSingleton->m_pUnk2C->m_fUnk14 +
                TUnk8019565C::ms_pSingleton->m_pUnk2C->m_fUnk18;
    TFLOAT fX = pfPos[4];
    // Left (4 differ): GCSE gives &fHeight the lower pseudo (r30) in the
    // original, so its hash table (insns / 2 | 1 buckets) had 45 or more
    // buckets; this source makes 43 (tools/gcseorder.py). Taking &pText
    // adds enough insns; no natural form found does.
    m_pUnk68->m_oTransform.SetTranslation(fX, fY);
}

void TUnk7F20EFA4::Unk7F2104F4(const TWCHAR *a_wszText, TUINT32 a_uiColour)
{
    m_oUnk5C = a_wszText;
    const TWCHAR *wszString = m_oUnk5C.GetString(0);
    TUnk7F2AE940 *pText = m_pUnk54;
    pText->m_pUnk4C = (void *)wszString;
    pText->m_iUnk5C = 1;
    TFLOAT fTextWidth = TUnk801956C0::ms_pSingleton->GetWidth(m_oUnk5C.GetString(0), 1.0f);
    TUnk7F2AE940 *pText2 = m_pUnk54;
    pText2->m_fUnk34 = fTextWidth;
    pText2->m_iUnk5C = 1;
    m_pUnk54->m_iUnk30 = m_pUnk54->m_iUnk2C = 4;
    m_pUnk54->m_iUnk3C = a_uiColour;
    TFLOAT fWidth, fHeight;
    m_pUnk54->GetDimensions(fWidth, fHeight);
    m_pUnk58->Unk7F2AE640(fWidth, fHeight * TUnk8019565C::ms_pSingleton->m_pUnk2C->m_fUnk44);
    m_pUnk58->AddChildTail(m_pUnk54);
    m_pUnk58->m_iUnk3C = 0;
    TUnk7F2AE5C0 *pPicture = m_pUnk58;
    pPicture->m_iUnk2C = 7;
    pPicture->m_iUnk30 = 1;
    m_pUnk58->m_uiFlags |= 1;
    m_pUnk38->AddChildTail(m_pUnk58);
    TFLOAT *pfPos = &m_pUnkC->m_oTransform.m_aVectors[0].x;
    TFLOAT fX = pfPos[4];
    TFLOAT fY = pfPos[5];
    TFLOAT fPicWidth, fPicHeight;
    m_pUnk58->GetDimensions(fPicWidth, fPicHeight);
    TFLOAT *pfPos2 = &m_pUnkC->m_oTransform.m_aVectors[0].x;
    fY += fPicHeight;
    pfPos2[4] = fX;
    pfPos2[5] = fY;
}

void TUnk7F20EFA4::Unk7F210674(const TWCHAR *a_wszText, TUINT32 a_uiColour, TFLOAT a_fScale)
{
    m_oUnk48 = a_wszText;
    const TWCHAR *wszString = m_oUnk48.GetString(0);
    TUnk7F2AE940 *pText = m_pUnk30;
    pText->m_pUnk4C = (void *)wszString;
    pText->m_iUnk5C = 1;
    TFLOAT fTextWidth = TUnk801956C0::ms_pSingleton->GetWidth(m_oUnk48.GetString(0), 1.0f);
    TUnk7F2AE940 *pText2 = m_pUnk30;
    pText2->m_fUnk34 = fTextWidth;
    pText2->m_iUnk5C = 1;
    m_pUnk30->m_iUnk30 = m_pUnk30->m_iUnk2C = 4;
    m_pUnk30->m_iUnk3C = a_uiColour;
    TFLOAT *pfTransform = &m_pUnk30->m_oTransform.m_aVectors[0].x;
    T2GUITransform oScale;
    oScale.m_aVectors[0].x = a_fScale;
    oScale.m_aVectors[0].y = 0.0f;
    oScale.m_aVectors[1].x = 0.0f;
    oScale.m_aVectors[1].y = a_fScale;
    oScale.m_aVectors[2].x = 0.0f;
    oScale.m_aVectors[2].y = 0.0f;
    ((T2GUITransform *)pfTransform)->PreMultiply(oScale);
    TFLOAT fWidth, fHeight;
    m_pUnk30->GetDimensions(fWidth, fHeight);
    m_pUnk34->Unk7F2AE640(fWidth, fHeight * TUnk8019565C::ms_pSingleton->m_pUnk2C->m_fUnk14C);
    m_pUnk34->AddChildTail(m_pUnk30);
    m_pUnk34->m_iUnk3C = 0;
    m_pUnk34->m_iUnk30 = m_pUnk34->m_iUnk2C = 7;
    m_pUnk34->m_uiFlags |= 1;
    m_pUnk38->AddChildTail(m_pUnk34);
}

