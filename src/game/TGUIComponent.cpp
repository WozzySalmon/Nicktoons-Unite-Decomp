#include <new>

#include "toshi/TGUIComponent.h"
#include "toshi/TGUIComponentCache.h"
#include "toshi/TGUIComponentInfo.h"
#include "toshi/TGUIElement.h"
#include "toshi/TGUIFunction.h"
#include "toshi/TGUIManager.h"
#include "toshi/TGUIStyle.h"
#include "toshi/PPropertyReader.h"
#include "toshi/TString8.h"
#include "toshi/TStringManager.h"
#include "toshi/TClass.h"

extern TPString8 lbl_80197568 __asm__("lbl_80197568");

const TCHAR *TGUIComponent::ms_csaFunctionNameStr[TGUIComponent::Function_NUMOF] = { "alpha", "size" };

// TGUIComponent registration (OpenBarnyard's TGUI/TGUIComponent.cpp)
TClass *TGUIComponent::GetClass() const
{
    return &ms_oClass;
}

TObject *TGUIComponent::CreateTObject()
{
    return TNULL;
}

TObject *TGUIComponent::CreateTObjectInPlace(void *a_pPtr)
{
    return TNULL;
}

// ---------------------------------------------------------------------------
// TGUIComponentInfo (OpenBarnyard's TGUI/TGUIComponentInfo.cpp)
// ---------------------------------------------------------------------------

TGUIComponentInfo::TGUIComponentInfo()
    : m_pClass(TNULL)
    , m_aElementNames(3, 0)
{
}

TGUIComponentInfo::~TGUIComponentInfo()
{
}

void TGUIComponentInfo::Clear()
{
    if (IsLinked() == TTRUE)
        GetList()->Remove(static_cast<TGUIComponentInfo *>(this));

    m_strComponentName = TPString8(TNULL);
    m_strComponentLabel = TPString8(TNULL);
    m_pClass = TNULL;

    m_aElementNames.FreeData();
}

void TGUIComponentInfo::SetComponentName(const TPString8 &a_rcName)
{
    m_strComponentName = a_rcName;
    m_pClass = TClass::Find(m_strComponentName.GetString(), TNULL);
}

void TGUIComponentInfo::SetComponentLabel(const TPString8 &a_rcLabel)
{
    m_strComponentLabel = a_rcLabel;
}

void TGUIComponentInfo::AddElementName(const TPString8 &a_rcName)
{
    m_aElementNames.Push(a_rcName);
}

// ---------------------------------------------------------------------------
// TGUIComponent (OpenBarnyard's TGUI/TGUIComponent.cpp)
// ---------------------------------------------------------------------------

TGUIComponent::TGUIComponent()
    : m_iMarginLeft(0)
    , m_iMarginRight(0)
    , m_iMarginTop(0)
    , m_iMarginBottom(0)
    , m_bOptimise(TFALSE)
{
    for (TINT i = 0; i < Function_NUMOF; i++) {
        m_apFunctions[i] = TNULL;
    }
}

TGUIComponent::TGUIComponent(const TGUIComponent &a_rcOther)
    : m_iMarginLeft(a_rcOther.m_iMarginLeft)
    , m_iMarginRight(a_rcOther.m_iMarginRight)
    , m_iMarginTop(a_rcOther.m_iMarginTop)
    , m_iMarginBottom(a_rcOther.m_iMarginBottom)
    , m_bOptimise(a_rcOther.m_bOptimise)
{
    for (TINT i = 0; i < Function_NUMOF; i++) {
        if (a_rcOther.m_apFunctions[i]) {
            m_apFunctions[i] = a_rcOther.m_apFunctions[i]->Clone();
        }
        else {
            m_apFunctions[i] = a_rcOther.m_apFunctions[i];
        }
    }
}

TGUIComponent::~TGUIComponent()
{
    for (TINT i = 0; i < Function_NUMOF; i++) {
        if (m_apFunctions[i]) {
            delete m_apFunctions[i];
        }
    }
}

void TGUIComponent::InitialiseClass()
{
}

void TGUIComponent::DeinitialiseClass()
{
}

