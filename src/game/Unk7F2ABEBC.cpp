// Unit 0x7F2ABEBC-0x7F2AE338: the rumble of the GUI (TUnk7F2ABEBCEntry), the
// GUI element base (TUnkGUIElement, as OpenBarnyard's T2GUIElement) and the
// font code of the GUI.

#include <new>
#include "game/TUnk7F02FA7C.h"
#include "game/TUnkGUIElement.h"
#include "toshi/T2GUITransform.h"
#include "toshi/TVector2.h"
#include "toshi/TMemory.h"
#include "game/T2GUIFont.h"
#include "game/T2GUIFontManager.h"
#include "toshi/TUnk7F26245C.h"
#include <string.h>
#include "toshi/TStringManager.h"
#include "game/TUnk7F2AE894.h"

TUnk7F2ABEBCEntry::TUnk7F2ABEBCEntry()
{
    m_uiFlags = 0;
    m_pController = TNULL;
    m_pSteps = TNULL;
    m_iNumSteps = 0;
    m_iStep = 0;
    m_fTime = 0.0f;
}

TUnk7F2ABEBCEntry::~TUnk7F2ABEBCEntry()
{
}

TBOOL TUnk7F2ABEBCEntry::Unk7F2ABF10(TInputGCDeviceController *a_pController)
{
    m_uiFlags |= 1;
    m_pController = a_pController;
    return TTRUE;
}

void TUnk7F2ABEBCEntry::Unk7F2ABF64()
{
    m_pSteps = TNULL;
    m_iNumSteps = 0;
    m_iStep = 0;
    if (m_pController)
        m_pController->StopMotorHard();
}

void TUnk7F2ABEBCEntry::Unk7F2ABF2C()
{
    Unk7F2ABF64();
    m_pController = TNULL;
    m_uiFlags = 0;
}

void TUnk7F2ABEBCEntry::Unk7F2ABFA4(TINT a_iEnable)
{
    if (a_iEnable) {
        m_uiFlags |= 1;
    } else {
        m_uiFlags &= ~1;
        Unk7F2ABF64();
    }
}

void TUnk7F2ABEBCEntry::Unk7F2ABFF0(TFLOAT a_fDeltaTime)
{
    if (m_pController && (m_uiFlags & 1) && !(m_uiFlags & 2) && m_iStep < m_iNumSteps) {
        m_fTime += a_fDeltaTime;
        TInputGCDeviceController::MotorCommand *pStep = m_pSteps + m_iStep;
        if (pStep) {
            if (!(pStep->m_fTime > m_fTime)) {
                do {
                    m_pController->SetMotor(*pStep);
                    m_iStep++;
                    if (m_iStep < m_iNumSteps) {
                        pStep++;
                    } else {
                        m_pSteps = TNULL;
                        m_iNumSteps = 0;
                        m_iStep = 0;
                        pStep = TNULL;
                    }
                    if (pStep == TNULL)
                        break;
                } while (pStep->m_fTime <= m_fTime);
            }
        }
    }
}

void TUnk7F2ABEBCEntry::Unk7F2AC0E0(TINT a_iPause)
{
    if (m_pController) {
        if (a_iPause) {
            m_uiFlags |= 2;
            m_pController->StopMotorHard();
        } else {
            m_uiFlags &= ~2;
            Unk7F2ABFF0(0.0f);
        }
    }
}

TBOOL TUnk7F2ABEBCEntry::Unk7F2AC144(TInputGCDeviceController::MotorCommand *a_pSteps, TINT a_iNumSteps)
{
    if (m_pController && m_iStep >= m_iNumSteps) {
        m_pSteps = a_pSteps;
        m_iStep = 0;
        m_iNumSteps = a_iNumSteps;
        m_fTime = 0.0f;
        return TTRUE;
    }
    return TFALSE;
}

TUnkGUIElementNode::TUnkGUIElementNode()
{
    m_pNext = this;
    m_pPrev = this;
}

TUnkGUIElementNode::~TUnkGUIElementNode()
{
    Unlink();
}

