// Stub written by tools/gen_class_stubs.py: only the registration of
// class TInputGCDeviceController: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class TInputDeviceController {
public:
    static TClass ms_oClass;
};

class TInputGCDeviceController {
    TDECLARE_CLASS();

public:
    TInputGCDeviceController() __asm__("fn_7F2AAF88");

    TUINT8 m_aUnk[0x94];
};

TClass *TInputGCDeviceController::GetClass() const { return &ms_oClass; }
TObject *TInputGCDeviceController::CreateTObject() { return (TObject *)new TInputGCDeviceController(); }
TObject *TInputGCDeviceController::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) TInputGCDeviceController(); }
void TInputGCDeviceController::InitialiseClass() {}
void TInputGCDeviceController::DeinitialiseClass() {}
TClass TInputGCDeviceController::ms_oClass("TInputGCDeviceController", &TInputDeviceController::ms_oClass, TInputGCDeviceController::CreateTObject, TInputGCDeviceController::CreateTObjectInPlace,
                       TInputGCDeviceController::InitialiseClass, TInputGCDeviceController::DeinitialiseClass, 0x10000,
                       sizeof(TInputGCDeviceController), 4);
