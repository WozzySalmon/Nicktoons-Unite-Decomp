// Stub written by tools/gen_class_stubs.py: only the registration of
// class AFleabotBoss: the TClass object, GetClass, the functions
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

class AFleabotBoss {
    TDECLARE_CLASS();

    TUINT8 m_aUnk[0x5ac];
};

TDEFINE_CLASS_EXTERN(AFleabotBoss, AEnemyBoss, 0x10000, 16);
