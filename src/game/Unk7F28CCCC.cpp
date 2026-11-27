// Stub written by tools/gen_class_stubs.py: only the registration of
// class PPropertyWriter: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class PPropertyWriter {
    TDECLARE_CLASS();

public:
    PPropertyWriter() __asm__("fn_7F28CD3C");

    TUINT8 m_aUnk[0x20];
};

TClass *PPropertyWriter::GetClass() const { return &ms_oClass; }
TObject *PPropertyWriter::CreateTObject() { return (TObject *)new PPropertyWriter(); }
TObject *PPropertyWriter::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) PPropertyWriter(); }
void PPropertyWriter::InitialiseClass() {}
void PPropertyWriter::DeinitialiseClass() {}
TClass PPropertyWriter::ms_oClass("PPropertyWriter", &TObject::ms_oClass, PPropertyWriter::CreateTObject, PPropertyWriter::CreateTObjectInPlace,
                       PPropertyWriter::InitialiseClass, PPropertyWriter::DeinitialiseClass, 0x10000,
                       sizeof(PPropertyWriter), 4);
