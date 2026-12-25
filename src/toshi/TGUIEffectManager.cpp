// Unit 0x7F261908-0x7F26245C (was toshi/TGUIEffectManager.cpp): TGUIEffectManager
// and the TGUIFunction hierarchy (include/toshi/TGUIEffectManager.h,
// include/toshi/TGUIFunction.h), as in OpenJPOG's TGuiInterface.

#include <new>
#include "toshi/TGUIEffectManager.h"
#include "toshi/TGUIFunction.h"
#include "toshi/PPropertyReader.h"
#include "toshi/TPString8Static.h"
#include "toshi/TGUIFunctions.h"

TDEFINE_CLASS(TGUIEffectManager, TObject, 0x10000, 4);
TDEFINE_CLASS_NORUNTIME(TGUIFunction, TObject, 0x10000, 1);
TDEFINE_CLASS(TGUIConstantFunction, TGUIFunction, 0x10000, 4);
TDEFINE_CLASS(TGUISineFunction, TGUIFunction, 0x10000, 4);
TDEFINE_CLASS(TGUISawtoothFunction, TGUIFunction, 0x10000, 4);

TGUIEffectManager::TGUIEffectManager()
{
}

TGUIEffectManager::~TGUIEffectManager()
{
}

// The four optional float properties of a function, as in OpenJPOG.
TPString8Static s_strFrequency = "frequency";
TPString8Static s_strPhase = "phase";
TPString8Static s_strScale = "scale";
TPString8Static s_strOffset = "offset";

TBOOL TGUIFunction::Deserialise(const PProperties *a_pProperties)
{
    const PPropertyValue *pValue = a_pProperties->GetRequiredProperty(s_strFrequency.m_oString, PPropertyValue::TYPE_FLOAT);
    m_oTiming.m_fFrequency = pValue ? pValue->GetFloat() : 1.0f;
    pValue = a_pProperties->GetRequiredProperty(s_strPhase.m_oString, PPropertyValue::TYPE_FLOAT);
    m_oTiming.m_fPhase = pValue ? pValue->GetFloat() : 0.0f;
    pValue = a_pProperties->GetRequiredProperty(s_strScale.m_oString, PPropertyValue::TYPE_FLOAT);
    m_oRange.m_fScale = pValue ? pValue->GetFloat() : 1.0f;
    pValue = a_pProperties->GetRequiredProperty(s_strOffset.m_oString, PPropertyValue::TYPE_FLOAT);
    m_oRange.m_fOffset = pValue ? pValue->GetFloat() : 0.0f;
    return TTRUE;
}

TBOOL TGUIFunction::Serialise(PProperties *a_pProperties)
{
    {
        PPropertyValue value(m_oTiming.m_fFrequency);
        a_pProperties->AddProperty(s_strFrequency.m_oString, value);
    }
    {
        PPropertyValue value(m_oTiming.m_fPhase);
        a_pProperties->AddProperty(s_strPhase.m_oString, value);
    }
    {
        PPropertyValue value(m_oRange.m_fScale);
        a_pProperties->AddProperty(s_strScale.m_oString, value);
    }
    {
        PPropertyValue value(m_oRange.m_fOffset);
        a_pProperties->AddProperty(s_strOffset.m_oString, value);
    }
    return TTRUE;
}
