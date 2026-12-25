// Unit 0x7F268898-0x7F26D1D4: TGUIStyle, as in OpenBarnyard
// (Toshi/Source/TGUI/TGUIStyle.cpp, TGUIStyleRootComponent.cpp,
// TGUIStyleState.cpp, TGUIStyleParameterInfo.cpp). The style is the look of a
// widget class: the states of its root components, its parameters and the
// widget properties it fixes.

#include <new>
#include "toshi/TGUIStyle.h"
#include "toshi/TMath.h"
#include "game/TGUIVerticalTripletComponent.h"
#include "toshi/TGUIWidget.h"
#include "toshi/TGUIComponent.h"
#include "toshi/TGUIComponentCache.h"
#include "toshi/TGUIManager.h"
#include "toshi/TGUIPropertySpec.h"
#include "toshi/TStringManager.h"
#include "toshi/TPString8Static.h"
#include "toshi/PPropertyReader.h"

extern TPString8 g_strStyleParams;

TClass *TGUIStyle::GetClass() const { return &ms_oClass; }

TObject *TGUIStyle::CreateTObject() { return new TGUIStyle(); }

TObject *TGUIStyle::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) TGUIStyle(); }

TGUIDeserialisable::PropertySet *TGUIStyle::GetPropertyInfoSet() const { return ms_oPropertySet; }

TGUIDeserialisable::PropertySet *TGUIStyle::GetPropertyInfoOrderedSet() const { return ms_oPropertySetOrdered; }