TBOOL TGUIComponent::Deserialise(const PProperties *a_pProperties, TGUIStyle *a_pStyle)
{
    const PPropertyValue *pValue = a_pProperties->GetRequiredProperty(str_marginleft.m_oString, PPropertyValue::TYPE_INT);
    if (pValue) m_iMarginLeft = (TINT8)pValue->GetInteger();

    pValue = a_pProperties->GetRequiredProperty(str_marginright.m_oString, PPropertyValue::TYPE_INT);
    if (pValue) m_iMarginRight = (TINT8)pValue->GetInteger();

    pValue = a_pProperties->GetRequiredProperty(str_margintop.m_oString, PPropertyValue::TYPE_INT);
    if (pValue) m_iMarginTop = (TINT8)pValue->GetInteger();

    pValue = a_pProperties->GetRequiredProperty(str_marginbottom.m_oString, PPropertyValue::TYPE_INT);
    if (pValue) m_iMarginBottom = (TINT8)pValue->GetInteger();

    pValue = a_pProperties->GetRequiredProperty(lbl_80197568, PPropertyValue::TYPE_BOOL);
    if (pValue) m_bOptimise = pValue->GetBoolean();

    TINT iNumElements = GetComponentInfo()->GetElementCount();
    TGUIElement *pElements = GetElements();

    for (TINT i = 0; i < iNumElements; i++) {
        pValue = a_pProperties->GetOptionalProperty(str_element.m_oString, GetComponentInfo()->GetElementName(i), PPropertyValue::TYPE_PROPS);
        if (!pValue)
            continue;

        const PProperties *pElementProps = pValue->GetProperties();
        if (!pElements[i].Deserialise(pElementProps))
            continue;

        pValue = pElementProps->GetRequiredProperty(str_param.m_oString, PPropertyValue::TYPE_TPSTRING8);
        if (!pValue)
            continue;

        TINT iParam = a_pStyle->FindParameter(pValue->GetTPString8());
        if (iParam == -1 || a_pStyle->GetParameterInfo(iParam)->m_pType == PPropertyValue::TYPE_UNDEF) {
            iParam = a_pStyle->DeclareParameter(pValue->GetTPString8(), pElements[i].GetType());
        } else if (pElements[i].GetType() != a_pStyle->GetParameterInfo(iParam)->m_pType) {
            TGUIManager::Error(TString8("TGUIComponent: Element parameter '") + pValue->GetTPString8() +
                               "' for element already declared in style with different type");
            return TFALSE;
        }
        pElements[i].SetParameter(iParam);
    }

    for (TINT i = 0; i < Function_NUMOF; i++) {
        pValue = a_pProperties->GetOptionalProperty(str_function.m_oString, ms_saFunctionName.m_aStrings[i].m_oString, PPropertyValue::TYPE_PROPS);
        if (pValue) {
            const PProperties *pFuncProps = pValue->GetProperties();
            TPString8 strType;
            pValue = pFuncProps->GetOptionalProperty(str_type.m_oString, PPropertyValue::TYPE_TPSTRING8);
            if (!pValue) {
                TGUIManager::Error(TString8("TGUIComponent: Unspecified type for function '"));
                return TFALSE;
            }

            const TClass *pClass = TClass::Find(pValue->GetTPString8().GetString8().m_pBuffer, &TGUIFunction::ms_oClass);
            if (!pClass) {
                TGUIManager::Error(TString8("TGUIComponent: Unknown function type '") + pValue->GetTPString8().GetString8().m_pBuffer + "'");
                return TFALSE;
            }

            TGUIFunction *pFunction = (TGUIFunction *)pClass->CreateObject();
            if (!pFunction->Deserialise(pFuncProps))
                return TFALSE;
            m_apFunctions[i] = pFunction;
        }
    }

    return TTRUE;
}


TBOOL TGUIComponent::Serialise(PProperties *a_pProperties, TGUIStyle *a_pStyle)
{
    PPropertyValue oValue;
    TPString8Pool *pPool = TUnk80196050::GetTPString8Pool();

    oValue = PPropertyValue(GetComponentInfo()->GetComponentName());
    a_pProperties->AddProperty(str_type.m_oString, oValue);

    if (m_iMarginLeft != 0) {
        oValue = PPropertyValue((TINT)m_iMarginLeft);
        a_pProperties->AddProperty(str_marginleft.m_oString, oValue);
    }
    if (m_iMarginRight != 0) {
        oValue = PPropertyValue((TINT)m_iMarginRight);
        a_pProperties->AddProperty(str_marginright.m_oString, oValue);
    }
    if (m_iMarginTop != 0) {
        oValue = PPropertyValue((TINT)m_iMarginTop);
        a_pProperties->AddProperty(str_margintop.m_oString, oValue);
    }
    if (m_iMarginBottom != 0) {
        oValue = PPropertyValue((TINT)m_iMarginBottom);
        a_pProperties->AddProperty(str_marginbottom.m_oString, oValue);
    }
    if (m_bOptimise == 1) {
        oValue = PPropertyValue((unsigned char)TTRUE);
        a_pProperties->AddProperty(lbl_80197568, oValue);
    }

    TGUIElement *pElements = GetElements();
    TINT iNumElements = GetComponentInfo()->GetElementCount();

    for (TINT i = 0; i < iNumElements; i++) {
        if (pElements[i].GetElementType() != 0) {
            PProperties *pElementProps = new PProperties();

            oValue = PPropertyValue(pElementProps);
            a_pProperties->AddProperty(str_element.m_oString, GetComponentInfo()->GetElementName(i), oValue);

            if (!pElements[i].Serialise(pElementProps)) {
                return TFALSE;
            }

            if (pElements[i].GetParameterID() - 1 >= 0) {
                oValue = PPropertyValue(*a_pStyle->GetParameterName(pElements[i].GetParameterID()));
                pElementProps->AddProperty(str_param.m_oString, oValue);
            }
        }
    }

    for (TINT i = 0; i < Function_NUMOF; i++) {
        TGUIFunction *pFunction = m_apFunctions[i];
        if (pFunction) {
            PProperties *pFuncProps = new PProperties();

            oValue = PPropertyValue(pFuncProps);
            a_pProperties->AddProperty(str_function.m_oString, ms_saFunctionName.m_aStrings[i].m_oString, oValue);

            TClass *pClass = pFunction->GetClass();
            TString8 strName(pClass->GetName(), TNULL);
            TPString8 oType;
            oType.Create(pPool, strName, 0);
            oValue = PPropertyValue(oType);
            pFuncProps->AddProperty(str_type.m_oString, oValue);

            if (!pFunction->Serialise(pFuncProps)) {
                return TFALSE;
            }
        }
    }

    return TTRUE;
}

