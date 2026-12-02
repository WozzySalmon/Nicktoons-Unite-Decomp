// Unit 0x7F26D928-0x7F276650: TGUIWidget and its widget description
// (TGUIWidgetInfo), as in OpenBarnyard (Toshi/Source/TGUI/TGUIWidget.cpp and
// TGUIWidgetInfo.cpp). The class is abstract in this game (its create
// functions return TNULL).
#include <new>
#include "toshi/TGUIWidget.h"
#include "toshi/TGUIPropertySpec.h"
#include "toshi/TGUIManager.h"
#include "toshi/TStringManager.h"
#include "toshi/TGUIStyle.h"
#include "toshi/TGUIScreen.h"
#include "toshi/TGUIInputContext.h"
#include "toshi/TGUIWindow.h"
#include "toshi/TGUILayoutManager.h"
#include "toshi/TGUIComponentCache.h"
#include "toshi/TGUIDisplayContext.h"
#include "toshi/TGUITextureSection.h"
#include "toshi/TGUIStyle.h"
#include "toshi/PPropertyReader.h"

TClass *TGUIWidget::GetClass() const { return &ms_oClass; }
TObject *TGUIWidget::CreateTObject() { return TNULL; }
TObject *TGUIWidget::CreateTObjectInPlace(void *a_pPtr) { return TNULL; }
TClass TGUIWidget::ms_oClass("TGUIWidget", &TGUIDeserialisable::ms_oClass, TGUIWidget::CreateTObject, TGUIWidget::CreateTObjectInPlace,
                       TGUIWidget::InitialiseClass, TGUIWidget::DeinitialiseClass, 0x10000,
                       sizeof(TGUIWidget), 1);

//-----------------------------------------------------------------------------
// TGUIWidgetInfo
//-----------------------------------------------------------------------------

TGUIWidgetInfo::TGUIWidgetInfo()
    : m_pClass(TNULL), m_aComponentNames(4, 0), m_aStateVars(10, 0), m_pProperties(TNULL), m_pOrderedProperties(TNULL),
      m_uiActions(0), m_bConcrete(TFALSE)
{
}

TGUIWidgetInfo::~TGUIWidgetInfo() {}

void TGUIWidgetInfo::SetWidgetName(const TPString8 &a_rName)
{
    m_strWidgetName = a_rName;
    m_pClass = TClass::Find(m_strWidgetName.GetString(), TNULL);
}

void TGUIWidgetInfo::SetWidgetLabel(const TPString8 &a_rLabel) { m_strWidgetLabel = a_rLabel; }

void TGUIWidgetInfo::SetProperties(PropertySet *a_pSet, PropertySet *a_pOrderedSet)
{
    m_pProperties = a_pSet;
    m_pOrderedProperties = a_pOrderedSet;
}

void TGUIWidgetInfo::SetConcrete(TBOOL a_bConcrete) { m_bConcrete = a_bConcrete; }

void TGUIWidgetInfo::AddStateVars(const TArray<TGUIStateVarInfo> &a_rStateVars)
{
    typedef TArray<TGUIStateVarInfo>::Iterator Iterator;
    Iterator itEnd = a_rStateVars.End();
    Iterator it = a_rStateVars.Begin();
    for (; it != itEnd; ++it) {
        const TGUIStateVarInfo &rVar = *it;
        TINT iLow = 0;
        TINT iHigh = m_aStateVars.Size() - 1;
        while (iLow <= iHigh) {
            TINT iMiddle = (iLow + iHigh) / 2;
            TINT iCompare = rVar.m_uiMask - m_aStateVars[iMiddle].m_uiMask;
            if (iCompare < 0) {
                iHigh = iMiddle - 1;
            } else if (iCompare > 0) {
                iLow = iMiddle + 1;
            } else {
                iLow = iMiddle + 1;
                while (iLow <= iHigh && m_aStateVars[iLow].m_uiMask == rVar.m_uiMask)
                    iLow++;
                break;
            }
        }
        m_aStateVars.InsertBefore(Iterator(iLow, &m_aStateVars), rVar);
    }
}

