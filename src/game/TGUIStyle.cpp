// Unit 0x7F268898-0x7F26D1D4: TGUIStyle, as in OpenBarnyard
// (Toshi/Source/TGUI/TGUIStyle.cpp, TGUIStyleRootComponent.cpp,
// TGUIStyleState.cpp, TGUIStyleParameterInfo.cpp). The style is the look of a
// widget class: the states of its root components, its parameters and the
// widget properties it fixes.

#include <new>
#include "toshi/TGUIStyle.h"
#include "game/TGUIVerticalTripletComponent.h"
#include "toshi/TGUIWidget.h"
#include "toshi/TGUIComponent.h"
#include "toshi/TGUIComponentCache.h"
#include "toshi/TGUIManager.h"
#include "toshi/TGUIPropertySpec.h"
#include "toshi/TStringManager.h"
#include "toshi/TPString8Static.h"
#include "toshi/PPropertyReader.h"

TClass *TGUIStyle::GetClass() const { return &ms_oClass; }

TObject *TGUIStyle::CreateTObject() { return new TGUIStyle(); }

TObject *TGUIStyle::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) TGUIStyle(); }

TGUIDeserialisable::PropertySet *TGUIStyle::GetPropertyInfoSet() const { return ms_oPropertySet; }

TGUIDeserialisable::PropertySet *TGUIStyle::GetPropertyInfoOrderedSet() const { return ms_oPropertySetOrdered; }

TGUIStyleParameterInfo::TGUIStyleParameterInfo()
    : m_strName(TPString8()), m_pType(PPropertyValue::TYPE_UNDEF), m_iIndex(-1)
{
    m_pSpec = new TGUIStyleParameterSpec(TPString8(), PPropertyValue::TYPE_UNDEF, ms_oStyleParams,
                                         TFALSE, &TGUIStyle::ms_oClass, 0,
                                         (t_Setter)&TGUIWidget::Set_style_parameter,
                                         (t_Getter)&TGUIWidget::Get_style_parameter);
    m_pSpec->m_pParameter = this;
}

TGUIStyleParameterInfo::~TGUIStyleParameterInfo()
{
    if (m_pSpec)
        delete m_pSpec;
}

TGUIStyleParameterInfo &TGUIStyleParameterInfo::operator=(const TGUIStyleParameterInfo &a_rOther)
{
    m_strName = a_rOther.m_strName;
    m_pType = a_rOther.m_pType;
    m_pSpec->TGUIPropertySpec::operator=(*a_rOther.m_pSpec);
    m_pSpec->m_fnSet = a_rOther.m_pSpec->m_fnSet;
    m_pSpec->m_fnGet = a_rOther.m_pSpec->m_fnGet;
    m_pSpec->m_fnValidate = a_rOther.m_pSpec->m_fnValidate;
    m_iIndex = a_rOther.m_iIndex;
    return *this;
}

TGUIStyleState::TGUIStyleState(const TGUIStyleState &a_rcOther)
{
    TNodeList<TGUIComponent>::TNode *pEnd = &a_rcOther.m_oComponents.m_oRoot;
    TNodeList<TGUIComponent>::TNode *pNode = pEnd->m_pNext;
    while (pNode != pEnd) {
        TGUIComponent *pClone = ((TGUIComponent *)pNode)->Clone();
        pClone->m_pNext = (TGUIComponent *)&m_oComponents.m_oRoot;
        pClone->m_pPrev = (TGUIComponent *)&m_oComponents.m_oRoot;
        m_oComponents.m_oRoot.m_pNext->m_pPrev = (TGUIComponent *)pClone;
        m_oComponents.m_oRoot.m_pNext = (TGUIComponent *)pClone;
        m_oComponents.m_iCount++;
        pNode = pNode->m_pNext;
    }
    m_oRule = a_rcOther.m_oRule;
}

TGUIStyleState *TGUIStyleState::Clone() const
{
    return new TGUIStyleState(*this);
}

TGUIStyleState *TGUIStyleRootComponent::FindState(const TGUIStateRule &a_rcRule)
{
    TNodeList<TGUIStyleState>::Iterator it = m_oStates.Begin();
    TNodeList<TGUIStyleState>::Iterator end = m_oStates.End();
    while (it != end) {
        if (it->m_oRule.m_uiMask == a_rcRule.m_uiMask && it->m_oRule.m_uiValue == a_rcRule.m_uiValue)
            return it;
        it++;
    }
    return TNULL;
}