void TUnkGUIElementNode::LinkBefore(TUnkGUIElementNode &a_rNode)
{
    m_pNext = a_rNode.m_pNext;
    m_pPrev = &a_rNode;
    m_pNext->m_pPrev = this;
    m_pPrev->m_pNext = this;
}

void TUnkGUIElementNode::LinkAfter(TUnkGUIElementNode &a_rNode)
{
    m_pNext = &a_rNode;
    m_pPrev = a_rNode.m_pPrev;
    a_rNode.m_pPrev = this;
    m_pPrev->m_pNext = this;
}

void TUnkGUIElementNode::Unlink()
{
    m_pNext->m_pPrev = m_pPrev;
    m_pPrev->m_pNext = m_pNext;
    m_pNext = this;
    m_pPrev = this;
}

TBOOL (*TUnkGUIElement::ms_pfnIsVisible)(TUnkGUIElement *a_pElement) = TNULL;

TUnkGUIElement::TUnkGUIElement() : m_pParent(TNULL)
{
    m_iUnk2C = 4;
    m_iUnk30 = 4;
    m_fUnk34 = 0.0f;
    m_fUnk38 = 0.0f;
    m_iUnk3C = -1;
    m_uiFlags = 3;
    m_uiUnk44 = -1;
}

TUnkGUIElement::~TUnkGUIElement()
{
}

void TUnkGUIElement::AddChildHead(TUnkGUIElement *a_pChild)
{
    a_pChild->Unlink();
    a_pChild->m_pParent = this;
    a_pChild->LinkAfter(m_oChildren);
}

void TUnkGUIElement::AddChildTail(TUnkGUIElement *a_pChild)
{
    a_pChild->Unlink();
    a_pChild->m_pParent = this;
    a_pChild->LinkBefore(m_oChildren);
}

void TUnkGUIElement::Unk7F2AC398(TUnkGUIElement *a_pChild1, TUnkGUIElement *a_pChild2)
{
    a_pChild1->LinkBefore(*a_pChild2);
}

void TUnkGUIElement::Unk7F2AC3C0(TUnkGUIElement *a_pChild1, TUnkGUIElement *a_pChild2)
{
    a_pChild1->LinkAfter(*a_pChild2);
}

TUnkGUIElement *TUnkGUIElement::GetFirstChild()
{
    if (m_oChildren.m_pPrev == &m_oChildren)
        return TNULL;
    return (TUnkGUIElement *)m_oChildren.m_pPrev;
}

TUnkGUIElement *TUnkGUIElement::GetNextChild(TUnkGUIElement *a_pChild)
{
    if (a_pChild->m_pPrev == &m_oChildren)
        return TNULL;
    return (TUnkGUIElement *)a_pChild->m_pPrev;
}

void TUnkGUIElement::Tick(TFLOAT a_fDeltaTime)
{
    TUnkGUIElement *pChild = GetFirstChild();
    while (pChild) {
        TUnkGUIElement *pNext = GetNextChild(pChild);
        pChild->Tick(a_fDeltaTime);
        pChild = pNext;
    }
}

