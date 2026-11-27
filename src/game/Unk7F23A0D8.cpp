// Stub written by tools/gen_class_stubs.py: only the registration of
// class ASSeqController: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class ASSeqController {
    TDECLARE_CLASS();

public:
    ASSeqController() __asm__("fn_7F23A1D4");

    TUINT8 m_aUnk[0x69c];
};

TClass *ASSeqController::GetClass() const { return &ms_oClass; }
TObject *ASSeqController::CreateTObject() { return (TObject *)new ASSeqController(); }
TObject *ASSeqController::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ASSeqController(); }
void ASSeqController::InitialiseClass() {}
void ASSeqController::DeinitialiseClass() {}
TClass ASSeqController::ms_oClass("ASSeqController", &TObject::ms_oClass, ASSeqController::CreateTObject, ASSeqController::CreateTObjectInPlace,
                       ASSeqController::InitialiseClass, ASSeqController::DeinitialiseClass, 0x10000,
                       sizeof(ASSeqController), 16);