TGUIStyleState *TGUIStyleRootComponent::CreateState(const TGUIStateRule &a_rcRule)
{
    TGUIStyleState *pState = FindState(a_rcRule);
    if (!pState) {
        pState = new TGUIStyleState(a_rcRule);
        m_oStates.InsertTail(pState);
    }
    return pState;
}

TGUIStyleRootComponent &TGUIStyleRootComponent::operator=(const TGUIStyleRootComponent &a_rcOther)
{
    m_iMarginLeft = a_rcOther.m_iMarginLeft;
    m_iMarginRight = a_rcOther.m_iMarginRight;
    m_iMarginTop = a_rcOther.m_iMarginTop;
    m_iMarginBottom = a_rcOther.m_iMarginBottom;
    for (TNodeList<TGUIStyleState>::Iterator it = a_rcOther.m_oStates.Begin(); it != a_rcOther.m_oStates.End(); it++)
        m_oStates.InsertTail(it->Clone());
    return *this;
}

TGUIStyle::TGUIStyle()
    : m_pRootComponents(TNULL), m_pWidgetInfo(TNULL), m_uiNumParameters(0), m_pParameters(TNULL),
      m_iMarginTop(0), m_iMarginBottom(0), m_iMarginLeft(0), m_iMarginRight(0)
{
}

TGUIStyle::TGUIStyle(const TGUIStyle &a_rcOther)
    : m_pRootComponents(TNULL), m_pWidgetInfo(a_rcOther.m_pWidgetInfo), m_strName(a_rcOther.m_strName),
      m_uiNumParameters(0), m_pParameters(TNULL),
      m_iMarginTop(a_rcOther.m_iMarginTop), m_iMarginBottom(a_rcOther.m_iMarginBottom),
      m_iMarginLeft(a_rcOther.m_iMarginLeft), m_iMarginRight(a_rcOther.m_iMarginRight)
{
    m_uiNumParameters = a_rcOther.m_uiNumParameters;
    m_pParameters = new TGUIStyleParameterInfo[m_uiNumParameters];
    for (TINT i = 0; i < m_uiNumParameters; i++)
        m_pParameters[i] = a_rcOther.m_pParameters[i];

    for (TNodeList<FixedWidgetProperty>::Iterator it = a_rcOther.m_oFixedWidgetProperties.Begin();
         it != a_rcOther.m_oFixedWidgetProperties.End(); it++)
        m_oFixedWidgetProperties.InsertTail(new FixedWidgetProperty(it->m_oKey, it->m_oValue));

    TINT iNumRootComponents = m_pWidgetInfo->GetComponentCount();
    m_pRootComponents = new TGUIStyleRootComponent[iNumRootComponents];
    for (TINT i = 0; i < iNumRootComponents; i++)
        m_pRootComponents[i] = a_rcOther.m_pRootComponents[i];
}

TGUIStyle::~TGUIStyle()
{
    delete[] m_pRootComponents;
    delete[] m_pParameters;
}

void TGUIStyle::InitialiseClass()
{
    TPString8 strCategory = TPString8::Create(TUnk80196050::GetTPString8Pool(), "TGUIStyle");
    ms_oPropertySet = new PropertySet(4, 0);
    ms_oPropertySetOrdered = new PropertySet(4, 0);

    typedef TGUIPropertySpecSimple::t_Setter t_Setter;
    typedef TGUIPropertySpecSimple::t_Getter t_Getter;

    TINT iSortHint = 1;

    AddPropertySpec(ms_oPropertySet, ms_oPropertySetOrdered, new TGUIPropertySpecSimple(
        TPString8::Create(TUnk80196050::GetTPString8Pool(), "name"),
        (t_Setter)&TGUIStyle::Set_name_property, (t_Getter)&TGUIStyle::Get_name_property,
        PPropertyValue::TYPE_TPSTRING8, strCategory, TFALSE, &ms_oClass, 0));
    AddPropertySpec(ms_oPropertySet, ms_oPropertySetOrdered, new TGUIPropertySpecSimple(
        TPString8::Create(TUnk80196050::GetTPString8Pool(), "marginleft"),
        (t_Setter)&TGUIStyle::Set_marginleft_property, (t_Getter)&TGUIStyle::Get_marginleft_property,
        PPropertyValue::TYPE_INT, strCategory, TTRUE, &ms_oClass, iSortHint++));
    AddPropertySpec(ms_oPropertySet, ms_oPropertySetOrdered, new TGUIPropertySpecSimple(
        TPString8::Create(TUnk80196050::GetTPString8Pool(), "marginright"),
        (t_Setter)&TGUIStyle::Set_marginright_property, (t_Getter)&TGUIStyle::Get_marginright_property,
        PPropertyValue::TYPE_INT, strCategory, TTRUE, &ms_oClass, iSortHint++));
    AddPropertySpec(ms_oPropertySet, ms_oPropertySetOrdered, new TGUIPropertySpecSimple(
        TPString8::Create(TUnk80196050::GetTPString8Pool(), "margintop"),
        (t_Setter)&TGUIStyle::Set_margintop_property, (t_Getter)&TGUIStyle::Get_margintop_property,
        PPropertyValue::TYPE_INT, strCategory, TTRUE, &ms_oClass, iSortHint++));
    AddPropertySpec(ms_oPropertySet, ms_oPropertySetOrdered, new TGUIPropertySpecSimple(
        TPString8::Create(TUnk80196050::GetTPString8Pool(), "marginbottom"),
        (t_Setter)&TGUIStyle::Set_marginbottom_property, (t_Getter)&TGUIStyle::Get_marginbottom_property,
        PPropertyValue::TYPE_INT, strCategory, TTRUE, &ms_oClass, iSortHint));
}