void TGUIWidgetInfo::Clear()
{
    if (IsLinked() == TTRUE)
        GetList()->Remove(this);

    m_strWidgetName = TPString8();
    m_strWidgetLabel = TPString8();
    m_pClass = TNULL;

    m_aComponentNames.FreeData();
    m_aStateVars.FreeData();

    m_pProperties = TNULL;
    m_pOrderedProperties = TNULL;
}

const TGUIStateVarInfo *TGUIWidgetInfo::GetStateVarInfo(const TPString8 &a_rName) const
{
    for (TINT i = 0; i < m_aStateVars.Size(); i++) {
        if (a_rName == m_aStateVars[i].m_strName)
            return &m_aStateVars[i];
    }
    return TNULL;
}

//-----------------------------------------------------------------------------
// TGUIWidget
//-----------------------------------------------------------------------------

TGUIDeserialisable::PropertySet *TGUIWidget::ms_oPropertySet = TNULL;
TGUIDeserialisable::PropertySet *TGUIWidget::ms_oPropertySetOrdered = TNULL;
TINT TGUIWidget::ms_iNumInstances = 0;

TGUIDeserialisable::PropertySet *TGUIWidget::GetPropertyInfoSet() const { return ms_oPropertySet; }
TGUIDeserialisable::PropertySet *TGUIWidget::GetPropertyInfoOrderedSet() const { return ms_oPropertySetOrdered; }

TGUIWidget::~TGUIWidget()
{
    ms_iNumInstances--;

    if (m_pParent)
        m_pParent->RemoveWidget(this);

    DeleteAllWidgets();
}

void TGUIWidget::ResetParameters()
{
    TNodeList<TGUIWidget>::Iterator it = m_oChildren.Begin();
    TNodeList<TGUIWidget>::Iterator itEnd = m_oChildren.End();
    for (; it != itEnd; it++) {
        TGUIWidget *pChild = it;
        if (pChild->m_pStyle) {
            TINT iCount = pChild->m_pStyle->GetParameterCount();
            for (TINT i = 0; i < iCount; i++)
                pChild->m_pParameters[i].SetUndef();
        }
    }

    if (m_pStyle) {
        TINT iCount = m_pStyle->GetParameterCount();
        for (TINT i = 0; i < iCount; i++)
            m_pParameters[i].SetUndef();
    }

    InvalidateComponentCache(TTRUE);
}

void TGUIWidget::Unknown_0x40()
{
    m_bUnk90 = TTRUE;
    Unknown_0x40Children();
}

TBOOL TGUIWidget::ManagesChildren() const { return TFALSE; }
TBOOL TGUIWidget::AllowsChildren() const { return TFALSE; }
TBOOL TGUIWidget::AcceptsFocus() const { return TFALSE; }
void TGUIWidget::Pack() {}

void TGUIWidget::NotifyDescendantAddition(TGUIWidget *a_pWidget)
{
    if (m_pParent)
        m_pParent->NotifyDescendantAddition(a_pWidget);
}

void TGUIWidget::NotifyDescendantRemoval(TGUIWidget *a_pWidget)
{
    if (m_pParent)
        m_pParent->NotifyDescendantRemoval(a_pWidget);
}

void TGUIWidget::NotifyDescendantRemoved(TGUIWidget *a_pWidget, TGUIWidget *a_pOldParent)
{
    if (m_pParent)
        m_pParent->NotifyDescendantRemoved(a_pWidget, a_pOldParent);
}

void TGUIWidget::NotifyFocusLost(TGUIWidget *a_pNewFocus, TGUIWidget *a_pOldFocus) { GetScreen()->Unk7F26734C(this); }
void TGUIWidget::NotifyFocusGained(TGUIWidget *a_pNewFocus, TGUIWidget *a_pOldFocus) {}
void TGUIWidget::NotifySlaveStateChanged(TGUIWidget *a_pMaster, TUINT a_uiChangedMask) {}
TBOOL TGUIWidget::OnPointerMove(TINT a_iX, TINT a_iY) { return TFALSE; }

