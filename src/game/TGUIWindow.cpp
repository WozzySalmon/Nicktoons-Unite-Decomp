// Unit 0x7F276650-0x7F279570 (was game/Unk7F276650.cpp): TGUIWindow,
// as in OpenBarnyard (Toshi/Source/TGUI/TGUIWindow.cpp). The class is
// abstract in this game (its create functions return TNULL).

#include <new>
#include "toshi/TGUIWindow.h"
#include "toshi/TGUIPropertySpec.h"
#include "toshi/TGUIManager.h"
#include "toshi/TGUIScreen.h"
#include "toshi/TStringManager.h"
#include "toshi/PPropertyReader.h"

// The class owns four pooled strings and its widget description, all built in
// the static initialiser (they have no C++ names in the original).

TClass *TGUIWindow::GetClass() const { return &ms_oClass; }
TObject *TGUIWindow::CreateTObject() { return TNULL; }
TObject *TGUIWindow::CreateTObjectInPlace(void *a_pPtr) { return TNULL; }

TGUIDeserialisable::PropertySet *TGUIWindow::GetPropertyInfoSet() const { return ms_oPropertySet; }
TGUIDeserialisable::PropertySet *TGUIWindow::GetPropertyInfoOrderedSet() const { return ms_oPropertySetOrdered; }

// The focus map of the copy uses the copied children (OpenBarnyard's copy
// constructor; its RecurseTree call with clone_stateslaves_callback is left
// out, that callback is not known in this game).
TGUIWindow::TGUIWindow(const TGUIWindow &a_rcOther)
    : TGUIWidget(a_rcOther), m_pDefaultFocus(TNULL), m_pLastFocus(TNULL), m_aFocusMap(10, 0)
{
    if (a_rcOther.m_pDefaultFocus)
        m_pDefaultFocus = FindNamedChild(a_rcOther.m_pDefaultFocus->GetName());

    for (TINT i = 0; i < a_rcOther.m_aFocusMap.Size(); i++) {
        const FocusNeighbour &rcEntry = a_rcOther.m_aFocusMap[i];
        if (rcEntry.m_pWidget->GetName().GetString8().Length() == 0) {
            TGUIManager::Error(TString8("TGUIWindow '") + m_strName + "': Source widget has no name!");
        }
        else if (rcEntry.m_pNeighbour->GetName().GetString8().Length() == 0) {
            TGUIManager::Error(TString8("TGUIWindow '") + m_strName + "':" +
                               *GetDirectionName(rcEntry.m_eDirection) + " neighbour of widget '" +
                               rcEntry.m_pWidget->GetName() + "' does not have a name!");
        }
        else {
            SetFocusNeighbour(FindNamedChild(rcEntry.m_pWidget->GetName()), rcEntry.m_eDirection,
                              FindNamedChild(rcEntry.m_pNeighbour->GetName()));
        }
    }
}

TGUIWindow::~TGUIWindow() {}

void TGUIWindow::ResetParameters()
{
    TGUIWidget::ResetParameters();
}

void TGUIWindow::InitialiseClass()
{
    TINT iSortHint = 0;
    TPString8 strCategory = TPString8::Create(TUnk80196050::GetTPString8Pool(), "TGUIWindow");
    CreatePropertySets(ms_oPropertySet, ms_oPropertySetOrdered, *TGUIWidget::ms_oPropertySet);

    TGUIPropertySpec *pDefaultFocus = new TGUIPropertySpecSimple(
        TPString8::Create(TUnk80196050::GetTPString8Pool(), "default_focus"),
        (TGUIPropertySpecSimple::t_Setter)&TGUIWindow::Set_default_focus_property,
        (TGUIPropertySpecSimple::t_Getter)&TGUIWindow::Get_default_focus_property,
        PPropertyValue::TYPE_TPSTRING8, strCategory, TFALSE, &ms_oClass, iSortHint++);
    ms_oPropertySet->Push(pDefaultFocus);
    static_cast<OrderedPropertySet *>(ms_oPropertySetOrdered)->Push(pDefaultFocus);

    // Each component name goes in through its own pointer to the widget info
    // (the original loads the address again before each one).
    {
        TGUIWidgetInfo *pInfo = &ms_pWidgetInfo;
        pInfo->AddComponentName(TPString8::Create(TUnk80196050::GetTPString8Pool(), "background"));
    }
    {
        TGUIWidgetInfo *pInfo = &ms_pWidgetInfo;
        pInfo->AddComponentName(TPString8::Create(TUnk80196050::GetTPString8Pool(), "border"));
    }
    ms_pWidgetInfo.SetWidgetName(TPString8::Create(TUnk80196050::GetTPString8Pool(), "TGUIWindow"));
    ms_pWidgetInfo.SetWidgetLabel(TPString8::Create(TUnk80196050::GetTPString8Pool(), "Window"));
    ms_pWidgetInfo.SetProperties(ms_oPropertySet, ms_oPropertySetOrdered);
    ms_pWidgetInfo.AddStateVars(TGUIWidget::ms_oWidgetInfo.GetStateVarSet());
    ms_pWidgetInfo.SetConcrete(TFALSE);
    ms_pWidgetInfo.ShrinkComponentNames();
    TGUIManager::AddWidgetClass(&ms_pWidgetInfo);
}

