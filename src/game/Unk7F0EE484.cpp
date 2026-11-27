// Stub written by tools/gen_class_stubs.py: only the registration of
// class AVlad: the TClass object, GetClass, the functions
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

class AVlad : public TStubBase28, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AVlad();

    AVlad() __asm__("fn_7F0EE51C");

    TUINT8 m_aUnk[0x4e4];
};

TClass *AVlad::GetClass() const { return &ms_oClass; }
TObject *AVlad::CreateTObject() { return new AVlad(); }
TObject *AVlad::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AVlad(); }
void AVlad::InitialiseClass() {}
void AVlad::DeinitialiseClass() {}
TClass AVlad::ms_oClass("AVlad", &AEnemyBoss::ms_oClass, AVlad::CreateTObject, AVlad::CreateTObjectInPlace,
                       AVlad::InitialiseClass, AVlad::DeinitialiseClass, 0x10000,
                       sizeof(AVlad), 16);