void TUnkGUIElement::Unk2()
{
    TVector2 vecAnchorPos(0.0f, 0.0f);
    TVector2 vecPivotPos(0.0f, 0.0f);
    TFLOAT fWidth, fHeight;
    if (m_pParent) {
        m_pParent->GetDimensions(fWidth, fHeight);
        switch (m_iUnk2C) {
        case 0:
            vecAnchorPos.x -= fWidth * 0.5f;
            vecAnchorPos.y -= fHeight * 0.5f;
            break;
        case 1:
            vecAnchorPos.y -= fHeight * 0.5f;
            break;
        case 2:
            vecAnchorPos.x += fWidth * 0.5f;
            vecAnchorPos.y -= fHeight * 0.5f;
            break;
        case 3:
            vecAnchorPos.x -= fWidth * 0.5f;
            break;
        case 4:
            break;
        case 5:
            vecAnchorPos.x += fWidth * 0.5f;
            break;
        case 6:
            vecAnchorPos.x -= fWidth * 0.5f;
            vecAnchorPos.y += fHeight * 0.5f;
            break;
        case 7:
            vecAnchorPos.y += fHeight * 0.5f;
            break;
        case 8:
            vecAnchorPos.x += fWidth * 0.5f;
            vecAnchorPos.y += fHeight * 0.5f;
            break;
        }
    }
    GetDimensions(fWidth, fHeight);
    switch (m_iUnk30) {
    case 0:
        vecPivotPos.x += fWidth * 0.5f;
        vecPivotPos.y += fHeight * 0.5f;
        break;
    case 1:
        vecPivotPos.y += fHeight * 0.5f;
        break;
    case 2:
        vecPivotPos.x -= fWidth * 0.5f;
        vecPivotPos.y += fHeight * 0.5f;
        break;
    case 3:
        vecPivotPos.x += fWidth * 0.5f;
        break;
    case 4:
        break;
    case 5:
        vecPivotPos.x -= fWidth * 0.5f;
        break;
    case 6:
        vecPivotPos.x += fWidth * 0.5f;
        vecPivotPos.y -= fHeight * 0.5f;
        break;
    case 7:
        vecPivotPos.y -= fHeight * 0.5f;
        break;
    case 8:
        vecPivotPos.x -= fWidth * 0.5f;
        vecPivotPos.y -= fHeight * 0.5f;
        break;
    }
    lbl_80196140->PushTransform(m_oTransform, vecAnchorPos, vecPivotPos);
}

void TUnkGUIElement::Render()
{
    TUnkGUIElement *pChild = GetFirstChild();
    while (pChild) {
        if (pChild->IsVisible()) {
            pChild->Unk2();
            pChild->Render();
            pChild->Unk4();
        }
        pChild = GetNextChild(pChild);
    }
}

void TUnkGUIElement::Unk4()
{
    lbl_80196140->PopTransform();
}

void TUnkGUIElement::Unk7F2AC944(TFLOAT a_fX, TFLOAT a_fY, TFLOAT a_fZ)
{
    T2GUITransform *pTransform = &m_oTransform;
    pTransform->SetIdentity();
    pTransform->Rotate(a_fZ);
    pTransform->m_aVectors[2].x = a_fX;
    pTransform->m_aVectors[2].y = a_fY;
}

void TUnkGUIElement::GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight)
{
    a_rfWidth = m_fUnk34;
    a_rfHeight = m_fUnk38;
}

void TUnkGUIElement::SetDimensions(TFLOAT a_fWidth, TFLOAT a_fHeight)
{
    m_fUnk34 = a_fWidth;
    m_fUnk38 = a_fHeight;
}

void TUnkGUIElement::GetMins(TFLOAT &a_rfX, TFLOAT &a_rfY)
{
    TFLOAT fWidth, fHeight;
    GetDimensions(fWidth, fHeight);
    a_rfX = fWidth * -0.5f;
    a_rfY = fHeight * -0.5f;
}

void TUnkGUIElement::GetMaxs(TFLOAT &a_rfX, TFLOAT &a_rfY)
{
    TFLOAT fWidth, fHeight;
    GetDimensions(fWidth, fHeight);
    a_rfX = fWidth * 0.5f;
    a_rfY = fHeight * 0.5f;
}

