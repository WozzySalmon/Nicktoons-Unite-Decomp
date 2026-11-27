// Stub written by tools/gen_class_stubs.py: only the registration of
// class LexerT: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class LexerT {
    TDECLARE_CLASS();

public:
    LexerT() __asm__("fn_7F2B6784");

    TUINT8 m_aUnk[0xf4];
};

TClass *LexerT::GetClass() const { return &ms_oClass; }
TObject *LexerT::CreateTObject() { return (TObject *)new LexerT(); }
TObject *LexerT::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) LexerT(); }
void LexerT::InitialiseClass() {}
void LexerT::DeinitialiseClass() {}
TClass LexerT::ms_oClass("LexerT", &TObject::ms_oClass, LexerT::CreateTObject, LexerT::CreateTObjectInPlace,
                       LexerT::InitialiseClass, LexerT::DeinitialiseClass, 0x10000,
                       sizeof(LexerT), 4);