TBOOL TGUIWidget::OnPointerEnter()
{
    SetState(State_Rollover, State_Rollover);
    return TFALSE;
}

TBOOL TGUIWidget::OnPointerExit()
{
    SetState(State_Rollover, 0);
    return TFALSE;
}

//-----------------------------------------------------------------------------
// Children
//-----------------------------------------------------------------------------

void TGUIWidget::AddWidget(TGUIWidget *a_pWidget, TBOOL a_bAtHead)
{
    if (a_bAtHead == TTRUE)
        m_oChildren.InsertHead(a_pWidget);
    else
        m_oChildren.InsertTail(a_pWidget);

    a_pWidget->m_pParent = this;
    a_pWidget->NotifyParentChange(this);
    a_pWidget->RemoveFocus();
}

void TGUIWidget::AddWidgetPrivate(TGUIWidget *a_pWidget)
{
    m_oChildren.InsertTail(a_pWidget);

    a_pWidget->m_pParent = this;
    a_pWidget->NotifyParentChange(this);
}

void TGUIWidget::NotifyParentChange(TGUIWidget *a_pParent)
{
    TGenericDList::TNode *pNode = m_oStateSlaves.Begin();
    while (pNode != m_oStateSlaves.End()) {
        StateSlaveInfo *pSlave = static_cast<StateSlaveInfo *>(pNode);
        pSlave->Remove();
        delete pSlave;
        pNode = m_oStateSlaves.Begin();
    }

    if (a_pParent)
        a_pParent->NotifyDescendantAddition(this);
}

void TGUIWidget::RemoveWidget(TGUIWidget *a_pWidget)
{
    NotifyDescendantRemoval(a_pWidget);

    TGUIWidget *pOldParent = a_pWidget->m_pParent;
    m_oChildren.Remove(a_pWidget);

    a_pWidget->m_pParent = TNULL;
    a_pWidget->NotifyParentChange(TNULL);

    NotifyDescendantRemoved(a_pWidget, pOldParent);
}

void TGUIWidget::RemoveAllWidgets()
{
    while (!m_oChildren.IsEmpty())
        RemoveWidget(m_oChildren.Head());
}

void TGUIWidget::DeleteAllWidgets()
{
    while (!m_oChildren.IsEmpty()) {
        TGUIWidget *pChild = m_oChildren.Head();
        RemoveWidget(pChild);

        if (pChild)
            delete pChild;
    }
}

TGUIWidget *TGUIWidget::FindNamedChild(const TPString8 &a_rName) const
{
    TNodeList<TGUIWidget>::Iterator it = m_oChildren.Begin();
    TNodeList<TGUIWidget>::Iterator itEnd = m_oChildren.End();
    for (; it != itEnd; it++) {
        if (it->m_strName == a_rName)
            return it;

        TGUIWidget *pChild = it->FindNamedChild(a_rName);
        if (pChild)
            return pChild;
    }
    return TNULL;
}

TBOOL TGUIWidget::IsDescendantOf(const TGUIWidget *a_pWidget) const
{
    for (TGUIWidget *pParent = m_pParent; pParent; pParent = pParent->m_pParent) {
        if (pParent == a_pWidget)
            return TTRUE;
    }
    return TFALSE;
}

TBOOL TGUIWidget::IsAncestorOf(const TGUIWidget *a_pWidget) const
{
    TBOOL bResult = TFALSE;
    if (a_pWidget && a_pWidget->IsDescendantOf(this))
        bResult = TTRUE;
    return bResult;
}

TGUIWindow *TGUIWidget::GetWindow()
{
    for (TGUIWidget *pWidget = this; pWidget; pWidget = pWidget->m_pParent) {
        if (pWidget->GetClass()->IsA(&TGUIWindow::ms_oClass))
            return static_cast<TGUIWindow *>(pWidget);
    }
    return TNULL;
}

