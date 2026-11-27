// Stub written by tools/gen_class_stubs.py: only the registration of
// class TInputGCInterface: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class TInputInterface {
public:
    static TClass ms_oClass;
};

class TInputGCInterface {
    TDECLARE_CLASS();

public:
    TInputGCInterface() __asm__("fn_7F2ABC80");

    TUINT8 m_aUnk[0x30];
};

TClass *TInputGCInterface::GetClass() const { return &ms_oClass; }
TObject *TInputGCInterface::CreateTObject() { return (TObject *)new TInputGCInterface(); }
TObject *TInputGCInterface::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) TInputGCInterface(); }
void TInputGCInterface::InitialiseClass() {}
void TInputGCInterface::DeinitialiseClass() {}
TClass TInputGCInterface::ms_oClass("TInputGCInterface", &TInputInterface::ms_oClass, TInputGCInterface::CreateTObject, TInputGCInterface::CreateTObjectInPlace,
                       TInputGCInterface::InitialiseClass, TInputGCInterface::DeinitialiseClass, 0x10000,
                       sizeof(TInputGCInterface), 4);
