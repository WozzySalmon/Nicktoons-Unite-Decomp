// Stub written by tools/gen_class_stubs.py: only the registration of
// classes AParticleSystemCreateData, AParticleSystemType and AParticleSystemGeneric: the TClass object, GetClass and the functions
// the TClass is built from (a non-empty initialise function stays the
// original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AParticleSystemCreateData {
    TDECLARE_CLASS();

    TUINT8 m_aUnk[0x3c];
};

class AParticleSystemType {
    TDECLARE_CLASS();

    TUINT8 m_aUnk[0x11c];
};

class AParticleSystemGeneric {
    TDECLARE_CLASS();

    TUINT8 m_aUnk[0x19c];
};

TDEFINE_CLASS_NORUNTIME(AParticleSystemCreateData, TObject, 0x10000, 1);

TDEFINE_CLASS_EXTERN(AParticleSystemType, TObject, 0x10000, 16);

TDEFINE_CLASS_EXTERN(AParticleSystemGeneric, TObject, 0x10000, 16);
