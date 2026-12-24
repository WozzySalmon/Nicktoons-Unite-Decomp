// Unit 0x7F2AC190-0x7F2AD0B0: T2GUIElementNode and T2GUIElement, the GUI
// element tree (include/game/T2GUIElement.h).
#include <new>
#include "game/AVibratorManager.h"
#include "game/T2GUIElement.h"
#include "toshi/T2GUITransform.h"
#include "toshi/TVector2.h"
#include "toshi/TMemory.h"
#include "game/T2GUIFont.h"
#include "game/T2GUIFontManager.h"
#include "toshi/TUnk7F26245C.h"
#include <string.h>
#include "toshi/TStringManager.h"
#include "game/T2GUIRenderer.h"

T2GUIElementNode::T2GUIElementNode()
{
    m_pNext = this;
    m_pPrev = this;
}

T2GUIElementNode::~T2GUIElementNode()
{
    Unlink();
}

void T2GUIElementNode::LinkBefore(T2GUIElementNode &a_rNode)
{
    m_pNext = a_rNode.m_pNext;
    m_pPrev = &a_rNode;
    m_pNext->m_pPrev = this;
    m_pPrev->m_pNext = this;
}

void T2GUIElementNode::LinkAfter(T2GUIElementNode &a_rNode)
{
    m_pNext = &a_rNode;
    m_pPrev = a_rNode.m_pPrev;
    a_rNode.m_pPrev = this;
    m_pPrev->m_pNext = this;
}

void T2GUIElementNode::Unlink()
{
    m_pNext->m_pPrev = m_pPrev;
    m_pPrev->m_pNext = m_pNext;
    m_pNext = this;
    m_pPrev = this;
}

TBOOL (*T2GUIElement::ms_pfnIsVisible)(T2GUIElement *a_pElement) = TNULL;

T2GUIElement::T2GUIElement() : m_pParent(TNULL)
{
    m_iAnchor = 4;
    m_iPivot = 4;
    m_fWidth = 0.0f;
    m_fHeight = 0.0f;
    m_iColour = -1;
    m_uiFlags = 3;
    m_uiVisibilityMask = -1;
}

T2GUIElement::~T2GUIElement()
{
}

void T2GUIElement::AddChildHead(T2GUIElement *a_pChild)
{
    a_pChild->Unlink();
    a_pChild->m_pParent = this;
    a_pChild->LinkAfter(m_oChildren);
}

void T2GUIElement::AddChildTail(T2GUIElement *a_pChild)
{
    a_pChild->Unlink();
    a_pChild->m_pParent = this;
    a_pChild->LinkBefore(m_oChildren);
}

void T2GUIElement::InsertChildBefore(T2GUIElement *a_pChild1, T2GUIElement *a_pChild2)
{
    a_pChild1->LinkBefore(*a_pChild2);
}

void T2GUIElement::InsertChildAfter(T2GUIElement *a_pChild1, T2GUIElement *a_pChild2)
{
    a_pChild1->LinkAfter(*a_pChild2);
}

T2GUIElement *T2GUIElement::GetFirstChild()
{
    if (m_oChildren.m_pPrev == &m_oChildren)
        return TNULL;
    return (T2GUIElement *)m_oChildren.m_pPrev;
}

T2GUIElement *T2GUIElement::GetNextChild(T2GUIElement *a_pChild)
{
    if (a_pChild->m_pPrev == &m_oChildren)
        return TNULL;
    return (T2GUIElement *)a_pChild->m_pPrev;
}

void T2GUIElement::Tick(TFLOAT a_fDeltaTime)
{
    T2GUIElement *pChild = GetFirstChild();
    while (pChild) {
        T2GUIElement *pNext = GetNextChild(pChild);
        pChild->Tick(a_fDeltaTime);
        pChild = pNext;
    }
}

void T2GUIElement::PreRender()
{
    TVector2 vecAnchorPos(0.0f, 0.0f);
    TVector2 vecPivotPos(0.0f, 0.0f);
    TFLOAT fWidth, fHeight;
    if (m_pParent) {
        m_pParent->GetDimensions(fWidth, fHeight);
        switch (m_iAnchor) {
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
    switch (m_iPivot) {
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

void T2GUIElement::Render()
{
    T2GUIElement *pChild = GetFirstChild();
    while (pChild) {
        if (pChild->IsVisible()) {
            pChild->PreRender();
            pChild->Render();
            pChild->PostRender();
        }
        pChild = GetNextChild(pChild);
    }
}

void T2GUIElement::PostRender()
{
    lbl_80196140->PopTransform();
}

void T2GUIElement::SetTransform(TFLOAT a_fX, TFLOAT a_fY, TFLOAT a_fZ)
{
    T2GUITransform *pTransform = &m_oTransform;
    pTransform->SetIdentity();
    pTransform->Rotate(a_fZ);
    pTransform->m_aVectors[2].x = a_fX;
    pTransform->m_aVectors[2].y = a_fY;
}

void T2GUIElement::GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight)
{
    a_rfWidth = m_fWidth;
    a_rfHeight = m_fHeight;
}

void T2GUIElement::SetDimensions(TFLOAT a_fWidth, TFLOAT a_fHeight)
{
    m_fWidth = a_fWidth;
    m_fHeight = a_fHeight;
}

void T2GUIElement::GetMins(TFLOAT &a_rfX, TFLOAT &a_rfY)
{
    TFLOAT fWidth, fHeight;
    GetDimensions(fWidth, fHeight);
    a_rfX = fWidth * -0.5f;
    a_rfY = fHeight * -0.5f;
}

void T2GUIElement::GetMaxs(TFLOAT &a_rfX, TFLOAT &a_rfY)
{
    TFLOAT fWidth, fHeight;
    GetDimensions(fWidth, fHeight);
    a_rfX = fWidth * 0.5f;
    a_rfY = fHeight * 0.5f;
}

void T2GUIElement::GetScreenTransform(T2GUITransform &a_rOutTransform)
{
    TVector2 vecAnchorPos(0.0f, 0.0f);
    TVector2 vecPivotPos(0.0f, 0.0f);
    T2GUITransform transform1;
    T2GUITransform transform2;
    TFLOAT fWidth, fHeight;
    if (m_pParent) {
        m_pParent->GetDimensions(fWidth, fHeight);
        switch (m_iAnchor) {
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
    switch (m_iPivot) {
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
        m_pParent->GetScreenTransform(transform1);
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

void T2GUIElement::GetInvScreenTransform(T2GUITransform &a_rOutTransform)
{
    T2GUITransform transform;
    GetScreenTransform(transform);
    transform.GetInverse(a_rOutTransform);
}

TBOOL T2GUIElement::IsPointInside(const TFLOAT *a_pfPoint)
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

void T2GUIElement::SetFocus(TBOOL a_bFocused)
{
    if (a_bFocused == TTRUE)
        m_uiFlags |= 2;
    else
        m_uiFlags &= ~2;
}

TFLOAT T2GUIElement::UnkStripped()
{
    return 0.5f;
}
