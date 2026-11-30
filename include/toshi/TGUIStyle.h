#ifndef TOSHI_TGUISTYLE_H
#define TOSHI_TGUISTYLE_H

#include "toshi/TGUIDeserialisable.h"
#include "toshi/TNodeList.h"
#include "toshi/PPropertyReader.h"

class PPropertyValue;

class TGUIStyleParameterInfo
{
public:
    const TPString8 &GetName() const { return m_strName; }
    const PPropertyValue &GetDefaultValue() const { return m_oDefaultValue; }
    TUINT GetFlags() const { return m_uFlags; }
    TBOOL IsRequired() const { return (m_uFlags & 0x2) != 0; }
    TBOOL IsInheritable() const { return (m_uFlags & 0x1) != 0; }

private:
    TPString8 m_strName;         // 0x00
    PPropertyValue m_oDefaultValue; // 0x04
    TUINT m_uFlags;              // 0x0C
};

// A style instance of the TGUIManager (OpenBarnyard's TGUI/TGUIStyle.h).
// It is stored in the manager's TNodeList; only the parts TGUIStyleBlock
// uses are declared here.
class TGUIStyle : public TGUIDeserialisable, public TNodeList<TGUIStyle>::TNode {
public:
    static TClass ms_oClass;

    const TPString8 &GetName() const { return m_strName; }

    TINT DeclareParameter(const TPString8 &a_rstrName, const PPropertyValue &a_rValue, TUINT a_uiFlags) __asm__("fn_7F26C00C");
    TINT FindParameter(const TPString8 &a_rstrName) const __asm__("fn_7F26C14C");
    const TGUIStyleParameterInfo *GetParameterInfo(const TPString8 &a_rstrName) const __asm__("fn_7F26C1B4");
    const TPString8 *GetParameterName(TINT a_iIndex) const __asm__("fn_7F26C1A4");

private:
    TUINT8 m_aUnk10[0x8]; // 0x10..0x17
    TPString8 m_strName;   // 0x18: TGUIDeserialisable::Serialise reads it
};

#endif