void TGUIStyle::DeinitialiseClass()
{
    DestroyPropertySets(ms_oPropertySet, ms_oPropertySetOrdered);
    str_marginbottom.~TPString8Static();
    str_margintop.~TPString8Static();
    str_marginright.~TPString8Static();
    str_marginleft.~TPString8Static();
    str_param.~TPString8Static();
    str_element.~TPString8Static();
    str_state.~TPString8Static();
    str_component.~TPString8Static();
    str_widgetprop.~TPString8Static();
    str_name.~TPString8Static();
    str_widget.~TPString8Static();
    str_type.~TPString8Static();
}

TGUIStyle *TGUIStyle::Clone() const
{
    return new TGUIStyle(*this);
}

void TGUIStyle::Create(const TGUIWidgetInfo *a_pWidgetInfo, const TPString8 &a_rcName)
{
    m_pWidgetInfo = a_pWidgetInfo;
    m_strName = a_rcName;
    TINT iCount = m_pWidgetInfo->GetComponentCount();
    m_pRootComponents = new TGUIStyleRootComponent[iCount];
}

TBOOL TGUIStyle::Deserialise(const PProperties *a_pProperties)
{
    TGUIManager *pManager = TGUIManager::GetSingleton();

    const PPropertyValue *pWidget = GetRequiredProperty(a_pProperties, str_widget.m_oString, PPropertyValue::TYPE_TPSTRING8);
    if (!pWidget)
        return TFALSE;

    const TPString8 *pWidgetName = &pWidget->GetTPString8();
    if (!pManager->FindWidgetClass(*pWidgetName)) {
        {
            TString8 strClass(GetClass()->GetName());
            TString8 strPrefix("Unknown widget class ");
            TString8 strError = strPrefix + *pWidgetName;
            TGUIManager::Error(strClass, strError);
        }
        return TFALSE;
    }

    const PPropertyValue *pName = GetRequiredProperty(a_pProperties, str_name.m_oString, PPropertyValue::TYPE_TPSTRING8);
    if (!pName)
        return TFALSE;

    TPString8 strName = pName->GetTPString8();
    if (pManager->FindStyleInstance(strName)) {
        TString8 strError;
        strError.Format("Duplicate style '%s' defined; ignoring", strName.GetString());
        TGUIManager::Error(GetClass()->GetName(), strError);
        return TFALSE;
    }

    Create(pManager->FindWidgetClass(*pWidgetName), strName);

    if (!TGUIDeserialisable::Deserialise(a_pProperties))
        return TFALSE;

    const PPropertyValue *pParams = GetOptionalProperty(a_pProperties, str_param.m_oString, PPropertyValue::TYPE_ARRAY);
    if (pParams) {
        PPropertyValueArray *pArray = pParams->GetArray();
        for (TINT i = 0; i < pArray->Size(); i++) {
            const PPropertyValue *pParam = pArray->GetValue(i);
            if (pParam->IsType(PPropertyValue::TYPE_TPSTRING8))
                DeclareParameter(pParam->GetTPString8(), PPropertyValue::TYPE_UNDEF);
            else {
                TString8 strError;
                strError.Format("Style '%s' has item in param list of wrong type", strName.GetString());
                TGUIManager::Error(GetClass()->GetName(), strError);
            }
        }
    }

    return DeserialiseRootComponents(a_pProperties) && DeserialiseWidgetProps(a_pProperties);
}

