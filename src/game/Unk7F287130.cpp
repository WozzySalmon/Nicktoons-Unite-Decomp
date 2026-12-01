// Stub written by tools/gen_class_stubs.py (moved from game/Unk7F2869F8.cpp,
// whose range held PPropertyName.cpp too): only the registration of
// class PPropertyReader: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class PPropertyReader {
    TDECLARE_CLASS();

public:
    PPropertyReader() __asm__("fn_7F2871A0");

    TUINT8 m_aUnk[0x5c];
};

TClass *PPropertyReader::GetClass() const { return &ms_oClass; }
TObject *PPropertyReader::CreateTObject() { return (TObject *)new PPropertyReader(); }
TObject *PPropertyReader::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) PPropertyReader(); }
void PPropertyReader::InitialiseClass() {}
void PPropertyReader::DeinitialiseClass() {}
TClass PPropertyReader::ms_oClass("PPropertyReader", &TObject::ms_oClass, PPropertyReader::CreateTObject, PPropertyReader::CreateTObjectInPlace,
                       PPropertyReader::InitialiseClass, PPropertyReader::DeinitialiseClass, 0x10000,
                       sizeof(PPropertyReader), 4);
