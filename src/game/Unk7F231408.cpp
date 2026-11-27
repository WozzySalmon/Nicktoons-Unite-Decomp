// Stub written by tools/gen_class_stubs.py: only the registration of
// classes AParticleEmitter and AParticleEmitterType: the TClass object, GetClass and the functions
// the TClass is built from (a non-empty initialise function stays the
// original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AParticleEmitter {
    TDECLARE_CLASS();

    TUINT8 m_aUnk[0x1c];
};

class AParticleEmitterType {
    TDECLARE_CLASS();

    TUINT8 m_aUnk[0xec];
};

TDEFINE_CLASS_NORUNTIME(AParticleEmitter, TObject, 0x10000, 1);

TDEFINE_CLASS_EXTERN(AParticleEmitterType, TObject, 0x10000, 16);
