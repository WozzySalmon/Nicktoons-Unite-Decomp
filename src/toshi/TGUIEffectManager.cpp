// Unit 0x7F261908-0x7F26245C (was game/Unk7F261908.cpp): TGUIEffectManager
// and the TGUIFunction hierarchy (include/toshi/TGUIEffectManager.h,
// include/toshi/TGUIFunction.h), as in OpenJPOG's TGuiInterface.

#include <new>
#include "toshi/TGUIEffectManager.h"
#include "toshi/TGUIFunction.h"
#include "toshi/PPropertyReader.h"
#include "toshi/TPString8Static.h"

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
    m_fFrequency = pValue ? pValue->GetFloat() : 1.0f;
    pValue = a_pProperties->GetRequiredProperty(s_strPhase.m_oString, PPropertyValue::TYPE_FLOAT);
    m_fPhase = pValue ? pValue->GetFloat() : 0.0f;
    pValue = a_pProperties->GetRequiredProperty(s_strScale.m_oString, PPropertyValue::TYPE_FLOAT);
    m_fScale = pValue ? pValue->GetFloat() : 1.0f;
    pValue = a_pProperties->GetRequiredProperty(s_strOffset.m_oString, PPropertyValue::TYPE_FLOAT);
    m_fOffset = pValue ? pValue->GetFloat() : 0.0f;
    return TTRUE;
}

TBOOL TGUIFunction::Serialise(PProperties *a_pProperties)
{
    {
        PPropertyValue value(m_fFrequency);
        a_pProperties->AddProperty(s_strFrequency.m_oString, value);
    }
    {
        PPropertyValue value(m_fPhase);
        a_pProperties->AddProperty(s_strPhase.m_oString, value);
    }
    {
        PPropertyValue value(m_fScale);
        a_pProperties->AddProperty(s_strScale.m_oString, value);
    }
    {
        PPropertyValue value(m_fOffset);
        a_pProperties->AddProperty(s_strOffset.m_oString, value);
    }
    return TTRUE;
}

// The math functions of the C runtime, as in src/toshi/TGUITextureAnimation.cpp
// and src/toshi/TVector4.cpp: sinf and fmodf.
TFLOAT sinf(TFLOAT a_fValue) __asm__("fn_7F312518");
TFLOAT fmodf(TFLOAT a_fA, TFLOAT a_fB) __asm__("fn_7F3117CC");
extern const TFLOAT lbl_801984C8; // pi (0x40490FDB), as in src/toshi/TVector4.cpp

inline TGUIConstantFunction *TGUIConstantFunction::Clone()
{
    return new TGUIConstantFunction(*this);
}

inline TFLOAT TGUIConstantFunction::ComputeNormalised(TFLOAT a_fValue)
{
    return 0.0f;
}

inline TGUISineFunction *TGUISineFunction::Clone()
{
    return new TGUISineFunction(*this);
}

inline TFLOAT TGUISineFunction::ComputeNormalised(TFLOAT a_fValue)
{
    return sinf(a_fValue * lbl_801984C8);
}

inline TGUISawtoothFunction *TGUISawtoothFunction::Clone()
{
    return new TGUISawtoothFunction(*this);
}

inline TFLOAT TGUISawtoothFunction::ComputeNormalised(TFLOAT a_fValue)
{
    // The 1.0f stays in a saved register across the call (f31).
    TFLOAT fOne = 1.0f;
    TFLOAT fValue = fmodf(a_fValue, fOne);
    return fValue + fValue - fOne;
}
