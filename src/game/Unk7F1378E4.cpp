// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropSoundEmitter: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class ANTWorldEntity {
public:
    static TClass ms_oClass;
};

// A base class with 0x18 bytes of data before TObject.
class TStubBase18 {
    TUINT8 m_aUnk[0x18];
};

class APropSoundEmitter : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~APropSoundEmitter();

    APropSoundEmitter() __asm__("fn_7F13797C");

    TUINT8 m_aUnk[0xd4];
};

TClass *APropSoundEmitter::GetClass() const { return &ms_oClass; }
TObject *APropSoundEmitter::CreateTObject() { return new APropSoundEmitter(); }
TObject *APropSoundEmitter::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) APropSoundEmitter(); }
void APropSoundEmitter::InitialiseClass() {}
void APropSoundEmitter::DeinitialiseClass() {}
TClass APropSoundEmitter::ms_oClass("APropSoundEmitter", &ANTWorldEntity::ms_oClass, APropSoundEmitter::CreateTObject, APropSoundEmitter::CreateTObjectInPlace,
                       APropSoundEmitter::InitialiseClass, APropSoundEmitter::DeinitialiseClass, 0x10000,
                       sizeof(APropSoundEmitter), 16);
