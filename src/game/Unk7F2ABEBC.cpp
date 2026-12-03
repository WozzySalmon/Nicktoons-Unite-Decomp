// Unit 0x7F2ABEBC-0x7F2AE338: the rumble of the GUI (TUnk7F2ABEBCEntry), the
// GUI element base (TUnkGUIElement, as OpenBarnyard's T2GUIElement) and the
// font code of the GUI.

#include <new>
#include "game/TUnk7F02FA7C.h"
#include "game/TUnkGUIElement.h"
#include "toshi/T2GUITransform.h"
#include "toshi/TVector2.h"
#include "toshi/TMemory.h"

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
