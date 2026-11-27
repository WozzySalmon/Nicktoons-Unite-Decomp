// Stub written by tools/gen_class_stubs.py: only the registration of
// class AVideoHudElement: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AVideoHudElement : public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AVideoHudElement();

    AVideoHudElement() __asm__("fn_7F0159E8");

    TUINT8 m_aUnk[0x4c];
};

TClass *AVideoHudElement::GetClass() const { return &ms_oClass; }
TObject *AVideoHudElement::CreateTObject() { return (TObject *)new AVideoHudElement(); }
TObject *AVideoHudElement::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AVideoHudElement(); }
void AVideoHudElement::InitialiseClass() {}
void AVideoHudElement::DeinitialiseClass() {}
TClass AVideoHudElement::ms_oClass("AVideoHudElement", &TObject::ms_oClass, AVideoHudElement::CreateTObject, AVideoHudElement::CreateTObjectInPlace,
                       AVideoHudElement::InitialiseClass, AVideoHudElement::DeinitialiseClass, 0x10000,
                       sizeof(AVideoHudElement), 16);

AVideoHudElement::~AVideoHudElement() {}