TGUIScreen *TGUIWidget::GetScreen()
{
    for (TGUIWidget *pWidget = this; pWidget; pWidget = pWidget->m_pParent) {
        if (pWidget->GetClass()->IsA(&TGUIScreen::ms_oClass))
            return static_cast<TGUIScreen *>(pWidget);
    }
    return TNULL;
}

void TGUIWidget::SetLayoutManager(TGUILayoutManager *a_pLayoutManager)
{
    if (m_pLayoutManager)
        delete m_pLayoutManager;

    m_pLayoutManager = a_pLayoutManager;
}

void TGUIWidget::SetPosition(TINT a_iX, TINT a_iY)
{
    if (m_iXPos != a_iX || m_iYPos != a_iY) {
        m_iXPos = a_iX;
        m_iYPos = a_iY;
    }
}

void TGUIWidget::SetSize(TINT a_iWidth, TINT a_iHeight)
{
    if (m_eSizeModeHoriz != SizeMode_Fixed && m_eSizeModeVert != SizeMode_Fixed) {
        if (m_iWidth != a_iWidth || m_iHeight != a_iHeight)
            m_bValidated = TFALSE;

        m_iWidth = a_iWidth;
        m_iHeight = a_iHeight;
    }
}

void TGUIWidget::TransformDeviceToWidget(TINT a_iX, TINT a_iY, TINT &a_rX, TINT &a_rY) const
{
    if (m_pParent) {
        m_pParent->TransformDeviceToWidget(a_iX - m_iXPos, a_iY - m_iYPos, a_rX, a_rY);
        return;
    }

    a_rX = a_iX - m_iXPos;
    a_rY = a_iY - m_iYPos;
}

void TGUIWidget::RequestFocus() { GetScreen()->ChangeWidgetFocus(this, TFALSE); }
TBOOL TGUIWidget::HitTest(TINT a_iX, TINT a_iY, TINT &a_rX, TINT &a_rY)
{
    TINT iX = a_iX - m_iXPos;
    TINT iY = a_iY - m_iYPos;

    if (iX >= 0 && iX < m_iWidth && iY >= 0 && iY < m_iHeight) {
        a_rX = iX;
        a_rY = iY;
        return TTRUE;
    }
    return TFALSE;
}

TGUIWidget *TGUIWidget::AllowsFocus(TGUIWidget *a_pWidget)
{
    if (!m_pParent)
        return TNULL;

    if (!a_pWidget->IsEnabled() || !a_pWidget->IsVisible())
        return m_pParent->AllowsFocus(this);

    return m_pParent->AllowsFocus(a_pWidget);
}

TBOOL TGUIWidget::CanFocus()
{
    for (TGUIWidget *pWidget = this; pWidget; pWidget = pWidget->m_pParent) {
        if (!pWidget->IsEnabled() || !pWidget->IsVisible())
            return TFALSE;
    }
    return TTRUE;
}

void TGUIWidget::AddStateSlave(TGUIWidget *a_pSlave, TUINT a_uiMask)
{
    for (TGenericDList::TNode *pNode = m_oStateSlaves.Begin(); pNode != m_oStateSlaves.End(); pNode = pNode->Next()) {
        StateSlaveInfo *pInfo = static_cast<StateSlaveInfo *>(pNode);
        if (pInfo->m_pSlave == a_pSlave) {
            pInfo->m_uiMask |= a_uiMask;
            return;
        }
    }

    StateSlaveInfo *pSlave = new StateSlaveInfo();
    pSlave->m_pSlave = a_pSlave;
    pSlave->m_uiMask = a_uiMask;
    m_oStateSlaves.InsertTail(pSlave);
}

//-----------------------------------------------------------------------------
// Arrays of parameters and component caches: from the GUI's pile while it is
// in use, else the heap.
//-----------------------------------------------------------------------------