TBOOL TGUIStyle::DeserialiseRootComponents(const PProperties *a_pProperties)
{
    TINT iNumRootComponents = m_pWidgetInfo->GetComponentCount();
    for (TINT i = 0; i < iNumRootComponents; i++) {
        const PPropertyValue *pRootComponent =
            GetOptionalProperty(a_pProperties, str_component.m_oString, m_pWidgetInfo->GetComponentName(i), PPropertyValue::TYPE_PROPS);
        if (!pRootComponent)
            continue;

        const PProperties *pRootProperties = pRootComponent->GetProperties();
        TGUIStyleRootComponent &rRootComponent = m_pRootComponents[i];

        const PPropertyValue *pMargin = GetOptionalProperty(pRootProperties, str_marginleft.m_oString, PPropertyValue::TYPE_INT);
        if (pMargin) rRootComponent.SetMarginLeft(pMargin->GetInteger());
        pMargin = GetOptionalProperty(pRootProperties, str_marginright.m_oString, PPropertyValue::TYPE_INT);
        if (pMargin) rRootComponent.SetMarginRight(pMargin->GetInteger());
        pMargin = GetOptionalProperty(pRootProperties, str_margintop.m_oString, PPropertyValue::TYPE_INT);
        if (pMargin) rRootComponent.SetMarginTop(pMargin->GetInteger());
        pMargin = GetOptionalProperty(pRootProperties, str_marginbottom.m_oString, PPropertyValue::TYPE_INT);
        if (pMargin) rRootComponent.SetMarginBottom(pMargin->GetInteger());

        if (!DeserialiseStates(pRootProperties, &rRootComponent))
            return TFALSE;
    }
    return TTRUE;
}

TBOOL TGUIStyle::DeserialiseStates(const PProperties *a_pProperties, TGUIStyleRootComponent *a_pRootComponent)
{
    TINT iNumStateVars = m_pWidgetInfo->GetStateVarCount();
    TDList<PProperty> &rList = const_cast<PProperties *>(a_pProperties)->GetProperties();
    TDList<PProperty>::Iterator itProperty = rList.Begin();
    const PProperty *pProperty = a_pProperties->FindProperty(str_state.m_oString, itProperty);

    while (pProperty) {
        if (!pProperty->m_oValue.IsType(PPropertyValue::TYPE_PROPS)) {
            TString8 strError;
            strError.Format("TGUIStyle: Incorrect type of 'state' property");
            TGUIManager::Error(strError);
            return TFALSE;
        }

        const PProperties *pStateProperties = pProperty->m_oValue.GetProperties();
        TGUIStateRule oRule;
        oRule.m_uiMask = 0;
        oRule.m_uiValue = 0;

        for (TINT i = 0; i < iNumStateVars; i++) {
            const TGUIStateVarInfo *pStateVar = m_pWidgetInfo->GetStateVarInfo(i);
            const PPropertyValue *pValue = pStateProperties->GetOptionalProperty(pStateVar->m_strName, PPropertyValue::TYPE_BOOL);
            if (pValue) {
                oRule.m_uiMask |= pStateVar->m_uiMask;
                if (pValue->GetBoolean())
                    oRule.m_uiValue |= pStateVar->m_uiMask;
            }
        }

        TGUIStyleState *pStyleState = a_pRootComponent->CreateState(oRule);
        for (TNodeList<TGUIComponent>::Iterator it = pStyleState->GetComponents().Begin();
             it != pStyleState->GetComponents().End(); it++) {
            // Filled by DeserialiseComponents below.
        }
        if (!DeserialiseComponents(pStateProperties, pStyleState->GetComponents()))
            return TFALSE;

        pProperty = a_pProperties->FindProperty(str_state.m_oString, itProperty);
    }
    return TTRUE;
}

TBOOL TGUIStyle::DeserialiseComponents(const PProperties *a_pProperties, TNodeList<TGUIComponent> &a_rComponents)
{
    TDList<PProperty> &rList = const_cast<PProperties *>(a_pProperties)->GetProperties();
    TDList<PProperty>::Iterator itProperty = rList.Begin();
    const PProperty *pProperty = a_pProperties->FindProperty(str_component.m_oString, itProperty);

    while (pProperty) {
        if (!pProperty->m_oValue.IsType(PPropertyValue::TYPE_PROPS)) {
            TString8 strError;
            strError.Format("TGUIStyle: Incorrect type of 'component' property");
            TGUIManager::Error(strError);
            return TFALSE;
        }

        const PProperties *pComponentProperties = pProperty->m_oValue.GetProperties();
        const PPropertyValue *pType = pComponentProperties->GetOptionalProperty(str_type.m_oString, PPropertyValue::TYPE_TPSTRING8);
        if (!pType) {
            TGUIManager::Error(TString8("TGUIStyle: Unspecified component class!"));
            return TFALSE;
        }

        const TClass *pClass = TClass::Find(pType->GetTPString8().GetString(), TNULL);
        if (!pClass) {
            TString8 strError = TString8("TGUIStyle: Unknown component class '") + pType->GetTPString8();
            strError = strError + "'";
            TGUIManager::Error(strError);
            return TFALSE;
        }

        TGUIComponent *pComponent = static_cast<TGUIComponent *>(pClass->CreateObject());
        pComponent->Deserialise(pComponentProperties, this);
        a_rComponents.InsertTail(pComponent);

        pProperty = a_pProperties->FindProperty(str_component.m_oString, itProperty);
    }
    return TTRUE;
}