void TGUIWindow::DeinitialiseClass()
{
    ms_pWidgetInfo.Clear();
    PropertySet::Iterator it = ms_oPropertySet->Begin();
    PropertySet::Iterator itEnd = ms_oPropertySet->End();
    for (; it.Index() != itEnd.Index(); ++it) {
        if (*it)
            delete *it;
    }

    if (ms_oPropertySet)
        delete ms_oPropertySet;
    if (ms_oPropertySetOrdered)
        delete ms_oPropertySetOrdered;

    ms_oPropertySet = TNULL;
    ms_oPropertySetOrdered = TNULL;
}

TBOOL TGUIWindow::Deserialise(const PProperties *a_pProperties)
{
    if (!TGUIWidget::Deserialise(a_pProperties))
        return TFALSE;

    const PPropertyValue *pValue = a_pProperties->GetProperty(str_default_focus.m_oString);
    if (pValue) {
        if (!pValue->IsType(PPropertyValue::TYPE_TPSTRING8)) {
            TGUIManager::Error(TString8("Incorrect type for property 'default_focus'"));
            return TFALSE;
        }
        Set_default_focus_property(*pValue);
    }

    if (!DeserialiseFocusMap(a_pProperties))
        return TFALSE;
    if (!DeserialiseStateSlaves(a_pProperties))
        return TFALSE;
    return TTRUE;
}

TBOOL TGUIWindow::DeserialiseFocusMap(const PProperties *a_pProperties)
{
    const PPropertyValue *pFocusMap = GetOptionalProperty(a_pProperties, str_focusmap.m_oString, PPropertyValue::TYPE_PROPS);
    if (!pFocusMap)
        return TTRUE;

    PProperties *pProperties = pFocusMap->GetProperties();
    TDList<PProperty>::Iterator it = pProperties->GetProperties().IteratorBegin();
    TDList<PProperty>::Iterator itEnd = pProperties->GetProperties().IteratorEnd();
    for (; it != itEnd; ++it) {
        TPString8 strWidget = it->GetName().GetName();
        TPString8 strDirection = it->GetName().GetSubName();
        const PPropertyValue &rcValue = it->GetValue();

        TGUIWidget *pWidget = FindNamedChild(strWidget);
        if (!pWidget) {
            TGUIManager::Error(TString8("TGUIWindow '") + m_strName + "': Unknown widget '" + strWidget + "' found in focusmap!");
            continue;
        }
        NeighbourDirection eDirection = GetDirectionEnum(strDirection);
        if (eDirection == NeighbourDirection_NUMOF) {
            TGUIManager::Error(TString8("TGUIWindow '") + m_strName + "': Child widget '" + strWidget + "' has illegal neighbour direction '" + strDirection + "' in focusmap!");
            continue;
        }

        if (!rcValue.IsType(PPropertyValue::TYPE_TPSTRING8)) {
            TGUIManager::Error(TString8("TGUIWindow '") + m_strName + "': Child widget '" + strWidget + "' has illegal neighbour type in focusmap!");
            continue;
        }

        TGUIWidget *pNeighbour = FindNamedChild(rcValue.GetTPString8());
        if (!pNeighbour) {
            TGUIManager::Error(TString8("TGUIWindow '") + m_strName + "': Child widget '" + strWidget + "' has unkown neighbour '" + rcValue.GetTPString8() + "' in direction '" + strDirection + "' in focusmap!");
            continue;
        }

        // Pushed through a reference: the original keeps the entry's
        // address in a register for the search and the copy.
        const FocusNeighbour &rcEntry = FocusNeighbour(FocusKey(pWidget, eDirection), pNeighbour);
        m_aFocusMap.Push(rcEntry);
    }

    return TTRUE;
}