template <class T>
static T *NewGUIArray(TUINT a_uiCount)
{
    if (TGUIMemory::ms_bAllocUsePile) {
        TINT *pMem = (TINT *)TGUINew(sizeof(T) * a_uiCount + 4);
        T *pArray = (T *)(pMem + 1);
        pMem[0] = a_uiCount;
        for (TUINT i = 0; i < a_uiCount; i++)
            new (&pArray[i]) T();
        return pArray;
    }
    return new T[a_uiCount];
}

template <class T>
static void DeleteGUIArray(T *a_pArray)
{
    if (TGUIMemory::ms_oMemoryPile.RawIsInside(a_pArray)) {
        TINT iCount = ((TINT *)a_pArray)[-1];
        for (TINT i = 0; i < iCount; i++)
            a_pArray[i].~T();
    } else {
        delete[] a_pArray;
    }
}

void TGUIWidget::SetStyle(TGUIStyle *a_pStyle)
{
    InvalidateComponentCache(TFALSE);

    if (!a_pStyle) {
        m_pStyle = TNULL;

        if (m_pParameters) {
            DeleteGUIArray(m_pParameters);
            m_pParameters = TNULL;
        }

        if (m_pComponentCaches) {
            DeleteGUIArray(m_pComponentCaches);
            m_pComponentCaches = TNULL;
        }
    } else {
        if (m_pStyle) {
            InvalidateComponentCache(TFALSE);
            m_pStyle = a_pStyle;
            a_pStyle->ApplyFixedWidgetProperties(this);
            return;
        }

        m_pStyle = a_pStyle;

        if (m_pParameters)
            DeleteGUIArray(m_pParameters);

        m_uiNumParameters = m_pStyle->GetParameterCount();

        if (m_pStyle->GetParameterCount() == 0) {
            m_pParameters = TNULL;
        } else {
            m_pParameters = NewGUIArray<PPropertyValue>(m_pStyle->GetParameterCount());
            InitParameters(0, m_pStyle->GetParameterCount());
        }

        if (m_pComponentCaches)
            DeleteGUIArray(m_pComponentCaches);

        m_pComponentCaches = NewGUIArray<TGUIComponentCache>(a_pStyle->GetWidgetInfo()->GetComponentCount());
        m_pStyle->ApplyFixedWidgetProperties(this);
    }
}

void TGUIWidget::InitParameters(TINT a_iFirst, TINT a_iLast)
{
    for (TINT i = a_iFirst; i < a_iLast; i++) {
        const TClass *pType = m_pStyle->GetParameterInfo(i)->GetType();

        if (pType == &TGUITextureSection::ms_oClass)
            m_pParameters[i].SetTObject(TNULL);
        else if (pType == PPropertyValue::TYPE_STRING16)
            m_pParameters[i].SetString16(TNULL);
    }
}

void TGUIWidget::SetParameter(TINT a_iIndex, const TWCHAR *a_wszString)
{
    m_pStyle->GetParameterInfo(a_iIndex);
    m_pParameters[a_iIndex].SetString16(const_cast<TWCHAR *>(a_wszString));
    InvalidateComponentCache(TFALSE);
}

void TGUIWidget::SetParameter(TINT a_iIndex, TGUITextureSection *a_pTextureSection)
{
    m_pStyle->GetParameterInfo(a_iIndex);
    m_pParameters[a_iIndex].SetTObject(a_pTextureSection);
    InvalidateComponentCache(TFALSE);
}

void TGUIWidget::SetParameter(TINT a_iIndex, const PPropertyValue &a_rcValue)
{
    if (m_pStyle->GetParameterInfo(a_iIndex)->GetType() == PPropertyValue::TYPE_UNDEF) {
        m_pParameters[a_iIndex] = a_rcValue;
    } else {
        m_pParameters[a_iIndex] = a_rcValue;
        InvalidateComponentCache(TFALSE);
    }
}

PPropertyValue TGUIWidget::GetParameter(TINT a_iIndex) const
{
    m_pStyle->GetParameterInfo(a_iIndex);
    return m_pParameters[a_iIndex];
}

