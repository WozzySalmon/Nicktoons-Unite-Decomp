// Stub written by tools/gen_class_stubs.py: only the registration of
// class TGUITextureAnimation: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class TGUITextureSection {
public:
    static TClass ms_oClass;
};

class TGUITextureAnimation {
    TDECLARE_CLASS();

public:
    TGUITextureAnimation() __asm__("fn_7F284890");

    TUINT8 m_aUnk[0x34];
};

TClass *TGUITextureAnimation::GetClass() const { return &ms_oClass; }
TObject *TGUITextureAnimation::CreateTObject() { return (TObject *)new TGUITextureAnimation(); }
TObject *TGUITextureAnimation::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) TGUITextureAnimation(); }
void TGUITextureAnimation::InitialiseClass() {}
void TGUITextureAnimation::DeinitialiseClass() {}
TClass TGUITextureAnimation::ms_oClass("TGUITextureAnimation", &TGUITextureSection::ms_oClass, TGUITextureAnimation::CreateTObject, TGUITextureAnimation::CreateTObjectInPlace,
                       TGUITextureAnimation::InitialiseClass, TGUITextureAnimation::DeinitialiseClass, 0x10000,
                       sizeof(TGUITextureAnimation), 4);