TBOOL TGUIWindow::DeserialiseStateSlaves(const PProperties *a_pProperties)
{
    const PPropertyValue *pValue = GetOptionalProperty(a_pProperties, str_stateslaves.m_oString, PPropertyValue::TYPE_PROPS);
    if (!pValue)
        return TTRUE;

    PProperties *pProperties = pValue->GetProperties();
    TDList<PProperty>::Iterator it;
    for (it = pProperties->GetProperties().IteratorBegin(); it != pProperties->GetProperties().IteratorEnd(); ++it) {
        PProperty *pProperty = it;
        const TPString8 &rcMasterName = pProperty->GetName().GetName();
        TGUIWidget *pMaster = (m_strName == rcMasterName) ? this : FindNamedChild(rcMasterName);
        const TPString8 &rcSlaveName = pProperty->GetName().GetSubName();
        TGUIWidget *pSlave = (m_strName == rcSlaveName) ? this : FindNamedChild(rcSlaveName);

        if (!pMaster) {
            TGUIManager::Error(TString8("TGUIWidget: Unknown child widget '") + rcSlaveName +
                               "' given for master of state slave");
            continue;
        }
        if (!pSlave) {
            TGUIManager::Error(TString8("TGUIWidget: Unknown child widget '") + rcSlaveName +
                               "' given for slave of state master");
            continue;
        }

        pValue = &pProperty->GetValue();
        TUINT uiMask = 0;
        if (pValue->GetType() == PPropertyValue::TYPE_TPSTRING8) {
            const TGUIStateVarInfo *pStateVar = ((TGUIWidgetInfo *)pMaster->GetWidgetInfo())->GetStateVarInfo(pValue->GetTPString8());
            if (!pStateVar) {
                TGUIManager::Error(TString8("TGUIWidget: Unknown state '") + rcSlaveName + "' for state slave");
                continue;
            }
            uiMask = pStateVar->m_uiMask;
        }
        else if (pValue->GetType() == PPropertyValue::TYPE_ARRAY) {
            PPropertyValueArray *pArray = pValue->GetArray();
            TArray<PPropertyValue>::Iterator itState = pArray->Begin();
            TArray<PPropertyValue>::Iterator itEnd = pArray->End();
            for (; itState != itEnd; ++itState) {
                const PPropertyValue *pState = itState.operator->();
                if (pState->GetType() != PPropertyValue::TYPE_TPSTRING8)
                    continue;
                const TGUIStateVarInfo *pStateVar = ((TGUIWidgetInfo *)pMaster->GetWidgetInfo())->GetStateVarInfo(pState->GetTPString8());
                if (!pStateVar)
                    TGUIManager::Error(TString8("TGUIWidget: Unknown state '") + rcSlaveName + "' for state slave");
                else
                    uiMask |= pStateVar->m_uiMask;
            }
        }
        else {
            TGUIManager::Error(TString8("TGUIWidget: Incorrect type of 'stateslave' property"));
            continue;
        }

        pMaster->AddStateSlave(pSlave, uiMask);
    }

    return TTRUE;
}

TBOOL TGUIWindow::Serialise(PProperties *a_pProperties)
{
    if (!TGUIWidget::Serialise(a_pProperties))
        return TFALSE;

    if (m_pDefaultFocus)
        a_pProperties->AddProperty(str_default_focus.m_oString, PPropertyValue(m_pDefaultFocus->GetName()));

    if (!SerialiseFocusMap(a_pProperties))
        return TFALSE;

    PProperties *pStateSlaves = new PProperties(a_pProperties);
    SerialiseStateSlavesData oData;
    oData.pWindow = this;
    oData.pProperties = pStateSlaves;

    RecurseTree(TNULL, TNULL, &TGUIWidget::serialise_stateslaves_callback, &oData);

    if (!pStateSlaves->GetProperties().IsEmpty()) {
        pStateSlaves->Sort();
        a_pProperties->AddProperty(str_stateslaves.m_oString, PPropertyValue(pStateSlaves));
    }
    else {
        delete pStateSlaves;
    }
    return TTRUE;
}