TBOOL TGUIStyle::DeserialiseWidgetProps(const PProperties *a_pProperties)
{
    const PPropertyValue *pWidgetProps = GetOptionalProperty(a_pProperties, str_widgetprop.m_oString, PPropertyValue::TYPE_PROPS);
    if (!pWidgetProps)
        return TTRUE;

    const PProperties *pProperties = pWidgetProps->GetProperties();
    PropertySet *pSet = m_pWidgetInfo->m_pProperties;

    for (TINT i = 0; i < pSet->Size(); i++) {
        const TGUIPropertySpec *pSpec = (*pSet)[i];
        if (pSpec->IsEnumerated()) {
            const PPropertyValue *pValue = pProperties->GetOptionalProperty(pSpec->GetName(), PPropertyValue::TYPE_TPSTRING8);
            if (pValue)
                SetFixedWidgetProperty(pSpec->GetName(), PPropertyValue(pSpec->GetEnumValue(pValue->GetTPString8())));
        }
        else {
            const PPropertyValue *pValue = pProperties->GetOptionalProperty(pSpec->GetName(), pSpec->GetType());
            if (pValue)
                SetFixedWidgetProperty(pSpec->GetName(), *pValue);
        }
    }
    return TTRUE;
}

TBOOL TGUIStyle::Serialise(PProperties *a_pProperties)
{
    if (!TGUIDeserialisable::Serialise(a_pProperties))
        return TFALSE;

    a_pProperties->AddProperty(str_name.m_oString, PPropertyValue(m_strName));
    a_pProperties->AddProperty(str_widget.m_oString, PPropertyValue(m_pWidgetInfo->m_strWidgetName));

    if (m_uiNumParameters) {
        PPropertyValueArray *pArray = new PPropertyValueArray(m_uiNumParameters);
        for (TINT i = 0; i < m_uiNumParameters; i++)
            pArray->Push(PPropertyValue(m_pParameters[i].m_strName));
        a_pProperties->AddProperty(str_param.m_oString, PPropertyValue(pArray));
    }

    return SerialiseRootComponents(a_pProperties) && SerialiseWidgetProps(a_pProperties);
}

TBOOL TGUIStyle::SerialiseRootComponents(PProperties *a_pProperties)
{
    TINT iNumRootComponents = m_pWidgetInfo->GetComponentCount();
    for (TINT i = 0; i < iNumRootComponents; i++) {
        TGUIStyleRootComponent &rRootComponent = m_pRootComponents[i];
        if (rRootComponent.GetStates().IsEmpty())
            continue;

        PProperties *pRootProperties = new PProperties();
        a_pProperties->AddProperty(str_component.m_oString, m_pWidgetInfo->GetComponentName(i), PPropertyValue(pRootProperties));

        if (rRootComponent.GetMarginLeft() != 0)
            pRootProperties->AddProperty(str_marginleft.m_oString, PPropertyValue(rRootComponent.GetMarginLeft()));
        if (rRootComponent.GetMarginRight() != 0)
            pRootProperties->AddProperty(str_marginright.m_oString, PPropertyValue(rRootComponent.GetMarginRight()));
        if (rRootComponent.GetMarginTop() != 0)
            pRootProperties->AddProperty(str_margintop.m_oString, PPropertyValue(rRootComponent.GetMarginTop()));
        if (rRootComponent.GetMarginBottom() != 0)
            pRootProperties->AddProperty(str_marginbottom.m_oString, PPropertyValue(rRootComponent.GetMarginBottom()));

        SerialiseStates(pRootProperties, &rRootComponent);
    }
    return TTRUE;
}

