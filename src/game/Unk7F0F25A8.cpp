// Stub written by tools/gen_class_stubs.py: only the registration of
// class AWalker: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AEnemyBoss {
public:
    static TClass ms_oClass;
};

// A base class with 0x28 bytes of data before TObject.
class TStubBase28 {
    TUINT8 m_aUnk[0x28];
};

class AWalker : public TStubBase28, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AWalker();

    AWalker() __asm__("fn_7F0F2640");

    TUINT8 m_aUnk[0xaf4];
};

TClass *AWalker::GetClass() const { return &ms_oClass; }
TObject *AWalker::CreateTObject() { return new AWalker(); }
TObject *AWalker::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AWalker(); }
void AWalker::InitialiseClass() {}
void AWalker::DeinitialiseClass() {}
TClass AWalker::ms_oClass("AWalker", &AEnemyBoss::ms_oClass, AWalker::CreateTObject, AWalker::CreateTObjectInPlace,
                       AWalker::InitialiseClass, AWalker::DeinitialiseClass, 0x10000,
                       sizeof(AWalker), 16);