TBOOL TGUIWindow::SerialiseFocusMap(PProperties *a_pProperties)
{
    PProperties *pProperties = new PProperties();
    a_pProperties->AddProperty(str_focusmap.m_oString, PPropertyValue(pProperties));

    TArray<FocusNeighbour>::Iterator it = m_aFocusMap.Begin();
    TArray<FocusNeighbour>::Iterator itEnd = m_aFocusMap.End();
    for (; it.Index() != itEnd.Index(); ++it) {
        // The key part is copied out (three loads, then the widget twice).
        FocusKey oKey = *it;
        TGUIWidget *pNeighbour = (*it).m_pNeighbour;
        if (oKey.m_pWidget->GetName().GetString8().Length() == 0) {
            TGUIManager::Error(TString8("TGUIWindow '") + m_strName + "': Source widget has no name!");
        }
        else if (pNeighbour->GetName().GetString8().Length() == 0) {
            TGUIManager::Error(TString8("TGUIWindow '") + m_strName + "':" +
                               *GetDirectionName(oKey.m_eDirection) + " neighbour of widget '" +
                               oKey.m_pWidget->GetName() + "' does not have a name!");
        }
        else {
            pProperties->AddProperty(oKey.m_pWidget->GetName(), *GetDirectionName(oKey.m_eDirection),
                                     PPropertyValue(pNeighbour->GetName()));
        }
    }

    pProperties->Sort();
    return TTRUE;
}

TBOOL TGUIWidget::serialise_stateslaves_callback(TGUIWidget *a_pWidget, void *a_pUserData)
{
    PProperties *pProperties = ((TGUIWindow::SerialiseStateSlavesData *)a_pUserData)->pProperties;
    if (a_pWidget->GetName().GetString8().Length() == 0) {
        if (!a_pWidget->GetStateSlaveList().IsEmpty())
            TGUIManager::Error(TString8("TGUIWindow: Can't store slave states of widget without a name!"));
        return TTRUE;
    }

    // The list is read through the getter in the loop test: the loop pass
    // hoists the end address and reload spills it after the temporaries
    // (0x28), where a local end iterator would sit at 0x18.
    for (StateSlaveInfo *pInfo = a_pWidget->GetStateSlaveList().Begin();
         pInfo != a_pWidget->GetStateSlaveList().End(); pInfo = static_cast<StateSlaveInfo *>(pInfo->Next())) {
        TGUIWidget *pSlave = pInfo->m_pSlave;
        TUINT uiMask = pInfo->m_uiMask;
        if (pSlave->GetName().GetString8().Length() == 0) {
            TGUIManager::Error(TString8("TGUIWindow: Can't store slave widget withou a name!"));
            continue;
        }

        PPropertyValueArray *pStates = new PPropertyValueArray(8);
        const TGUIWidgetInfo *pWidgetInfo = (TGUIWidgetInfo *)pSlave->GetWidgetInfo();
        for (TINT i = 0; i < pWidgetInfo->GetStateVarCount(); i++) {
            const TGUIStateVarInfo *pStateVar = pWidgetInfo->GetStateVarInfo(i);
            if (pStateVar->m_uiMask & uiMask)
                pStates->Push(PPropertyValue(pStateVar->m_strName));
        }
        pProperties->AddProperty(a_pWidget->GetName(), pSlave->GetName(), PPropertyValue(pStates));
    }

    return TTRUE;
}

TGUIWidget *TGUIWindow::GetFocusNeighbour(TGUIWidget *a_pWidget, NeighbourDirection a_eDirection)
{
    FocusMap::Iterator it = m_aFocusMap.Find(FocusNeighbour(FocusKey(a_pWidget, a_eDirection)));
    if (it == m_aFocusMap.End())
        return TNULL;
    return it->m_pNeighbour;
}

void TGUIWindow::NotifyParentChange(TGUIWidget *a_pParent)
{
    if (a_pParent) {
        const TClass *pScreenClass = &TGUIScreen::ms_oClass;
        a_pParent->GetClass()->IsA(pScreenClass);
        m_pLastFocus = m_pDefaultFocus;
    }
    TGUIWidget::NotifyParentChange(a_pParent);
}