void TGUIComponent::CopyElements(TGUIElement *a_pDestination, const TGUIElement *a_pSource, TINT a_iCount)
{
    for (TINT i = 0; i < a_iCount; i++) {
        a_pDestination[i] = a_pSource[i];
    }
}

// ---------------------------------------------------------------------------
// TGUIComponentCache (OpenBarnyard's TGUI/TGUIComponentCache.cpp)
// ---------------------------------------------------------------------------

TINT TGUIComponentCache::ms_iNumCaches = 0;

TGUIComponentCache::TGUIComponentCache()
    : m_oBBox(0, 0, 0, 0)
{
    ms_iNumCaches++;
}

TGUIComponentCache &TGUIComponentCache::operator=(const TGUIComponentCache &a_rOther)
{
    m_oBBox.m_iX = a_rOther.m_oBBox.m_iX;
    m_oBBox.m_iY = a_rOther.m_oBBox.m_iY;
    m_oBBox.m_iWidth = a_rOther.m_oBBox.m_iWidth;
    m_oBBox.m_iHeight = a_rOther.m_oBBox.m_iHeight;
    Invalidate();
    return *this;
}

TGUIComponentCache::~TGUIComponentCache()
{
    ms_iNumCaches--;
    Invalidate();
}

void *TGUIComponentCache::GetData(const TGUIComponent *a_pComponent) const
{
    TGUIComponentCache::Data *pNode = FindData(a_pComponent);
    if (!pNode) {
        return TNULL;
    }
    return pNode->pData;
}

void TGUIComponentCache::SetData(const TGUIComponent *a_pComponent, void *a_pData)
{
    TGUIComponentCache::Data *pNode = FindData(a_pComponent);
    if (!pNode) {
        pNode = new Data;
        pNode->pComponent = a_pComponent;
        pNode->m_pPrev = &m_oList.m_oRoot;
        pNode->m_pNext = m_oList.m_oRoot.m_pNext;
        m_oList.m_oRoot.m_pNext = pNode;
        pNode->m_pNext->m_pPrev = pNode;
    }
    else if (pNode->pData) {
        a_pComponent->DestroyCache(pNode->pData);
    }
    pNode->pData = a_pData;
}

void TGUIComponentCache::Invalidate()
{
    for (TGUIComponentCache::Data *pNode = m_oList.Begin(); pNode != (TGUIComponentCache::Data *)m_oList.End(); pNode = m_oList.Begin()) {
        pNode->pComponent->DestroyCache(pNode->pData);
        pNode->m_pPrev->m_pNext = pNode->m_pNext;
        pNode->m_pNext->m_pPrev = pNode->m_pPrev;
        pNode->m_pNext = pNode;
        pNode->m_pPrev = pNode;
        delete pNode;
    }
}

TGUIComponentCache::Data *TGUIComponentCache::FindData(const TGUIComponent *a_pComponent) const
{
    for (Data *pNode = m_oList.Begin(); pNode != (Data *)m_oList.End(); pNode = pNode->Next()) {
        if (pNode->pComponent == a_pComponent) {
            return pNode;
        }
    }
    return TNULL;
}

// Static data

TClass TGUIComponent::ms_oClass("TGUIComponent", &TObject::ms_oClass, TGUIComponent::CreateTObject, TGUIComponent::CreateTObjectInPlace,
                                TGUIComponent::InitialiseClass, TGUIComponent::DeinitialiseClass, 0x10000, sizeof(TGUIComponent), 1);

TPString8StaticArray<TGUIComponent::Function_NUMOF> TGUIComponent::ms_saFunctionName(TGUIComponent::ms_csaFunctionNameStr);

TPString8Static TGUIComponent::str_states("states");
TPString8Static TGUIComponent::str_state("state");
TPString8Static TGUIComponent::str_element("element");
TPString8Static TGUIComponent::str_param("param");
TPString8Static TGUIComponent::str_type("type");
TPString8Static TGUIComponent::str_marginleft("marginleft");
TPString8Static TGUIComponent::str_marginright("marginright");
TPString8Static TGUIComponent::str_margintop("margintop");
TPString8Static TGUIComponent::str_marginbottom("marginbottom");
TPString8Static TGUIComponent::str_function("function");

inline void TGUIComponent::NotifyElementsChanged()
{
}

inline void TGUIComponent::DestroyCache(void *a_pData) const
{
}
