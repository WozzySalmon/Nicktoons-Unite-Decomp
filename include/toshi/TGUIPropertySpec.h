#ifndef TOSHI_TGUIPROPERTYSPEC_H
#define TOSHI_TGUIPROPERTYSPEC_H

#include "toshi/TPString8.h"

class PPropertyValue;
class TGUIDeserialisable;
class TClass;
class TGUIPropertySpec;

// A description of one property of a TGUIDeserialisable, as in OpenBarnyard's
// TGUI/TGUIPropertySpec.h (which notes the vtable pointer is after the fields
// in Nicktoons). The base class's functions live in another unit and keep
// their addresses; this unit calls set/get and reads the fields directly.
// In the original the fields come from a data-only base and the vtable
// pointer is stored after them, at +0x24. The base's constructor writes the
// type first; the derived constructor then writes its vtable pointer.
class TUnk7F26546C {
public:
    TUnk7F26546C() {}
    TUnk7F26546C(const TClass *a_pType) : m_pType(a_pType) {}
    // The property specifications initialise the data members (the two
    // strings by copy) in declaration order.
    TUnk7F26546C(const TGUIPropertySpec &a_rOther);
    // The same without the scalar fields, which the caller assigns itself.
    TUnk7F26546C(const TClass *a_pType, const TPString8 &a_rName, const TPString8 &a_rUnknown)
        : m_pType(a_pType), m_strName(a_rName), m_strUnknown(a_rUnknown) {}
    const TClass *m_pType;       // 0x00
    TPString8 m_strName;         // 0x04
    TPString8 m_strUnknown;      // 0x08
    TBOOL m_bAutoInstall;        // 0x0C
    const TClass *m_pSourceClass;// 0x10
    TINT m_iSortHint;            // 0x14
    TINT m_eKind;                // 0x18
    TINT m_iEnumCount;           // 0x1C
    TPString8 *m_pEnumNames;     // 0x20
};

class TGUIPropertySpec : public TUnk7F26546C {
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

    // The ordered property sets' sort (TSortedArray negates it): by name.
    struct SortResults {
        TINT operator()(TGUIPropertySpec *const &a_rpA, TGUIPropertySpec *const &a_rpB) const
        {
            return a_rpA->m_strName.CompareStrings(a_rpB->m_strName);
        }
    };

public:
    // The constructors, destructor and assignment are defined with the
    // property specifications in game/Unk7F26546C.cpp.
    TGUIPropertySpec(const TPString8 &a_rName);
    TGUIPropertySpec(const TPString8 &a_rName, const TClass *a_pType, const TPString8 &a_rcUnknown,
                     TBOOL a_bAutoInstall, const TClass *a_pSourceClass, TINT a_iSortHint);
    TGUIPropertySpec(const TPString8 &a_rName, const TClass *a_pType, const TPString8 &a_rcUnknown,
                     TBOOL a_bAutoInstall, const TClass *a_pSourceClass, TINT a_iSortHint,
                     TINT a_iEnumCount, const TCHAR *const *a_ppEnumNames);
    TGUIPropertySpec(const TGUIPropertySpec &a_rOther);
    virtual ~TGUIPropertySpec();
    TGUIPropertySpec &operator=(const TGUIPropertySpec &a_rOther);
    virtual TGUIPropertySpec *Clone() const = 0;
    virtual void set(TGUIDeserialisable *a_pObject, const PPropertyValue &a_rcValue) const = 0;
    virtual PPropertyValue get(const TGUIDeserialisable *a_pObject) const = 0;
    virtual TBOOL validate(const TGUIDeserialisable *a_pObject, const PPropertyValue &a_rcValue) const = 0;

    // OpenBarnyard's GetEnumValue (0x7F265CA4).
    TINT GetEnumValue(const TPString8 &a_rName) const;
    const TPString8 &GetEnumName(TINT a_iIndex) const { return m_pEnumNames[a_iIndex]; }

    const TPString8 &GetName() const { return m_strName; }
    const TClass *GetType() const { return m_pType; }
    void SetName(const TPString8 &a_rName) { m_strName = a_rName; }
    void SetType(const TClass *a_pType) { m_pType = a_pType; }
    TBOOL AllowsAutoInstall() const { return m_bAutoInstall; }
    TBOOL IsEnumerated() const { return m_eKind == KIND_ENUMERATED && m_iEnumCount > 0; }
    // The enumeration's value count, 0 for other kinds (Deserialise tests it
    // with > 0). Stripped: the vtable unit would emit a copy.
    TSTRIPPED TINT GetEnumCount() const;
    const TClass *GetSourceClass() const { return m_pSourceClass; }

};

inline TINT TGUIPropertySpec::GetEnumCount() const
{
    return (m_eKind == KIND_ENUMERATED) ? m_iEnumCount : 0;
}

inline TUnk7F26546C::TUnk7F26546C(const TGUIPropertySpec &a_rOther)
    : m_pType(a_rOther.m_pType), m_strName(a_rOther.m_strName), m_strUnknown(a_rOther.m_strUnknown)
{
}

// The key the ordered set is searched with (OpenBarnyard's
// TGUIPropertySpecSimple), with the virtual functions from the vtable at
// lbl_800AB0E0. The stub's mapping of fn_7F265D40 to Clone was wrong: it is
// the eight-argument constructor. All of them are defined in this unit.
class TGUIPropertySpecSimple : public TGUIPropertySpec {
public:
    typedef void (TGUIDeserialisable::*t_Setter)(const PPropertyValue &a_rcValue);
    typedef PPropertyValue (TGUIDeserialisable::*t_Getter)() const;
    typedef TBOOL (TGUIDeserialisable::*t_Validator)(const PPropertyValue &a_rcValue);

    TGUIPropertySpecSimple(const TPString8 &a_rName);
    TGUIPropertySpecSimple(const TPString8 &a_rName, t_Setter a_pSetter, t_Getter a_pGetter,
                           const TClass *a_pType, const TPString8 &a_rcCategory, TBOOL a_bAutoInstall,
                           const TClass *a_pSourceClass, TINT a_iSortHint);
    TGUIPropertySpecSimple(const TPString8 &a_rName, t_Setter a_pSetter, t_Getter a_pGetter,
                           const TClass *a_pType, const TPString8 &a_rcCategory, TBOOL a_bAutoInstall,
                           const TClass *a_pSourceClass, TINT a_iSortHint, TINT a_iEnumCount,
                           const TCHAR *const *a_ppEnumNames);
    TGUIPropertySpecSimple(const TGUIPropertySpecSimple &a_rOther);
    virtual ~TGUIPropertySpecSimple();
    virtual TGUIPropertySpec *Clone() const;
    virtual void set(TGUIDeserialisable *a_pObject, const PPropertyValue &a_rcValue) const;
    virtual PPropertyValue get(const TGUIDeserialisable *a_pObject) const;
    virtual TBOOL validate(const TGUIDeserialisable *a_pObject, const PPropertyValue &a_rcValue) const;
    TGUIPropertySpecSimple &operator=(const TGUIPropertySpecSimple &a_rOther);

private:
    t_Setter m_fnSet;        // 0x28
    t_Getter m_fnGet;        // 0x30
    t_Validator m_fnValidate;// 0x38
};

#endif