void TGUIWindow::NotifyDescendantRemoval(TGUIWidget *a_pWidget)
{
    if (a_pWidget == m_pLastFocus)
        m_pLastFocus = TNULL;
    if (a_pWidget == m_pDefaultFocus)
        m_pDefaultFocus = TNULL;

    FocusMap::Iterator it = m_aFocusMap.Begin();
    FocusMap::Iterator itEnd = m_aFocusMap.End();
    for (; it.Index() != itEnd.Index(); ++it) {
        // Both members' addresses are taken (each it-> has its own end
        // test) before either pointer is read, then both are read before
        // either test.
        TGUIWidget *&rpWidget = it->m_pWidget;
        TGUIWidget *&rpNeighbour = it->m_pNeighbour;
        TGUIWidget *pWidget = rpWidget;
        TGUIWidget *pNeighbour = rpNeighbour;
        if (pWidget == a_pWidget || pNeighbour == a_pWidget) {
            FocusMap::Iterator itPrev = it;
            --itPrev;
            m_aFocusMap.Erase(it);
            it = itPrev;
        }
    }

    TGUIWidget::NotifyDescendantRemoval(a_pWidget);
}

void TGUIWindow::NotifyFocusLost(TGUIWidget *a_pNewFocus, TGUIWidget *a_pOldFocus)
{
    m_pLastFocus = (a_pOldFocus != this) ? a_pOldFocus : TNULL;
    TGUIWidget::NotifyFocusLost(a_pNewFocus, a_pOldFocus);
}

void TGUIWindow::NotifyFocusGained(TGUIWidget *a_pNewFocus, TGUIWidget *a_pOldFocus)
{
    TGUIWidget::NotifyFocusGained(a_pNewFocus, a_pOldFocus);
}

TGUIWidget *TGUIWindow::GetAutoFocus()
{
    if (m_pLastFocus && m_pLastFocus->AcceptsFocus() && m_pLastFocus->CanFocus())
        return m_pLastFocus;

    if (!m_pDefaultFocus)
        return this;

    if (m_pDefaultFocus->AcceptsFocus() && m_pDefaultFocus->CanFocus())
        return m_pDefaultFocus;

    TGUIWidget *pWidget = TNULL;
    if (m_pDefaultFocus) {
        pWidget = FindFocusNeighbour(m_pDefaultFocus, NeighbourDirection_South);
        if (pWidget)
            return pWidget;
        pWidget = FindFocusNeighbour(m_pDefaultFocus, NeighbourDirection_North);
        if (pWidget)
            return pWidget;
        pWidget = FindFocusNeighbour(m_pDefaultFocus, NeighbourDirection_East);
        if (pWidget)
            return pWidget;
        pWidget = FindFocusNeighbour(m_pDefaultFocus, NeighbourDirection_West);
        if (pWidget)
            return pWidget;
    }

    return this;
}

TGUIWidget *TGUIWindow::FindFocusNeighbour(TGUIWidget *a_pWidget, NeighbourDirection a_eDirection)
{
    TGUIWidget *pNeighbour = GetFocusNeighbour(a_pWidget, a_eDirection);
    for (TINT i = 0; i < 32; i++) {
        if (!pNeighbour || pNeighbour == a_pWidget)
            return TNULL;
        if (pNeighbour->AcceptsFocus() && pNeighbour->CanFocus())
            return pNeighbour;
        pNeighbour = GetFocusNeighbour(pNeighbour, a_eDirection);
    }
    return TNULL;
}

void TGUIWindow::Set_default_focus_property(const PPropertyValue &a_rcValue)
{
    m_pDefaultFocus = FindNamedChild(a_rcValue.GetTPString8());
}

PPropertyValue TGUIWindow::Get_default_focus_property() const
{
    if (!m_pDefaultFocus)
        return PPropertyValue(TPString8());
    return PPropertyValue(m_pDefaultFocus->GetName());
}

TGUIDeserialisable::PropertySet *TGUIWindow::ms_oPropertySet = TNULL;
TGUIDeserialisable::PropertySet *TGUIWindow::ms_oPropertySetOrdered = TNULL;

TClass TGUIWindow::ms_oClass("TGUIWindow", &TGUIWidget::ms_oClass, TGUIWindow::CreateTObject,
                             TGUIWindow::CreateTObjectInPlace, TGUIWindow::InitialiseClass,
                             TGUIWindow::DeinitialiseClass, 0x10000, sizeof(TGUIWindow), 1);

TGUIWidgetInfo TGUIWindow::ms_pWidgetInfo;
TPString8Static TGUIWindow::str_focusmap("focusmap");
TPString8Static TGUIWindow::str_neighbour("neighbour");
TPString8Static TGUIWindow::str_default_focus("default_focus");
TPString8Static TGUIWindow::str_stateslaves("stateslaves");
