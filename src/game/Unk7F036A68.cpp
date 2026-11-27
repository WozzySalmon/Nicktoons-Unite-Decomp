// Stub written by tools/gen_class_stubs.py: only the registration of
// class AGUITextureFactory: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class TGUITextureFactory {
public:
    static TClass ms_oClass;
};

class AGUITextureFactory {
    TDECLARE_CLASS();

public:
    AGUITextureFactory() __asm__("fn_7F036E60");

    TUINT8 m_aUnk[0x20];
};

TClass *AGUITextureFactory::GetClass() const { return &ms_oClass; }
TObject *AGUITextureFactory::CreateTObject() { return (TObject *)new AGUITextureFactory(); }
TObject *AGUITextureFactory::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AGUITextureFactory(); }
void AGUITextureFactory::InitialiseClass() {}
void AGUITextureFactory::DeinitialiseClass() {}
TClass AGUITextureFactory::ms_oClass("AGUITextureFactory", &TGUITextureFactory::ms_oClass, AGUITextureFactory::CreateTObject, AGUITextureFactory::CreateTObjectInPlace,
                       AGUITextureFactory::InitialiseClass, AGUITextureFactory::DeinitialiseClass, 0x10000,
                       sizeof(AGUITextureFactory), 4);
