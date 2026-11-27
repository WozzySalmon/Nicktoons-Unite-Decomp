// Stub written by tools/gen_class_stubs.py: only the registration of
// class ASSeqFade: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class ASSeqFade : public TObject {
    TDECLARE_CLASS();

public:
    virtual ~ASSeqFade();

    ASSeqFade() __asm__("fn_7F23CA14");

    TUINT8 m_aUnk[0x18];
};

TClass *ASSeqFade::GetClass() const { return &ms_oClass; }
TObject *ASSeqFade::CreateTObject() { return (TObject *)new ASSeqFade(); }
TObject *ASSeqFade::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ASSeqFade(); }
void ASSeqFade::InitialiseClass() {}
void ASSeqFade::DeinitialiseClass() {}
TClass ASSeqFade::ms_oClass("ASSeqFade", &TObject::ms_oClass, ASSeqFade::CreateTObject, ASSeqFade::CreateTObjectInPlace,
                       ASSeqFade::InitialiseClass, ASSeqFade::DeinitialiseClass, 0x10000,
                       sizeof(ASSeqFade), 4);

ASSeqFade::~ASSeqFade() {}
