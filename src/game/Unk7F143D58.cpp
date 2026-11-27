// Stub written by tools/gen_class_stubs.py: only the registration of
// class APickupInvulnerability: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class APickupSphere {
public:
    static TClass ms_oClass;
};

class APickupInvulnerability {
    TDECLARE_CLASS();

    TUINT8 m_aUnk[0x2fc];
};

TDEFINE_CLASS_EXTERN(APickupInvulnerability, APickupSphere, 0x10000, 16);