void TUnkGUIElement::Unk7F2ACABC(T2GUITransform &a_rOutTransform)
{
    TVector2 vecAnchorPos(0.0f, 0.0f);
    TVector2 vecPivotPos(0.0f, 0.0f);
    T2GUITransform transform1;
    T2GUITransform transform2;
    TFLOAT fWidth, fHeight;
    if (m_pParent) {
        m_pParent->GetDimensions(fWidth, fHeight);
        switch (m_iUnk2C) {
        case 0:
            vecAnchorPos.x -= fWidth * 0.5f;
            vecAnchorPos.y -= fHeight * 0.5f;
            break;
        case 1:
            vecAnchorPos.y -= fHeight * 0.5f;
            break;
        case 2:
            vecAnchorPos.x += fWidth * 0.5f;
            vecAnchorPos.y -= fHeight * 0.5f;
            break;
        case 3:
            vecAnchorPos.x -= fWidth * 0.5f;
            break;
        case 4:
            break;
        case 5:
            vecAnchorPos.x += fWidth * 0.5f;
            break;
        case 6:
            vecAnchorPos.x -= fWidth * 0.5f;
            vecAnchorPos.y += fHeight * 0.5f;
            break;
        case 7:
            vecAnchorPos.y += fHeight * 0.5f;
            break;
        case 8:
            vecAnchorPos.x += fWidth * 0.5f;
            vecAnchorPos.y += fHeight * 0.5f;
            break;
        }
    }
    GetDimensions(fWidth, fHeight);
    switch (m_iUnk30) {
    case 0:
        vecPivotPos.x += fWidth * 0.5f;
        vecPivotPos.y += fHeight * 0.5f;
        break;
    case 1:
        vecPivotPos.y += fHeight * 0.5f;
        break;
    case 2:
        vecPivotPos.x -= fWidth * 0.5f;
        vecPivotPos.y += fHeight * 0.5f;
        break;
    case 3:
        vecPivotPos.x += fWidth * 0.5f;
        break;
    case 4:
        break;
    case 5:
        vecPivotPos.x -= fWidth * 0.5f;
        break;
    case 6:
        vecPivotPos.x += fWidth * 0.5f;
        vecPivotPos.y -= fHeight * 0.5f;
        break;
    case 7:
        vecPivotPos.y -= fHeight * 0.5f;
        break;
    case 8:
        vecPivotPos.x -= fWidth * 0.5f;
        vecPivotPos.y -= fHeight * 0.5f;
        break;
    }
    if (m_pParent) {
        m_pParent->Unk7F2ACABC(transform1);
        transform2 = m_oTransform;
    } else {
        transform1.SetIdentity();
        transform2 = m_oTransform;
    }
    TVector2 vec;
    transform1.Transform(vec, vecAnchorPos);
    transform1.m_aVectors[2].x = vec.x;
    transform1.m_aVectors[2].y = vec.y;
    transform2.Transform(vec, vecPivotPos);
    transform2.m_aVectors[2].x = vec.x;
    transform2.m_aVectors[2].y = vec.y;
    T2GUITransform::Multiply(a_rOutTransform, transform1, transform2);
}

void TUnkGUIElement::Unk7F2ACF88(T2GUITransform &a_rOutTransform)
{
    T2GUITransform transform;
    Unk7F2ACABC(transform);
    transform.GetInverse(a_rOutTransform);
}

TBOOL TUnkGUIElement::Unk10(const TFLOAT *a_pfPoint)
{
    TFLOAT fMinX, fMinY;
    TFLOAT fMaxX, fMaxY;
    GetMins(fMinX, fMinY);
    GetMaxs(fMaxX, fMaxY);
    if (a_pfPoint[0] < fMinX)
        return TFALSE;
    if (a_pfPoint[0] > fMaxX)
        return TFALSE;
    if (a_pfPoint[1] < fMinY)
        return TFALSE;
    return a_pfPoint[1] <= fMaxY;
}

void TUnkGUIElement::SetFocus(TBOOL a_bFocused)
{
    if (a_bFocused == TTRUE)
        m_uiFlags |= 2;
    else
        m_uiFlags &= ~2;
}

// ---- The font ----

// The game's own iswspace for 16-bit characters (only the first 256 count).
// A macro: as an inline function the && chains it is used in would make a
// 0 or 1 first.
#define IS_SPACE(C) ((((C)&0xFF) - 9 <= 4u || ((C)&0xFF) == 0x20) && ((C)&0xFF00) == 0)

static inline TUnk7F2AE894 *GetRenderer()
{
    return (TUnk7F2AE894 *)lbl_80196140->GetUnk00();
}

T2GUIFont::T2GUIFont()
{
    m_pFontDef = TNULL;
    m_pMaterial = TNULL;
}

T2GUIFont::~T2GUIFont()
{
    Destroy();
}

TBOOL T2GUIFont::Create(T2GUIFontDef *a_pFontDef)
{
    m_pFontDef = a_pFontDef;
    m_pMaterial = GetRenderer()->CreateMaterialFromName(m_pFontDef->m_szTextureName);
    return TTRUE;
}