TBOOL TGUIStyle::SerialiseStates(PProperties *a_pProperties, TGUIStyleRootComponent *a_pRootComponent)
{
    TINT iNumStateVars = m_pWidgetInfo->GetStateVarCount();
    for (TNodeList<TGUIStyleState>::Iterator it = a_pRootComponent->GetStates().Begin();
         it != a_pRootComponent->GetStates().End(); it++) {
        if (it->GetComponents().IsEmpty())
            continue;

        PProperties *pStateProperties = new PProperties();
        a_pProperties->AddProperty(str_state.m_oString, PPropertyValue(pStateProperties));

        const TGUIStateRule &rcRule = it->GetStateRule();
        for (TINT i = 0; i < iNumStateVars; i++) {
            const TGUIStateVarInfo *pStateVar = m_pWidgetInfo->GetStateVarInfo(i);
            if (pStateVar->m_uiMask & rcRule.m_uiMask)
                pStateProperties->AddProperty(pStateVar->m_strName,
                                               PPropertyValue((unsigned char)((pStateVar->m_uiMask & rcRule.m_uiValue) != 0)));
        }
        SerialiseComponents(pStateProperties, it->GetComponents());
    }
    return TTRUE;
}

TBOOL TGUIStyle::SerialiseComponents(PProperties *a_pProperties, TNodeList<TGUIComponent> &a_rComponents)
{
    for (TNodeList<TGUIComponent>::Iterator it = a_rComponents.Begin(); it != a_rComponents.End(); it++) {
        PProperties *pComponentProperties = new PProperties();
        a_pProperties->AddProperty(str_component.m_oString, PPropertyValue(pComponentProperties));
        it->Serialise(pComponentProperties, this);
    }
    return TTRUE;
}

TBOOL TGUIStyle::SerialiseWidgetProps(PProperties *a_pProperties)
{
    if (m_oFixedWidgetProperties.IsEmpty())
        return TTRUE;

    PProperties *pWidgetProperties = new PProperties();
    a_pProperties->AddProperty(str_widgetprop.m_oString, PPropertyValue(pWidgetProperties));

    for (TNodeList<FixedWidgetProperty>::Iterator it = m_oFixedWidgetProperties.Begin();
         it != m_oFixedWidgetProperties.End(); it++) {
        const TGUIPropertySpec *pSpec = m_pWidgetInfo->GetPropertyInfo(it->m_oKey);
        if (pSpec->IsEnumerated())
            pWidgetProperties->AddProperty(it->m_oKey, PPropertyValue(pSpec->GetEnumName(pSpec->GetEnumValue(it->m_oValue.GetTPString8()))));
        else
            pWidgetProperties->AddProperty(it->m_oKey, it->m_oValue);
    }
    return TTRUE;
}

TGUIStyleState *TGUIStyle::GetState(TINT a_iRootComponent, TUINT a_uiState) const
{
    TNodeList<TGUIStyleState> &rStates = m_pRootComponents[a_iRootComponent].m_oStates;
    TNodeList<TGUIStyleState>::Iterator it = rStates.Begin();
    TNodeList<TGUIStyleState>::Iterator end = rStates.End();
    while (it != end) {
        if ((it->m_oRule.m_uiMask & a_uiState) == it->m_oRule.m_uiValue)
            return it;
        it++;
    }
    return TNULL;
}

TINT TGUIStyle::DeclareParameter(const TPString8 &a_rstrName, const TClass *a_pType)
{
    TINT iIndex = FindParameter(a_rstrName);
    if (iIndex == -1) {
        if (!SetParameterCount(m_uiNumParameters + 1))
            return -1;
        iIndex = m_uiNumParameters - 1;
        m_pParameters[iIndex].m_strName = a_rstrName;
        m_pParameters[iIndex].m_pSpec->SetName(a_rstrName);
    }
    m_pParameters[iIndex].m_pType = a_pType;
    m_pParameters[iIndex].m_pSpec->SetType(a_pType);
    UpdateDependentWidgets();
    return iIndex;
}

TINT TGUIStyle::FindParameter(const TPString8 &a_rstrName) const
{
    TPooledString8 *pName = a_rstrName.m_pPtr;
    if (m_uiNumParameters == 0)
        return -1;
    TINT i = 0;
    do {
        if (m_pParameters[i].m_strName.m_pPtr == pName)
            return i;
        i++;
    } while (i < m_uiNumParameters);
    return -1;
}

