#ifndef TOSHI_TGUIPROPERTYSPEC_H
#define TOSHI_TGUIPROPERTYSPEC_H

#include "toshi/TPString8.h"

class PPropertyValue;
class TGUIDeserialisable;
class TClass;

// A description of one property of a TGUIDeserialisable, as in OpenBarnyard's
// TGUI/TGUIPropertySpec.h (which notes the vtable pointer is after the fields
// in Nicktoons). The base class's functions live in another unit and keep
// their addresses; this unit calls set/get and reads the fields directly.
class TGUIPropertySpec {
public:
    enum Kind {
        KIND_VALUE = 0,
        KIND_ENUMERATED = 1,
        KIND_CLASS_NAME = 2
    };

    // Orders the specs by their names (OpenBarnyard's Comparator).
    struct Comparator {
        TINT operator()(const TGUIPropertySpec *a_pA, const TGUIPropertySpec *a_pB) const
        {
            return -a_pA->m_strName.CompareStrings(a_pB->m_strName);
        }
    };

public:
    virtual ~TGUIPropertySpec();
    virtual TGUIPropertySpec *Clone() const = 0;
    virtual void set(TGUIDeserialisable *a_pObject, const PPropertyValue &a_rcValue) const = 0;
    virtual PPropertyValue get(const TGUIDeserialisable *a_pObject) const = 0;
    virtual TBOOL validate(const TGUIDeserialisable *a_pObject, const PPropertyValue &a_rcValue) const = 0;

    // OpenBarnyard's GetEnumValue (0x7F265CA4).
    TINT GetEnumValue(const TPString8 &a_rName) const __asm__("fn_7F265CA4");
    const TPString8 &GetEnumName(TINT a_iIndex) const { return m_pEnumNames[a_iIndex]; }

    const TPString8 &GetName() const { return m_strName; }
    const TClass *GetType() const { return m_pType; }
    TBOOL AllowsAutoInstall() const { return m_bAutoInstall; }
    TBOOL IsEnumerated() const { return m_eKind == KIND_ENUMERATED && m_iEnumCount > 0; }
    const TClass *GetSourceClass() const { return m_pSourceClass; }

    const TClass *m_pType;       // 0x00
    TPString8 m_strName;         // 0x04
    TPString8 m_strUnknown;      // 0x08
    TBOOL m_bAutoInstall;        // 0x0C
    const TClass *m_pSourceClass;// 0x10
    TINT m_iSortHint;            // 0x14
    Kind m_eKind;                // 0x18
    union {
        TINT m_iEnumCount;       // 0x1C
        const TClass *m_pBaseClass;
    };
    TPString8 *m_pEnumNames;     // 0x20
};

// The key the ordered set is searched with (OpenBarnyard's
// TGUIPropertySpecSimple). Both functions are in another unit.
class TGUIPropertySpecSimple : public TGUIPropertySpec {
public:
    typedef void (TGUIDeserialisable::*t_Setter)(const PPropertyValue &a_rcValue);
    typedef PPropertyValue (TGUIDeserialisable::*t_Getter)() const;

    TGUIPropertySpecSimple(const TPString8 &a_rName) __asm__("fn_7F265CEC");
    // fn_7F265D40 is the full constructor (the code stores its vtable at
    // +0x24); the stub's "Clone" name came from a wrong mapping.
    TGUIPropertySpecSimple(const TPString8 &a_rName, t_Setter a_pSetter, t_Getter a_pGetter,
                           const TClass *a_pType, const TPString8 &a_rcCategory, TBOOL a_bAutoInstall,
                           const TClass *a_pSourceClass, TINT a_iSortHint) __asm__("fn_7F265D40");
    ~TGUIPropertySpecSimple();
    virtual TGUIPropertySpec *Clone() const __asm__("fn_7F265D40");
    virtual void set(TGUIDeserialisable *a_pObject, const PPropertyValue &a_rcValue) const __asm__("fn_7F265DB0");
    virtual PPropertyValue get(const TGUIDeserialisable *a_pObject) const __asm__("fn_7F265E2C");
    virtual TBOOL validate(const TGUIDeserialisable *a_pObject, const PPropertyValue &a_rcValue) const __asm__("fn_7F265ECC");
};

#endif