void TGUIWidget::InvalidateComponentCache(TBOOL a_bRecurse)
{
    if (m_pStyle) {
        for (TINT i = 0; i < ((TGUIWidgetInfo *)GetWidgetInfo())->GetComponentCount(); i++)
            m_pComponentCaches[i].Invalidate();
    }

    if (a_bRecurse == TTRUE) {
        TNodeList<TGUIWidget>::Iterator it = m_oChildren.Begin();
        TNodeList<TGUIWidget>::Iterator itEnd = m_oChildren.End();
        for (; it != itEnd; it++)
            it->InvalidateComponentCache(a_bRecurse);
    }
}

void TGUIWidget::Unknown_0x40Children()
{
    TNodeList<TGUIWidget>::Iterator it = m_oChildren.Begin();
    TNodeList<TGUIWidget>::Iterator itEnd = m_oChildren.End();
    for (; it != itEnd; it++)
        it->Unknown_0x40();
}

static inline const TUINT8 &Min8(const TUINT8 &a_rA, const TUINT8 &a_rB) { return (a_rA <= a_rB) ? a_rA : a_rB; }

void TGUIWidget::NotifyStyleChanged()
{
    TUINT8 uiNumParameters = m_pStyle->GetParameterCount();

    if (uiNumParameters == 0) {
        if (m_pParameters)
            DeleteGUIArray(m_pParameters);
    } else if (m_uiNumParameters != uiNumParameters) {
        PPropertyValue *pParameters = NewGUIArray<PPropertyValue>(uiNumParameters);
        TINT i = 0;

        for (; i < Min8(m_uiNumParameters, uiNumParameters); i++) {
            if (m_pParameters[i].CanBeType(m_pStyle->GetParameterInfo(i)->GetType()))
                pParameters[i] = m_pParameters[i];
            else
                InitParameters(i, 1);
        }

        DeleteGUIArray(m_pParameters);
        m_pParameters = pParameters;
        m_uiNumParameters = uiNumParameters;

        if (i < uiNumParameters)
            InitParameters(i, uiNumParameters);
    }

    InvalidateComponentCache(TFALSE);
}

//-----------------------------------------------------------------------------
// State, focus, input
//-----------------------------------------------------------------------------

void TGUIWidget::SetState(TUINT a_uiMask, TUINT a_uiValue)
{
    TUINT uiOldState = m_uiState;
    TUINT uiNewState = (uiOldState & ~a_uiMask) | (a_uiValue & a_uiMask);
    TUINT uiChanged = uiOldState ^ uiNewState;
    m_uiState = uiNewState;

    const TUINT uiCanFocus = State_Enabled | State_Visible;

    if ((uiOldState & uiCanFocus) == uiCanFocus) {
        if ((uiNewState & uiCanFocus) != uiCanFocus) {
            TGUIScreen *pScreen = GetScreen();
            if (pScreen)
                pScreen->Unk7F267F1C(this);
        }
    } else if ((uiNewState & uiCanFocus) == uiCanFocus && CanFocus()) {
        TGUIScreen *pScreen = GetScreen();
        if (pScreen)
            pScreen->NotifyDescendantCanFocus(this);
    }

    if (uiChanged == 0)
        return;

    InvalidateComponentCache(TFALSE);

    for (TGenericDList::TNode *pNode = m_oStateSlaves.Begin(); pNode != m_oStateSlaves.End(); pNode = pNode->Next()) {
        StateSlaveInfo *pInfo = static_cast<StateSlaveInfo *>(pNode);
        TUINT uiSlaveChanged = pInfo->m_uiMask & uiChanged;
        uiSlaveChanged &= m_uiState ^ pInfo->m_pSlave->m_uiState;

        if (uiSlaveChanged != 0) {
            pInfo->m_pSlave->SetState(uiSlaveChanged, m_uiState & uiSlaveChanged);
            pInfo->m_pSlave->NotifySlaveStateChanged(this, uiSlaveChanged);
        }
    }
}