void T2GUIFont::Destroy()
{
    GetRenderer()->DestroyMaterial(m_pMaterial);
    m_pMaterial = TNULL;
    m_pFontDef = TNULL;
}

TFLOAT T2GUIFont::GetLineHeight()
{
    T2GUIFontDef *pDef = m_pFontDef;
    if (pDef)
        return (TFLOAT)pDef->m_uiLineHeight;
    return 0.0f;
}

TFLOAT T2GUIFont::GetLinesMargin()
{
    T2GUIFontDef *pDef = m_pFontDef;
    if (pDef)
        return (TFLOAT)pDef->m_iLinesMargin;
    return 0.0f;
}

TFLOAT T2GUIFont::GetTextWidth(const TWCHAR *a_wszText, TFLOAT a_fScale)
{
    if (a_wszText && m_pFontDef)
        return GetTextWidth(a_wszText, TStringManager::String16Length(a_wszText), a_fScale);
    return 0.0f;
}

TFLOAT T2GUIFont::GetTextWidth(const TWCHAR *a_wszText, TINT a_iTextLength, TFLOAT a_fScale)
{
    TINT iWidth = 0;
    for (TINT i = 0; i < a_iTextLength; i++, a_wszText++) {
        T2GUIFontDef *pDef = m_pFontDef;
        TUINT uiChar = *a_wszText;
        if (uiChar >= pDef->m_uiMinCharacter && uiChar <= pDef->m_uiMaxCharacter) {
            TINT iIndex = pDef->m_pCharactersMap[uiChar - pDef->m_uiMinCharacter];
            if (iIndex >= 0) {
                T2GUIFontDefCharacterData *pData = &pDef->m_pCharactersData[iIndex];
                iWidth += pData->m_iLeftPadding + pData->m_uiCharWidth + pData->m_iRightPadding + pDef->m_iLetterSpacing;
            }
        }
    }
    return (TFLOAT)iWidth * a_fScale;
}

void T2GUIFont::DrawTextSingleLine(const TWCHAR *a_wszText, TINT a_iTextLength, TFLOAT a_fX, TFLOAT a_fY, TINT a_iColour,
                                   TFLOAT a_fScale, CharCallback a_fnCallback)
{
    TFLOAT fOffsetX = 0.0f;
    TFLOAT fOffsetY = 0.0f;
    TUnk7F2AE894 *pRenderer = GetRenderer();
    TFLOAT fX = a_fX;
    pRenderer->SetMaterial(m_pMaterial);
    pRenderer->Unk11(a_iColour);
    TFLOAT fXToUV = 1.0f / pRenderer->GetWidth(m_pMaterial);
    TFLOAT fYToUV = 1.0f / pRenderer->GetHeight(m_pMaterial);
    const TWCHAR *pChar = a_wszText;
    for (TINT i = 0; i < a_iTextLength; i++, pChar++) {
        T2GUIFontDef *pDef = m_pFontDef;
        TUINT uiChar = *pChar;
        if (uiChar >= pDef->m_uiMinCharacter && uiChar <= pDef->m_uiMaxCharacter) {
            TINT iIndex = pDef->m_pCharactersMap[uiChar - pDef->m_uiMinCharacter];
            if (iIndex >= 0) {
                T2GUIFontDefCharacterData *pData = &pDef->m_pCharactersData[iIndex];
                fX += pData->m_iLeftPadding * a_fScale;
                if (pData->m_uiCharWidth != 0 && pData->m_uiCharHeight != 0) {
                    TFLOAT fU0 = pData->m_uiPosX * fXToUV;
                    TFLOAT fV0 = pData->m_uiPosY * fYToUV;
                    TFLOAT fU1 = (pData->m_uiPosX + pData->m_uiCharWidth + 1) * fXToUV;
                    TFLOAT fV1 = (pData->m_uiPosY + pData->m_uiCharHeight + 1) * fYToUV;
                    TFLOAT fTop = (pDef->m_uiLineHeight - pData->m_uiCharHeight + pData->m_iYOffset) * a_fScale + a_fY;
                    TFLOAT fRight = (pData->m_uiCharWidth + 1) * a_fScale + fX;
                    TFLOAT fBottom = (pData->m_uiCharHeight + 1) * a_fScale + fTop;
                    if (a_fnCallback)
                        a_fnCallback(i, &fOffsetX, &fOffsetY);
                    TVector2 vecMin;
                    TVector2 vecMax;
                    TVector2 vecUV0;
                    TVector2 vecUV1;
                    vecMin.Set(fX + fOffsetX, fTop + fOffsetY);
                    vecUV0.Set(fU0, fV0);
                    vecMax.Set(fRight + fOffsetX, fBottom + fOffsetY);
                    vecUV1.Set(fU1, fV1);
                    pRenderer->RenderRectangle(vecMin, vecMax, vecUV0, vecUV1);
                }
                fX += (pData->m_uiCharWidth + pData->m_iRightPadding + m_pFontDef->m_iLetterSpacing) * a_fScale;
            }
        }
    }
}

