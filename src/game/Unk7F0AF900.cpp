// Stub written by tools/gen_class_stubs.py: only the registration of
// class AJimmySchedule: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class APlayerSchedule {
public:
    static TClass ms_oClass;
};

class AJimmySchedule {
    TDECLARE_CLASS();

public:
    AJimmySchedule() __asm__("fn_7F0AF970");

    TUINT8 m_aUnk[0x5c];
};

TClass *AJimmySchedule::GetClass() const { return &ms_oClass; }
TObject *AJimmySchedule::CreateTObject() { return (TObject *)new AJimmySchedule(); }
TObject *AJimmySchedule::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AJimmySchedule(); }
void AJimmySchedule::InitialiseClass() {}
void AJimmySchedule::DeinitialiseClass() {}
TClass AJimmySchedule::ms_oClass("AJimmySchedule", &APlayerSchedule::ms_oClass, AJimmySchedule::CreateTObject, AJimmySchedule::CreateTObjectInPlace,
                       AJimmySchedule::InitialiseClass, AJimmySchedule::DeinitialiseClass, 0x10000,
                       sizeof(AJimmySchedule), 16);