void TGUIWidget::RemoveFocus()
{
    SetState(State_Focused, 0);

    TNodeList<TGUIWidget>::Iterator it = m_oChildren.Begin();
    TNodeList<TGUIWidget>::Iterator itEnd = m_oChildren.End();
    for (; it != itEnd; it++)
        it->RemoveFocus();
}

TBOOL TGUIWidget::OnButtonPress(TInputInterface::InputEvent *a_pEvent, TUINT a_uiActions)
{
    TGUIWidgetInputEvent oEvent;
    oEvent.m_pEvent = a_pEvent;
    oEvent.m_bHandled = TFALSE;
    m_oInputEmitter.Throw(oEvent);

    if (oEvent.m_bHandled)
        return TTRUE;

    for (TGenericDList::TNode *pNode = m_oActions.Begin(); pNode != m_oActions.End(); pNode = pNode->Next()) {
        TGUIWidgetAction *pAction = static_cast<TGUIWidgetAction *>(pNode);
        if (pAction->GetDoodadID() != a_pEvent->m_iDoodad)
            continue;

        if (pAction->IsEnabled() && pAction->GetLabel()) {
            GetScreen()->m_pInputContext->FireWidgetAction(this, pAction);
            pAction->Throw(this);
        }

        return TTRUE;
    }

    return TFALSE;
}

TBOOL TGUIWidget::OnButtonRepeat(TInputInterface::InputEvent *a_pEvent, TUINT a_uiActions)
{
    TGUIWidgetInputEvent oEvent;
    oEvent.m_pEvent = a_pEvent;
    oEvent.m_bHandled = TFALSE;
    m_oInputEmitter.Throw(oEvent);

    return oEvent.m_bHandled != 0;
}

TBOOL TGUIWidget::OnButtonRelease(TInputInterface::InputEvent *a_pEvent, TUINT a_uiActions)
{
    TGUIWidgetInputEvent oEvent;
    oEvent.m_pEvent = a_pEvent;
    oEvent.m_bHandled = TFALSE;
    m_oInputEmitter.Throw(oEvent);

    return oEvent.m_bHandled != 0;
}

TBOOL TGUIWidget::OnButtonHit(TInputInterface::InputEvent *a_pEvent, TUINT a_uiActions)
{
    TGUIWidgetInputEvent oEvent;
    oEvent.m_pEvent = a_pEvent;
    oEvent.m_bHandled = TFALSE;
    m_oInputEmitter.Throw(oEvent);

    return oEvent.m_bHandled != 0;
}

TBOOL TGUIWidget::OnAxisMove(TInputInterface::InputEvent *a_pEvent, TUINT a_uiActions)
{
    TGUIWidgetInputEvent oEvent;
    oEvent.m_pEvent = a_pEvent;
    oEvent.m_bHandled = TFALSE;
    m_oInputEmitter.Throw(oEvent);

    return oEvent.m_bHandled != 0;
}

TBOOL TGUIWidget::OnPaint(TGUIDisplayContext *a_pDisplayContext)
{
    if (m_pStyle)
        m_pStyle->Paint(a_pDisplayContext, this, m_uiState, m_pParameters, m_pComponentCaches);

    TGUIWidgetPaintEvent oEvent;
    oEvent.m_pDisplayContext = a_pDisplayContext;
    m_oPaintEmitter.Throw(oEvent);

    return TFALSE;
}

//-----------------------------------------------------------------------------
// Properties
//-----------------------------------------------------------------------------

