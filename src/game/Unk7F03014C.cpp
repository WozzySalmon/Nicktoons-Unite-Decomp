// Stub written by tools/gen_class_stubs.py: only the registration of
// class AGUIDisplayContext: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class TGUIDisplayContext {
public:
    static TClass ms_oClass;
};

class AGUIDisplayContext {
    TDECLARE_CLASS();

public:
    AGUIDisplayContext() __asm__("fn_7F0301BC");

    TUINT8 m_aUnk[0xacc];
};

TClass *AGUIDisplayContext::GetClass() const { return &ms_oClass; }
TObject *AGUIDisplayContext::CreateTObject() { return (TObject *)new AGUIDisplayContext(); }
TObject *AGUIDisplayContext::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AGUIDisplayContext(); }
void AGUIDisplayContext::InitialiseClass() {}
void AGUIDisplayContext::DeinitialiseClass() {}
TClass AGUIDisplayContext::ms_oClass("AGUIDisplayContext", &TGUIDisplayContext::ms_oClass, AGUIDisplayContext::CreateTObject, AGUIDisplayContext::CreateTObjectInPlace,
                       AGUIDisplayContext::InitialiseClass, AGUIDisplayContext::DeinitialiseClass, 0x10000,
                       sizeof(AGUIDisplayContext), 16);