TFLOAT T2GUIFont::GetTextHeightWrapped(const TWCHAR *a_wszText, TFLOAT a_fMaxWidth, TFLOAT a_fScale)
{
    TFLOAT fHeight = 0.0f;
    if (a_wszText == TNULL)
        return fHeight;
    T2GUIFontDef *pDef = m_pFontDef;
    if (pDef == TNULL)
        return fHeight;
    TFLOAT fLineStep = (pDef->m_uiLineHeight + pDef->m_iLinesMargin) * a_fScale;
    do {
        while (*a_wszText != 0 && IS_SPACE(*a_wszText) && *a_wszText != '\n')
            a_wszText++;
        if (*a_wszText == '\n') {
            a_wszText++;
            fHeight += fLineStep;
        } else {
            if (*a_wszText == 0)
                return fHeight;
            fHeight += fLineStep;
            TFLOAT fWidth = 0.0f;
            const TWCHAR *pBreak = TNULL;
            for (;;) {
                TUINT uiChar = *a_wszText;
                if (uiChar >= pDef->m_uiMinCharacter && uiChar <= pDef->m_uiMaxCharacter) {
                    T2GUIFontDefCharacterData *pData =
                        &pDef->m_pCharactersData[pDef->m_pCharactersMap[uiChar - pDef->m_uiMinCharacter]];
                    if (pData)
                        fWidth += (pData->m_iLeftPadding + pData->m_uiCharWidth + pData->m_iRightPadding +
                                   pDef->m_iLetterSpacing) *
                                  a_fScale;
                }
                if (*a_wszText == '\n') {
                    pBreak = a_wszText;
                    a_wszText++;
                    break;
                }
                if (IS_SPACE(*a_wszText))
                    pBreak = a_wszText;
                a_wszText++;
                if (*a_wszText == 0)
                    break;
                if (!(fWidth < a_fMaxWidth))
                    break;
            }
            if (*a_wszText != 0 && pBreak)
                a_wszText = pBreak;
        }
    } while (*a_wszText != 0);
    return fHeight;
}