void TGUIWidget::Set_name_property(const PPropertyValue &a_rcValue) { m_strName = a_rcValue.GetTPString8(); }
PPropertyValue TGUIWidget::Get_name_property() const { return PPropertyValue(m_strName); }
void TGUIWidget::Set_xpos_property(const PPropertyValue &a_rcValue) { m_iXPos = a_rcValue.GetInteger(); }
PPropertyValue TGUIWidget::Get_xpos_property() const { return PPropertyValue((TINT)m_iXPos); }
void TGUIWidget::Set_ypos_property(const PPropertyValue &a_rcValue) { m_iYPos = a_rcValue.GetInteger(); }
PPropertyValue TGUIWidget::Get_ypos_property() const { return PPropertyValue((TINT)m_iYPos); }

void TGUIWidget::Set_width_property(const PPropertyValue &a_rcValue)
{
    if (m_iWidth != a_rcValue.GetInteger())
        m_bValidated = TFALSE;

    m_iWidth = a_rcValue.GetInteger();
}

PPropertyValue TGUIWidget::Get_width_property() const { return PPropertyValue((TINT)m_iWidth); }

void TGUIWidget::Set_height_property(const PPropertyValue &a_rcValue)
{
    if (m_iHeight != a_rcValue.GetInteger())
        m_bValidated = TFALSE;

    m_iHeight = a_rcValue.GetInteger();
}

PPropertyValue TGUIWidget::Get_height_property() const { return PPropertyValue((TINT)m_iHeight); }

void TGUIWidget::Set_sizemode_horiz_property(const PPropertyValue &a_rcValue) { m_eSizeModeHoriz = (SizeMode)a_rcValue.GetInteger(); }
PPropertyValue TGUIWidget::Get_sizemode_horiz_property() const { return PPropertyValue((TINT)m_eSizeModeHoriz); }
void TGUIWidget::Set_sizemode_vert_property(const PPropertyValue &a_rcValue) { m_eSizeModeVert = (SizeMode)a_rcValue.GetInteger(); }
PPropertyValue TGUIWidget::Get_sizemode_vert_property() const { return PPropertyValue((TINT)m_eSizeModeVert); }
void TGUIWidget::Set_placemode_property(const PPropertyValue &a_rcValue) { m_ePlaceMode = (PlaceMode)a_rcValue.GetInteger(); }
PPropertyValue TGUIWidget::Get_placemode_property() const { return PPropertyValue((TINT)m_ePlaceMode); }
void TGUIWidget::Set_animsync_property(const PPropertyValue &a_rcValue) { m_fAnimSync = a_rcValue.GetFloat(); }
PPropertyValue TGUIWidget::Get_animsync_property() const { return PPropertyValue(m_fAnimSync); }
void TGUIWidget::Set_alpha_property(const PPropertyValue &a_rcValue) { m_fAlpha = a_rcValue.GetFloat(); }
PPropertyValue TGUIWidget::Get_alpha_property() const { return PPropertyValue(m_fAlpha); }

void TGUIWidget::Set_state_property(const PPropertyValue &a_rcValue, TUINT a_uiMask)
{
    if (a_rcValue.GetBoolean() == TTRUE)
        m_uiState |= a_uiMask;
    else
        m_uiState &= ~a_uiMask;
}

PPropertyValue TGUIWidget::Get_state_property(TUINT a_uiMask) const { return PPropertyValue((unsigned char)((m_uiState & a_uiMask) != 0)); }

void TGUIWidget::Set_style_parameter(const PPropertyValue &a_rcValue, TGUIStyleParameterInfo *a_pParameter)
{
    if (a_rcValue.GetType() == PPropertyValue::TYPE_STRING16)
        SetParameter(a_pParameter->GetIndex(), a_rcValue.GetString16());
    else if (a_rcValue.GetType() == &TGUITextureSection::ms_oClass)
        SetParameter(a_pParameter->GetIndex(), static_cast<TGUITextureSection *>(a_rcValue.GetTObject()));
    else if (a_rcValue.GetType() == PPropertyValue::TYPE_UNDEF)
        SetParameter(a_pParameter->GetIndex(), a_rcValue);
}

PPropertyValue TGUIWidget::Get_style_parameter(TGUIStyleParameterInfo *a_pParameter) const
{
    return GetParameter(a_pParameter->GetIndex());
}

