// Stub written by tools/gen_class_stubs.py: only the registration of
// class AFloatHudElement: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AHudElement {
public:
    static TClass ms_oClass;
};

class AFloatHudElement {
    TDECLARE_CLASS();

public:
    AFloatHudElement() __asm__("fn_7F01B61C");

    TUINT8 m_aUnk[0x674];
};

TClass *AFloatHudElement::GetClass() const { return &ms_oClass; }
TObject *AFloatHudElement::CreateTObject() { return (TObject *)new AFloatHudElement(); }
TObject *AFloatHudElement::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AFloatHudElement(); }
void AFloatHudElement::InitialiseClass() {}
void AFloatHudElement::DeinitialiseClass() {}
TClass AFloatHudElement::ms_oClass("AFloatHudElement", &AHudElement::ms_oClass, AFloatHudElement::CreateTObject, AFloatHudElement::CreateTObjectInPlace,
                       AFloatHudElement::InitialiseClass, AFloatHudElement::DeinitialiseClass, 0x10000,
                       sizeof(AFloatHudElement), 4);