TBOOL TGUIStyle::SetParameterCount(TINT a_iCount)
{
    if (a_iCount == m_uiNumParameters)
        return TTRUE;
    if ((TUINT)a_iCount > MAX_PARAMETERS)
        return TFALSE;

    TGUIStyleParameterInfo *pOldParameters = m_pParameters;
    if (a_iCount != 0) {
        m_pParameters = new TGUIStyleParameterInfo[a_iCount];
        TINT iNumCopied = (m_uiNumParameters < a_iCount) ? m_uiNumParameters : a_iCount;
        TINT i = 0;
        for (; i < iNumCopied; i++)
            m_pParameters[i] = pOldParameters[i];
        for (; i < a_iCount; i++)
            m_pParameters[i].m_iIndex = i;
    }
    else {
        m_pParameters = TNULL;
    }
    if (pOldParameters)
        delete[] pOldParameters;
    m_uiNumParameters = (TUINT8)a_iCount;
    return TTRUE;
}

const TGUIStyleParameterInfo *TGUIStyle::GetParameterInfo(TINT a_iIndex) const
{
    return &m_pParameters[a_iIndex];
}

const TGUIStyleParameterInfo *TGUIStyle::GetParameterInfo(const TPString8 &a_rstrName) const
{
    TINT iIndex = FindParameter(a_rstrName);
    return (iIndex == -1) ? TNULL : &m_pParameters[iIndex];
}

void TGUIStyle::SetFixedWidgetProperty(const TPString8 &a_rstrName, const PPropertyValue &a_rcValue)
{
    FixedWidgetProperty *pProperty = FindFixedWidgetPropertyPair(a_rstrName);
    if (pProperty)
        pProperty->m_oValue = a_rcValue;
    else
        m_oFixedWidgetProperties.InsertTail(new FixedWidgetProperty(a_rstrName, a_rcValue));
    UpdateDependentWidgets();
}

TGUIStyle::FixedWidgetProperty *TGUIStyle::FindFixedWidgetPropertyPair(const TPString8 &a_rstrName) const
{
    TNodeList<FixedWidgetProperty>::Iterator it = m_oFixedWidgetProperties.Begin();
    TNodeList<FixedWidgetProperty>::Iterator end = m_oFixedWidgetProperties.End();
    while (it != end) {
        if (it->m_oKey == a_rstrName)
            return it;
        it++;
    }
    return TNULL;
}

void TGUIStyle::ApplyFixedWidgetProperties(TGUIDeserialisable *a_pWidget)
{
    TNodeList<FixedWidgetProperty>::Iterator it = m_oFixedWidgetProperties.Begin();
    TNodeList<FixedWidgetProperty>::Iterator end = m_oFixedWidgetProperties.End();
    while (it != end) {
        a_pWidget->SetProperty(it->m_oKey, it->m_oValue);
        it++;
    }
}

void TGUIStyle::Paint(TGUIDisplayContext *a_pDisplayContext, TGUIWidget *a_pWidget, TUINT a_uiState,
                      PPropertyValue *a_pParameters, TGUIComponentCache *a_pCaches)
{
    TINT iNumRootComponents = m_pWidgetInfo->GetComponentCount();
    for (TINT i = 0; i < iNumRootComponents; i++) {
        TGUIStyleState *pState = GetState(i, a_uiState);
        if (!pState)
            continue;

        TGUIStyleRootComponent &rRootComponent = m_pRootComponents[i];
        const TGUIRectangle &rcBBox = a_pCaches[i].GetBBox();
        TGUIRectangle oRect(rcBBox.m_iX + rRootComponent.GetMarginLeft(),
                            rcBBox.m_iY + rRootComponent.GetMarginTop(),
                            rcBBox.m_iWidth - (rRootComponent.GetMarginLeft() + rRootComponent.GetMarginRight()),
                            rcBBox.m_iHeight - (rRootComponent.GetMarginTop() + rRootComponent.GetMarginBottom()));

        for (TNodeList<TGUIComponent>::Iterator it = pState->GetComponents().Begin();
             it != pState->GetComponents().End(); it++)
            it->Paint(a_pDisplayContext, a_pParameters, oRect, &a_pCaches[i]);
    }
}

TBOOL TGUIStyle::HitTest(TGUIWidget *a_pWidget, TINT a_iX, TINT a_iY, TUINT a_uiState,
                         PPropertyValue *a_pParameters, TGUIComponentCache *a_pCaches)
{
    TINT iNumRootComponents = m_pWidgetInfo->GetComponentCount();
    for (TINT i = 0; i < iNumRootComponents; i++) {
        if (!GetState(i, a_uiState))
            continue;

        TGUIStyleRootComponent &rRootComponent = m_pRootComponents[i];
        const TGUIRectangle &rcBBox = a_pCaches[i].GetBBox();
        TINT iLeft = rcBBox.m_iX + rRootComponent.GetMarginLeft();
        TINT iTop = rcBBox.m_iY + rRootComponent.GetMarginTop();
        if (a_iX >= iLeft && a_iY >= iTop &&
            a_iX < iLeft + rcBBox.m_iWidth - (rRootComponent.GetMarginLeft() + rRootComponent.GetMarginRight()) &&
            a_iY < iTop + rcBBox.m_iHeight - (rRootComponent.GetMarginTop() + rRootComponent.GetMarginBottom()))
            return TTRUE;
    }
    return TFALSE;
}

