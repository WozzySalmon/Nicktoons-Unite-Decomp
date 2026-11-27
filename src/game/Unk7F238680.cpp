// Stub written by tools/gen_class_stubs.py: only the registration of
// class ASSeq: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class ASSeq {
    TDECLARE_CLASS();

public:
    ASSeq() __asm__("fn_7F238750");

    TUINT8 m_aUnk[0x5c];
};

TClass *ASSeq::GetClass() const { return &ms_oClass; }
TObject *ASSeq::CreateTObject() { return (TObject *)new ASSeq(); }
TObject *ASSeq::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ASSeq(); }
void ASSeq::InitialiseClass() {}
void ASSeq::DeinitialiseClass() {}
TClass ASSeq::ms_oClass("ASSeq", &TObject::ms_oClass, ASSeq::CreateTObject, ASSeq::CreateTObjectInPlace,
                       ASSeq::InitialiseClass, ASSeq::DeinitialiseClass, 0x10000,
                       sizeof(ASSeq), 4);
