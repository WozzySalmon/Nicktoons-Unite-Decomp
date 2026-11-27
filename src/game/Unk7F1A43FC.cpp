// Stub written by tools/gen_class_stubs.py: only the registration of
// class AZombieBase: the TClass object, GetClass and the functions
// the TClass is built from (a non-empty initialise function stays the
// original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class ANTCharEntity {
public:
    static TClass ms_oClass;
};

class AZombieBase {
    TDECLARE_CLASS();

    TUINT8 m_aUnk[0x33c];
};

TClass *AZombieBase::GetClass() const { return &ms_oClass; }
TClass AZombieBase::ms_oClass("AZombieBase", &ANTCharEntity::ms_oClass, AZombieBase::CreateTObject, AZombieBase::CreateTObjectInPlace,
                       AZombieBase::InitialiseClass, AZombieBase::DeinitialiseClass, 0x10000,
                       sizeof(AZombieBase), 16);