void TGUIStyle::UpdateDependentWidgets()
{
    TNodeList<TGUIManager::TopLevelInfo> *pList = TGUIManager::GetSingleton()->FindStyleReferences(this);
    if (!pList)
        return;

    for (TNodeList<TGUIManager::TopLevelInfo>::Iterator it = pList->Begin(); it != pList->End(); it++) {
        it->m_pWidget->NotifyStyleChanged();
        ApplyFixedWidgetProperties(it->m_pWidget);
    }
    pList->DeleteAll();
    delete pList;
}

void TGUIStyle::Set_name_property(const PPropertyValue &a_rcValue) { m_strName = a_rcValue.GetTPString8(); }
PPropertyValue TGUIStyle::Get_name_property() const { return PPropertyValue(m_strName); }
void TGUIStyle::Set_margintop_property(const PPropertyValue &a_rcValue) { m_iMarginTop = TINT16(a_rcValue.GetInteger()); }
PPropertyValue TGUIStyle::Get_margintop_property() const { return PPropertyValue(TINT(m_iMarginTop)); }
void TGUIStyle::Set_marginbottom_property(const PPropertyValue &a_rcValue) { m_iMarginBottom = TINT16(a_rcValue.GetInteger()); }
PPropertyValue TGUIStyle::Get_marginbottom_property() const { return PPropertyValue(TINT(m_iMarginBottom)); }
void TGUIStyle::Set_marginleft_property(const PPropertyValue &a_rcValue) { m_iMarginLeft = TINT16(a_rcValue.GetInteger()); }
PPropertyValue TGUIStyle::Get_marginleft_property() const { return PPropertyValue(TINT(m_iMarginLeft)); }
void TGUIStyle::Set_marginright_property(const PPropertyValue &a_rcValue) { m_iMarginRight = TINT16(a_rcValue.GetInteger()); }
PPropertyValue TGUIStyle::Get_marginright_property() const { return PPropertyValue(TINT(m_iMarginRight)); }

TGUIDeserialisable::PropertySet *TGUIStyle::ms_oPropertySet = TNULL;
TGUIDeserialisable::TGUIDeserialisable::PropertySet *TGUIStyle::ms_oPropertySetOrdered = TNULL;

TClass TGUIStyle::ms_oClass("TGUIStyle", &TGUIDeserialisable::ms_oClass,
                            TGUIStyle::CreateTObject, TGUIStyle::CreateTObjectInPlace,
                            TGUIStyle::InitialiseClass, TGUIStyle::DeinitialiseClass,
                            0x10000, sizeof(TGUIStyle), 4);

TPString8Static TGUIStyle::str_type("type");
TPString8Static TGUIStyle::str_widget("widget");
TPString8Static TGUIStyle::str_name("name");
TPString8Static TGUIStyle::str_widgetprop("widgetprop");
TPString8Static TGUIStyle::str_component("component");
TPString8Static TGUIStyle::str_state("state");
TPString8Static TGUIStyle::str_element("element");
TPString8Static TGUIStyle::str_param("param");
TPString8Static TGUIStyle::str_marginleft("marginleft");
TPString8Static TGUIStyle::str_marginright("marginright");
TPString8Static TGUIStyle::str_margintop("margintop");
TPString8Static TGUIStyle::str_marginbottom("marginbottom");


TGUIStyleState::~TGUIStyleState()
{
    TNodeList<TGUIComponent>::TNode *pRoot = &m_oComponents.m_oRoot;
    while (pRoot->m_pNext != pRoot) {
        TGUIComponent *pNode = (TGUIComponent *)pRoot->m_pNext;
        pNode->m_pList = TNULL;
        pRoot->m_pNext->m_pNext->m_pPrev = pRoot->m_pNext->m_pPrev;
        pNode->m_pPrev->m_pNext = pNode->m_pNext;
        pNode->m_pNext = pNode;
        pNode->m_pPrev = pNode;
        m_oComponents.m_iCount--;
        if (pNode)
            pNode->Delete();
    }
}