TGUIStyleParameterInfo::TGUIStyleParameterInfo()
    : m_strName(TPString8()), m_pType(PPropertyValue::TYPE_UNDEF), m_iIndex(-1)
{
    m_pSpec = new TGUIStyleParameterSpec(TPString8(), PPropertyValue::TYPE_UNDEF, g_strStyleParams,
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
    *m_pSpec = *a_rOther.m_pSpec;
    m_iIndex = a_rOther.m_iIndex;
    return *this;
}

TGUIStyleState::TGUIStyleState(const TGUIStyleState &a_rcOther)
{
    TNodeList<TGUIComponent>::Iterator it = a_rcOther.m_oComponents.Begin();
    TNodeList<TGUIComponent>::Iterator end = a_rcOther.m_oComponents.End();
    for (; it != end; it++)
        m_oComponents.InsertTail(it->Clone());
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
    for (; it != end; it++) {
        TGUIStyleState *pState = it;
        TGUIStateRule oRule;
        pState->GetStateRule(oRule);
        if (oRule == a_rcRule)
            return pState;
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
    TNodeList<TGUIStyleState>::Iterator it = a_rcOther.m_oStates.Begin();
    TNodeList<TGUIStyleState>::Iterator end = a_rcOther.m_oStates.End();
    for (; it != end; it++)
        m_oStates.InsertTail(*it->Clone());
    return *this;
}

TGUIStyle::TGUIStyle()
    : m_pRootComponents(TNULL), m_pWidgetInfo(TNULL), m_uiNumParameters(0), m_pParameters(TNULL),
      m_iMarginTop(0), m_iMarginBottom(0), m_iMarginLeft(0), m_iMarginRight(0)
{
}

TGUIStyle::TGUIStyle(const TGUIStyle &a_rcOther)
    : TGUIDeserialisable(a_rcOther), m_pRootComponents(TNULL), m_pWidgetInfo(a_rcOther.m_pWidgetInfo), m_strName(a_rcOther.m_strName),
      m_uiNumParameters(0), m_pParameters(TNULL),
      m_iMarginTop(a_rcOther.m_iMarginTop), m_iMarginBottom(a_rcOther.m_iMarginBottom),
      m_iMarginLeft(a_rcOther.m_iMarginLeft), m_iMarginRight(a_rcOther.m_iMarginRight)
{
    m_uiNumParameters = a_rcOther.m_uiNumParameters;
    m_pParameters = new TGUIStyleParameterInfo[m_uiNumParameters];
    for (TINT i = 0; i < m_uiNumParameters; i++)
        m_pParameters[i] = a_rcOther.m_pParameters[i];

    TNodeList<FixedWidgetProperty>::Iterator it = a_rcOther.m_oFixedWidgetProperties.Begin();
    TNodeList<FixedWidgetProperty>::Iterator end = a_rcOther.m_oFixedWidgetProperties.End();
    for (; it != end; it++)
        m_oFixedWidgetProperties.InsertTail(new FixedWidgetProperty(*it));

    m_pRootComponents = new TGUIStyleRootComponent[m_pWidgetInfo->GetComponentCount()];
    for (TINT i = 0; i < m_pWidgetInfo->GetComponentCount(); i++)
        m_pRootComponents[i] = a_rcOther.m_pRootComponents[i];
}

TGUIStyle::~TGUIStyle()
{
    delete[] m_pRootComponents;
    delete[] m_pParameters;
}

// Each spec is its own variable, pushed straight onto both sets (with
// AddPropertySpec the spec is copied into the inline's parameter after the
// name temporary is destroyed, and both pushes share one address register).
void TGUIStyle::InitialiseClass()
{
    TINT iSortHint = 0;
    TPString8 strCategory = TPString8::Create(TStringPools::GetTPString8Pool(), "TGUIStyle");
    ms_oPropertySet = new PropertySet(4, 0);
    ms_oPropertySetOrdered = new PropertySet(4, 0);

    typedef TGUIPropertySpecSimple::t_Setter t_Setter;
    typedef TGUIPropertySpecSimple::t_Getter t_Getter;

    TGUIPropertySpec *pName = new TGUIPropertySpecSimple(
        TPString8::Create(TStringPools::GetTPString8Pool(), "name"),
        (t_Setter)&TGUIStyle::Set_name_property, (t_Getter)&TGUIStyle::Get_name_property,
        PPropertyValue::TYPE_TPSTRING8, strCategory, TFALSE, &ms_oClass, iSortHint++);
    ms_oPropertySet->Push(pName);
    static_cast<OrderedPropertySet *>(ms_oPropertySetOrdered)->Push(pName);
    TGUIPropertySpec *pMarginLeft = new TGUIPropertySpecSimple(
        TPString8::Create(TStringPools::GetTPString8Pool(), "marginleft"),
        (t_Setter)&TGUIStyle::Set_marginleft_property, (t_Getter)&TGUIStyle::Get_marginleft_property,
        PPropertyValue::TYPE_INT, strCategory, TTRUE, &ms_oClass, iSortHint++);
    ms_oPropertySet->Push(pMarginLeft);
    static_cast<OrderedPropertySet *>(ms_oPropertySetOrdered)->Push(pMarginLeft);
    TGUIPropertySpec *pMarginRight = new TGUIPropertySpecSimple(
        TPString8::Create(TStringPools::GetTPString8Pool(), "marginright"),
        (t_Setter)&TGUIStyle::Set_marginright_property, (t_Getter)&TGUIStyle::Get_marginright_property,
        PPropertyValue::TYPE_INT, strCategory, TTRUE, &ms_oClass, iSortHint++);
    ms_oPropertySet->Push(pMarginRight);
    static_cast<OrderedPropertySet *>(ms_oPropertySetOrdered)->Push(pMarginRight);
    TGUIPropertySpec *pMarginTop = new TGUIPropertySpecSimple(
        TPString8::Create(TStringPools::GetTPString8Pool(), "margintop"),
        (t_Setter)&TGUIStyle::Set_margintop_property, (t_Getter)&TGUIStyle::Get_margintop_property,
        PPropertyValue::TYPE_INT, strCategory, TTRUE, &ms_oClass, iSortHint++);
    ms_oPropertySet->Push(pMarginTop);
    static_cast<OrderedPropertySet *>(ms_oPropertySetOrdered)->Push(pMarginTop);
    TGUIPropertySpec *pMarginBottom = new TGUIPropertySpecSimple(
        TPString8::Create(TStringPools::GetTPString8Pool(), "marginbottom"),
        (t_Setter)&TGUIStyle::Set_marginbottom_property, (t_Getter)&TGUIStyle::Get_marginbottom_property,
        PPropertyValue::TYPE_INT, strCategory, TTRUE, &ms_oClass, iSortHint++);
    ms_oPropertySet->Push(pMarginBottom);
    static_cast<OrderedPropertySet *>(ms_oPropertySetOrdered)->Push(pMarginBottom);
}

void TGUIStyle::DeinitialiseClass()
{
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

    const PPropertyValue *pValue = GetRequiredProperty(a_pProperties, str_widget.m_oString, PPropertyValue::TYPE_TPSTRING8);
    if (!pValue)
        return TFALSE;

    const TGUIWidgetInfo *pWidgetInfo = pManager->FindWidgetClass(pValue->GetTPString8());
    if (!pWidgetInfo) {
        TGUIManager::Error(TString8(GetClass()->GetName()), TString8("Unknown widget class ") + pValue->GetTPString8());
        return TFALSE;
    }

    pValue = GetRequiredProperty(a_pProperties, str_name.m_oString, PPropertyValue::TYPE_TPSTRING8);
    if (!pValue)
        return TFALSE;

    TPString8 strName = pValue->GetTPString8();
    if (pManager->FindStyleInstance(strName)) {
        TGUIManager::Error(TString8(GetClass()->GetName()),
                           TString8().Format("Duplicate style '%s' defined; ignoring", strName.GetString()));
        return TFALSE;
    }

    Create(pWidgetInfo, strName);

    if (!TGUIDeserialisable::Deserialise(a_pProperties))
        return TFALSE;

    pValue = GetOptionalProperty(a_pProperties, str_param.m_oString, PPropertyValue::TYPE_ARRAY);
    if (pValue) {
        PPropertyValueArray *pArray = pValue->GetArray();
        for (TINT i = 0; i < pArray->Size(); i++) {
            PPropertyValue *pParam = pArray->GetValue(i);
            if (!pParam->IsType(PPropertyValue::TYPE_TPSTRING8)) {
                TGUIManager::Error(TString8(GetClass()->GetName()),
                                   TString8().Format("Style '%s' has item in param list of wrong type", strName.GetString()));
            }
            else
                DeclareParameter(pParam->GetTPString8(), PPropertyValue::TYPE_UNDEF);
        }
    }

    return DeserialiseRootComponents(a_pProperties) && DeserialiseWidgetProps(a_pProperties);
}

TBOOL TGUIStyle::DeserialiseRootComponents(const PProperties *a_pProperties)
{
    TINT iNumRootComponents = m_pWidgetInfo->GetComponentCount();
    for (TINT i = 0; i < iNumRootComponents; i++) {
        const PPropertyValue *pValue =
            GetOptionalProperty(a_pProperties, str_component.m_oString, m_pWidgetInfo->GetComponentName(i), PPropertyValue::TYPE_PROPS);
        if (pValue) {
            const PProperties *pRootProperties = pValue->GetProperties();

            pValue = GetOptionalProperty(pRootProperties, str_marginleft.m_oString, PPropertyValue::TYPE_INT);
            if (pValue)
                m_pRootComponents[i].SetMarginLeft(pValue->GetInteger());
            pValue = GetOptionalProperty(pRootProperties, str_marginright.m_oString, PPropertyValue::TYPE_INT);
            if (pValue)
                m_pRootComponents[i].SetMarginRight(pValue->GetInteger());
            pValue = GetOptionalProperty(pRootProperties, str_margintop.m_oString, PPropertyValue::TYPE_INT);
            if (pValue)
                m_pRootComponents[i].SetMarginTop(pValue->GetInteger());
            pValue = GetOptionalProperty(pRootProperties, str_marginbottom.m_oString, PPropertyValue::TYPE_INT);
            if (pValue)
                m_pRootComponents[i].SetMarginBottom(pValue->GetInteger());

            if (!DeserialiseStates(pRootProperties, &m_pRootComponents[i]))
                return TFALSE;
        }
    }
    return TTRUE;
}

TBOOL TGUIStyle::DeserialiseStates(const PProperties *a_pProperties, TGUIStyleRootComponent *a_pRootComponent)
{
    TINT iNumStateVars = m_pWidgetInfo->GetStateVarCount();
    TQList<PProperty>::Iterator itProperty = const_cast<PProperties *>(a_pProperties)->GetProperties().Begin();
    const PProperty *pProperty;

    while ((pProperty = a_pProperties->FindProperty(str_state.m_oString, itProperty)) != TNULL) {
        const PPropertyValue *pValue = &pProperty->m_oValue;
        if (!pValue->IsType(PPropertyValue::TYPE_PROPS)) {
            TString8 strError;
            TGUIManager::Error(strError.Format("TGUIStyle: Incorrect type of 'state' property"));
            return TFALSE;
        }

        const PProperties *pStateProperties = pValue->GetProperties();
        TGUIStateRule oRule;
        for (TINT i = 0; i < iNumStateVars; i++) {
            const TGUIStateVarInfo *pStateVar = m_pWidgetInfo->GetStateVarInfo(i);
            pValue = GetOptionalProperty(pStateProperties, pStateVar->m_strName, PPropertyValue::TYPE_BOOL);
            if (pValue) {
                TBOOL bSet = pValue->GetBoolean();
                TUINT uiMask = pStateVar->m_uiMask;
                oRule.m_uiMask |= uiMask;
                if (bSet)
                    oRule.m_uiValue |= pStateVar->m_uiMask;
            }
        }

        if (!DeserialiseComponents(pStateProperties, a_pRootComponent->CreateState(oRule)->GetComponents()))
            return TFALSE;
    }
    return TTRUE;
}

TBOOL TGUIStyle::DeserialiseComponents(const PProperties *a_pProperties, TNodeList<TGUIComponent> &a_rComponents)
{
    TQList<PProperty>::Iterator itProperty = const_cast<PProperties *>(a_pProperties)->GetProperties().Begin();
    const PProperty *pProperty;

    while ((pProperty = a_pProperties->FindProperty(str_component.m_oString, itProperty)) != TNULL) {
        const PPropertyValue *pValue = &pProperty->m_oValue;
        if (!pValue->IsType(PPropertyValue::TYPE_PROPS)) {
            TString8 strError;
            TGUIManager::Error(strError.Format("TGUIStyle: Incorrect type of 'component' property"));
            return TFALSE;
        }

        const PProperties *pComponentProperties = pValue->GetProperties();
        pValue = pComponentProperties->GetOptionalProperty(str_type.m_oString, PPropertyValue::TYPE_TPSTRING8);
        if (!pValue) {
            TGUIManager::Error(TString8("TGUIStyle: Unspecified component class!"));
            return TFALSE;
        }

        const TClass *pClass = TClass::Find(pValue->GetTPString8().GetString(), TNULL);
        if (!pClass) {
            TGUIManager::Error(TString8("TGUIStyle: Unknown component class '") + pValue->GetTPString8() + "'");
            return TFALSE;
        }

        TGUIComponent *pComponent = static_cast<TGUIComponent *>(pClass->CreateObject());
        pComponent->Deserialise(pComponentProperties, this);
        a_rComponents.InsertTail(pComponent);
    }
    return TTRUE;
}

TBOOL TGUIStyle::DeserialiseWidgetProps(const PProperties *a_pProperties)
{
    const PPropertyValue *pValue = GetOptionalProperty(a_pProperties, str_widgetprop.m_oString, PPropertyValue::TYPE_PROPS);
    if (!pValue)
        return TTRUE;

    const PProperties *pProperties = pValue->GetProperties();

    for (TINT i = 0; i < m_pWidgetInfo->m_pProperties->Size(); i++) {
        const TGUIPropertySpec *pSpec = (*m_pWidgetInfo->m_pProperties)[i];
        if (pSpec->IsEnumerated()) {
            pValue = GetOptionalProperty(pProperties, pSpec->GetName(), PPropertyValue::TYPE_TPSTRING8);
            if (pValue)
                SetFixedWidgetProperty(pSpec->GetName(), PPropertyValue(pSpec->GetEnumValue(pValue->GetTPString8())));
        }
        else {
            pValue = GetOptionalProperty(pProperties, pSpec->GetName(), pSpec->GetType());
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
            pArray->Push(*new PPropertyValue(m_pParameters[i].GetName()));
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
    TNodeList<TGUIStyleState>::Iterator it = a_pRootComponent->GetStates().Begin();
    TNodeList<TGUIStyleState>::Iterator end = a_pRootComponent->GetStates().End();
    for (; it != end; it++) {
        TGUIStyleState *pState = it;
        if (pState->GetComponents().IsEmpty())
            continue;

        PProperties *pStateProperties = new PProperties();
        a_pProperties->AddProperty(str_state.m_oString, PPropertyValue(pStateProperties));

        TGUIStateRule oRule;
        pState->GetStateRule(oRule);
        for (TINT i = 0; i < iNumStateVars; i++) {
            const TGUIStateVarInfo *pStateVar = m_pWidgetInfo->GetStateVarInfo(i);
            if (pStateVar->m_uiMask & oRule.m_uiMask)
                pStateProperties->AddProperty(pStateVar->m_strName,
                                               PPropertyValue((unsigned char)((pStateVar->m_uiMask & oRule.m_uiValue) != 0)));
        }
        SerialiseComponents(pStateProperties, pState->GetComponents());
    }
    return TTRUE;
}

TBOOL TGUIStyle::SerialiseComponents(PProperties *a_pProperties, TNodeList<TGUIComponent> &a_rComponents)
{
    TNodeList<TGUIComponent>::Iterator it = a_rComponents.Begin();
    TNodeList<TGUIComponent>::Iterator end = a_rComponents.End();
    for (; it != end; it++) {
        TGUIComponent *pComponent = it;
        PProperties *pComponentProperties = new PProperties();
        a_pProperties->AddProperty(str_component.m_oString, PPropertyValue(pComponentProperties));
        pComponent->Serialise(pComponentProperties, this);
    }
    return TTRUE;
}

TBOOL TGUIStyle::SerialiseWidgetProps(PProperties *a_pProperties)
{
    if (m_oFixedWidgetProperties.IsEmpty())
        return TTRUE;

    PProperties *pWidgetProperties = new PProperties();
    a_pProperties->AddProperty(str_widgetprop.m_oString, PPropertyValue(pWidgetProperties));

    TNodeList<FixedWidgetProperty>::Iterator it = m_oFixedWidgetProperties.Begin();
    TNodeList<FixedWidgetProperty>::Iterator end = m_oFixedWidgetProperties.End();
    for (; it != end; it++) {
        FixedWidgetProperty *pProperty = it;
        const TGUIPropertySpec *pSpec = m_pWidgetInfo->GetPropertyInfo(pProperty->m_oKey);
        if (pSpec->IsEnumerated())
            pWidgetProperties->AddProperty(pProperty->m_oKey, PPropertyValue(pSpec->GetEnumName(pProperty->m_oValue.GetInteger())));
        else
            pWidgetProperties->AddProperty(pProperty->m_oKey, pProperty->m_oValue);
    }
    return TTRUE;
}

TGUIStyleState *TGUIStyle::GetState(TINT a_iRootComponent, TUINT a_uiState) const
{
    TNodeList<TGUIStyleState>::Iterator it = m_pRootComponents[a_iRootComponent].m_oStates.Begin();
    TNodeList<TGUIStyleState>::Iterator end = m_pRootComponents[a_iRootComponent].m_oStates.End();
    for (; it != end; it++) {
        TGUIStyleState *pState = it;
        TGUIStateRule oRule;
        pState->GetStateRule(oRule);
        if (oRule.Matches(a_uiState))
            return pState;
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
        m_pParameters[iIndex].SetName(a_rstrName);
    }
    m_pParameters[iIndex].SetType(a_pType);
    UpdateDependentWidgets();
    return iIndex;
}

TINT TGUIStyle::FindParameter(const TPString8 &a_rstrName) const
{
    if (m_uiNumParameters == 0)
        return -1;
    for (TINT i = 0; i < m_uiNumParameters; i++) {
        if (m_pParameters[i].m_strName == a_rstrName)
            return i;
    }
    return -1;
}

const TGUIStyleParameterInfo *TGUIStyle::GetParameterInfo(TINT a_iIndex) const
{
    return &m_pParameters[a_iIndex];
}

const TGUIStyleParameterInfo *TGUIStyle::GetParameterInfo(const TPString8 &a_rstrName) const
{
    TINT iIndex = FindParameter(a_rstrName);
    if (iIndex == -1)
        return TNULL;
    return &m_pParameters[iIndex];
}

// OpenBarnyard's TMath::Min ((b < a) ? b : a, by reference): it gives the
// original's registers in the copy loop. This build's TMath::Min has the
// !(a <= b) form its float callers need.
static inline const TINT &MinParameterCount(const TINT &a, const TINT &b)
{
    return (b < a) ? b : a;
}

// The count read whole and narrowed inside an inline taking TINT: the
// original reads the byte straight off the stack (lbz 0xb(r1)); narrowing
// the address-taken parameter in place keeps its address in a register.
static inline TUINT8 ToParameterCount(TINT a_iCount)
{
    return (TUINT8)a_iCount;
}

TBOOL TGUIStyle::SetParameterCount(TINT a_iCount)
{
    if (a_iCount == m_uiNumParameters)
        return TTRUE;
    if ((TUINT)a_iCount > MAX_PARAMETERS)
        return TFALSE;

    TINT iOldCount = m_uiNumParameters;
    TGUIStyleParameterInfo *pOldParameters = m_pParameters;
    if (a_iCount == 0) {
        m_pParameters = TNULL;
    }
    else {
        m_pParameters = new TGUIStyleParameterInfo[a_iCount];
        TINT i;
        for (i = 0; i < MinParameterCount(a_iCount, iOldCount); i++) {
            m_pParameters[i] = pOldParameters[i];
            m_pParameters[i].m_iIndex = i;
        }
        for (; i < a_iCount; i++)
            m_pParameters[i].m_iIndex = i;
    }
    if (pOldParameters)
        delete[] pOldParameters;
    m_uiNumParameters = ToParameterCount(a_iCount);
    return TTRUE;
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

void TGUIStyle::ApplyFixedWidgetProperties(TGUIDeserialisable *a_pWidget)
{
    TNodeList<FixedWidgetProperty>::Iterator it = m_oFixedWidgetProperties.Begin();
    TNodeList<FixedWidgetProperty>::Iterator end = m_oFixedWidgetProperties.End();
    while (it != end) {
        a_pWidget->SetProperty(it->m_oKey, it->m_oValue);
        it++;
    }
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

TBOOL TGUIStyle::HitTest(TGUIWidget *a_pWidget, TINT a_iX, TINT a_iY, TUINT a_uiState,
                         PPropertyValue *a_pParameters, TGUIComponentCache *a_pCaches)
{
    for (TINT i = 0; i < m_pWidgetInfo->GetComponentCount(); i++) {
        if (GetState(i, a_uiState)) {
            TGUIRectangle oRect = a_pCaches[i].GetBBox();
            oRect.m_iX += m_pRootComponents[i].GetMarginLeft();
            oRect.m_iY += m_pRootComponents[i].GetMarginTop();
            oRect.m_iWidth -= m_pRootComponents[i].GetMarginLeft() + m_pRootComponents[i].GetMarginRight();
            oRect.m_iHeight -= m_pRootComponents[i].GetMarginTop() + m_pRootComponents[i].GetMarginBottom();
            if (oRect.Contains(a_iX, a_iY))
                return TTRUE;
        }
    }
    return TFALSE;
}

void TGUIStyle::Paint(TGUIDisplayContext *a_pDisplayContext, TGUIWidget *a_pWidget, TUINT a_uiState,
                      PPropertyValue *a_pParameters, TGUIComponentCache *a_pCaches)
{
    for (TINT i = 0; i < m_pWidgetInfo->GetComponentCount(); i++) {
        TGUIStyleState *pState = GetState(i, a_uiState);
        if (pState) {
            TGUIRectangle oRect = a_pCaches[i].GetBBox();
            oRect.m_iX += m_pRootComponents[i].GetMarginLeft();
            oRect.m_iY += m_pRootComponents[i].GetMarginTop();
            oRect.m_iWidth -= m_pRootComponents[i].GetMarginLeft() + m_pRootComponents[i].GetMarginRight();
            oRect.m_iHeight -= m_pRootComponents[i].GetMarginTop() + m_pRootComponents[i].GetMarginBottom();

            TNodeList<TGUIComponent>::Iterator it = pState->GetComponents().Begin();
            TNodeList<TGUIComponent>::Iterator end = pState->GetComponents().End();
            for (; it != end; it++)
                it->Paint(a_pDisplayContext, a_pParameters, oRect, &a_pCaches[i]);
        }
    }
}

void TGUIStyle::UpdateDependentWidgets()
{
    TNodeList<TGUIManager::TopLevelInfo> *pList = TGUIManager::GetSingleton()->FindStyleReferences(this);
    if (!pList)
        return;

    TNodeList<TGUIManager::TopLevelInfo>::Iterator it = pList->Begin();
    TNodeList<TGUIManager::TopLevelInfo>::Iterator end = pList->End();
    for (; it != end; it++) {
        TGUIManager::TopLevelInfo *pInfo = it;
        pInfo->m_pWidget->NotifyStyleChanged();
        ApplyFixedWidgetProperties(pInfo->m_pWidget);
    }
    if (pList)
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

// Inline definitions written after every caller: ~TGUIStyle calls the state
// destructor with bl (its body was not compiled yet), and the original
// emits these after the static initialiser, in this order.
inline TGUIStyleState::~TGUIStyleState()
{
}

inline TGUIStyleParameterSpec::~TGUIStyleParameterSpec()
{
}

inline TGUIPropertySpec *TGUIStyleParameterSpec::Clone() const
{
    return new TGUIStyleParameterSpec(*this);
}

inline void TGUIStyleParameterSpec::set(TGUIDeserialisable *a_pObject, const PPropertyValue &a_rcValue) const
{
    (a_pObject->*m_fnSet)(a_rcValue, m_pParameter);
}

inline PPropertyValue TGUIStyleParameterSpec::get(const TGUIDeserialisable *a_pObject) const
{
    return (const_cast<TGUIDeserialisable *>(a_pObject)->*m_fnGet)(m_pParameter);
}

inline TBOOL TGUIStyleParameterSpec::validate(const TGUIDeserialisable *a_pObject, const PPropertyValue &a_rcValue) const
{
    return (const_cast<TGUIDeserialisable *>(a_pObject)->*m_fnValidate)(a_rcValue, m_pParameter);
}
