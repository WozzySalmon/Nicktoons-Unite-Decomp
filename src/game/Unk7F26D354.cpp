// Stub written by tools/gen_class_stubs.py: only the registration of
// class TGUITextureSection: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class TGUITextureSection {
    TDECLARE_CLASS();

public:
    TGUITextureSection() __asm__("fn_7F26D3C4");

    TUINT8 m_aUnk[0x20];
};

TClass *TGUITextureSection::GetClass() const { return &ms_oClass; }
TObject *TGUITextureSection::CreateTObject() { return (TObject *)new TGUITextureSection(); }
TObject *TGUITextureSection::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) TGUITextureSection(); }
void TGUITextureSection::InitialiseClass() {}
void TGUITextureSection::DeinitialiseClass() {}
TClass TGUITextureSection::ms_oClass("TGUITextureSection", &TObject::ms_oClass, TGUITextureSection::CreateTObject, TGUITextureSection::CreateTObjectInPlace,
                       TGUITextureSection::InitialiseClass, TGUITextureSection::DeinitialiseClass, 0x10000,
                       sizeof(TGUITextureSection), 4);
