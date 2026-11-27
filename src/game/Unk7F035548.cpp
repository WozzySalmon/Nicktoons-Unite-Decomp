// Stub written by tools/gen_class_stubs.py: only the registration of
// class AGUISoundFactory: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class TGUISoundFactory {
public:
    static TClass ms_oClass;
};

class AGUISoundFactory {
    TDECLARE_CLASS();

public:
    AGUISoundFactory() __asm__("fn_7F0355B8");

    TUINT8 m_aUnk[0x10];
};

TClass *AGUISoundFactory::GetClass() const { return &ms_oClass; }
TObject *AGUISoundFactory::CreateTObject() { return (TObject *)new AGUISoundFactory(); }
TObject *AGUISoundFactory::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AGUISoundFactory(); }
void AGUISoundFactory::InitialiseClass() {}
void AGUISoundFactory::DeinitialiseClass() {}
TClass AGUISoundFactory::ms_oClass("AGUISoundFactory", &TGUISoundFactory::ms_oClass, AGUISoundFactory::CreateTObject, AGUISoundFactory::CreateTObjectInPlace,
                       AGUISoundFactory::InitialiseClass, AGUISoundFactory::DeinitialiseClass, 0x10000,
                       sizeof(AGUISoundFactory), 4);