void T2GUIFont::DrawTextWrapped(const TWCHAR *a_wszText, TFLOAT a_fX, TFLOAT a_fY, TFLOAT a_fWidth, TFLOAT a_fHeight,
                                TINT a_iColour, TFLOAT a_fScale, TINT a_iAlign, CharCallback a_fnCallback)
{
    if (a_wszText == TNULL || *a_wszText == 0)
        return;
    T2GUIFontDef *pDef = m_pFontDef;
    if (pDef == TNULL)
        return;
    const TWCHAR *pText = a_wszText;
    TFLOAT fLineStep = (pDef->m_uiLineHeight + pDef->m_iLinesMargin) * a_fScale;
    while (*pText != 0) {
        while (*pText != 0 && IS_SPACE(*pText) && *pText != '\n')
            pText++;
        if (*pText == '\n') {
            pText++;
        } else {
            if (*pText == 0)
                return;
            const TWCHAR *pLine = pText;
            TFLOAT fWidth = 0.0f;
            TFLOAT fBreakWidth = fWidth;
            const TWCHAR *pBreak = TNULL;
            pDef = m_pFontDef;
            for (;;) {
                TUINT uiChar = *pText;
                if (uiChar >= pDef->m_uiMinCharacter && uiChar <= pDef->m_uiMaxCharacter) {
                    T2GUIFontDefCharacterData *pData =
                        &pDef->m_pCharactersData[pDef->m_pCharactersMap[uiChar - pDef->m_uiMinCharacter]];
                    if (pData)
                        fWidth += (pData->m_iLeftPadding + pData->m_uiCharWidth + pData->m_iRightPadding +
                                   pDef->m_iLetterSpacing) *
                                  a_fScale;
                }
                if (*pText == '\n') {
                    pBreak = pText;
                    fBreakWidth = fWidth;
                    pText++;
                    break;
                }
                if (IS_SPACE(*pText)) {
                    pBreak = pText;
                    fBreakWidth = fWidth;
                }
                pText++;
                if (*pText == 0)
                    break;
                if (!(fWidth < a_fWidth))
                    break;
            }
            if (*pText == 0)
                fBreakWidth = fWidth;
            else if (pBreak)
                pText = pBreak;
            TFLOAT fPosX;
            switch (a_iAlign) {
            case 0:
                fPosX = a_fX;
                break;
            case 1:
                fPosX = (a_fWidth - fBreakWidth) * 0.5f + a_fX;
                break;
            case 2:
                fPosX = a_fX + (a_fWidth - fBreakWidth);
                break;
            default:
                fPosX = a_fX;
                break;
            }
            DrawTextSingleLine(pLine, pText - pLine, fPosX, a_fY, a_iColour, a_fScale, a_fnCallback);
            a_fY += fLineStep;
        }
    }
}

// ---- The font manager ----

extern "C" {
// Called by AApplication::OnCreate and when it ends.
TBOOL fn_7F2ADC30(void)
{
    return TTRUE;
}

void fn_7F2ADC38(void)
{
}
}

T2GUIFontResource T2GUIFontManager::s_fontresources[1];
T2GUIFontRef T2GUIFontManager::s_fontrefs[16];

TBOOL T2GUIFontManager::Open(const TCHAR *a_szFileName)
{
    T2GUIFontResource *pResource = FindFontResource(a_szFileName);
    if (pResource) {
        pResource->m_iRefCount++;
        return TTRUE;
    }
    pResource = FindUnusedFontResource();
    if (pResource == TNULL)
        return TFALSE;
    if (pResource->m_oTRB.Load(a_szFileName, 0) == TTRB::ERROR_OK) {
        pResource->m_szFileName = new TCHAR[strlen(a_szFileName) + 1];
        memcpy(pResource->m_szFileName, a_szFileName, strlen(a_szFileName) + 1);
        pResource->m_iRefCount++;
        CreateFontFromResource(pResource);
        return TTRUE;
    }
    return TFALSE;
}

void T2GUIFontManager::Close(const TCHAR *a_szFileName)
{
    T2GUIFontResource *pResource = FindFontResource(a_szFileName);
    if (pResource) {
        if (--pResource->m_iRefCount == 0) {
            DestroyFontRefs(pResource);
            pResource->m_oTRB.Close();
            TFree(pResource->m_szFileName);
        }
    }
}

T2GUIFont *T2GUIFontManager::FindFont(const TCHAR *a_szFontName)
{
    T2GUIFontRef *pRef = FindFontRef(a_szFontName);
    if (pRef) {
        pRef->m_iNumRefs++;
        return pRef->m_pFont;
    }
    return TNULL;
}

void T2GUIFontManager::ReleaseFont(T2GUIFont *a_pFont)
{
    if (a_pFont) {
        T2GUIFontRef *pRef = FindFontRefOfFont(a_pFont);
        pRef->m_iNumRefs--;
    }
}

TUnk7F26245C *T2GUIFontManager::FindFontUnk(const TCHAR *a_szFontName)
{
    T2GUIFontRef *pRef = FindFontRef(a_szFontName);
    if (pRef) {
        if (pRef->m_pUnk1 == TNULL) {
            pRef->m_pUnk1 = new TUnk7F26245C();
            pRef->m_pUnk1->Unk7F262500(*(const TUnk7F26245C *)pRef->m_pFont);
        }
        return pRef->m_pUnk1;
    }
    return TNULL;
}

void T2GUIFontManager::DestroyFontUnks()
{
    for (TINT i = 0; i < 16; i++) {
        if (s_fontrefs[i].m_pUnk1)
            delete s_fontrefs[i].m_pUnk1;
        s_fontrefs[i].m_pUnk1 = TNULL;
    }
}

T2GUIFontResource *T2GUIFontManager::FindFontResource(const TCHAR *a_szFileName)
{
    for (TINT i = 0; i < 1; i++) {
        if (s_fontresources[i].m_iRefCount > 0 && stricmp(a_szFileName, s_fontresources[i].m_szFileName) == 0)
            return &s_fontresources[i];
    }
    return TNULL;
}

T2GUIFontResource *T2GUIFontManager::FindUnusedFontResource()
{
    for (TINT i = 0; i < 1; i++) {
        if (s_fontresources[i].m_iRefCount == 0)
            return &s_fontresources[i];
    }
    return TNULL;
}

T2GUIFontRef *T2GUIFontManager::FindFontRefOfFont(T2GUIFont *a_pFont)
{
    for (TINT i = 0; i < 16; i++) {
        if (s_fontrefs[i].m_pResource != TNULL && s_fontrefs[i].m_pFont == a_pFont)
            return &s_fontrefs[i];
    }
    return TNULL;
}

T2GUIFontRef *T2GUIFontManager::FindFontRef(const TCHAR *a_szFontName)
{
    for (TINT i = 0; i < 16; i++) {
        if (s_fontrefs[i].m_pResource != TNULL && stricmp(a_szFontName, s_fontrefs[i].m_szName) == 0)
            return &s_fontrefs[i];
    }
    return TNULL;
}

T2GUIFontRef *T2GUIFontManager::FindUnusedFontRef()
{
    for (TINT i = 0; i < 16; i++) {
        if (s_fontrefs[i].m_pResource == TNULL)
            return &s_fontrefs[i];
    }
    return TNULL;
}

void T2GUIFontManager::CreateFontFromResource(T2GUIFontResource *a_pResource)
{
    TTRB *pTRB = &a_pResource->m_oTRB;
    TINT iSymbol = 0;
    TTRB::TTRBSymbol *pSymbol;
    while ((pSymbol = pTRB->GetSymbol(iSymbol++)) != TNULL) {
        const TCHAR *szName = pTRB->GetSymbolName(pSymbol);
        T2GUIFontRef *pRef = FindFontRef(szName);
        if (pRef == TNULL) {
            pRef = FindUnusedFontRef();
            if (pRef == TNULL)
                return;
            pRef->m_szName = new TCHAR[strlen(szName) + 1];
            memcpy(pRef->m_szName, szName, strlen(szName) + 1);
            pRef->m_pFont = new T2GUIFont();
            pRef->m_pFont->Create((T2GUIFontDef *)pTRB->GetSymbolAddress(pRef->m_szName));
            pRef->m_pResource = a_pResource;
            pRef->m_pUnk1 = TNULL;
        }
    }
}

TBOOL T2GUIFontManager::DestroyFontRefs(T2GUIFontResource *a_pResource)
{
    for (TINT i = 0; i < 16; i++) {
        if (s_fontrefs[i].m_pResource == a_pResource) {
            if (s_fontrefs[i].m_pUnk1) {
                delete s_fontrefs[i].m_pUnk1;
                s_fontrefs[i].m_pUnk1 = TNULL;
            }
            if (s_fontrefs[i].m_iNumRefs > 0)
                s_fontrefs[i].m_iNumRefs = 0;
            TFree(s_fontrefs[i].m_szName);
            if (s_fontrefs[i].m_pFont)
                delete s_fontrefs[i].m_pFont;
            s_fontrefs[i].m_pResource = TNULL;
        }
    }
    return TTRUE;
}
