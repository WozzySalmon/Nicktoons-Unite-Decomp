// Stub written by tools/gen_class_stubs.py: only the registration of
// classes AAISchedule and AAISchedulePure: the TClass object, GetClass and the functions
// the TClass is built from (a non-empty initialise function stays the
// original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class ANTEntityComponent {
public:
    static TClass ms_oClass;
};

class AAISchedule {
    TDECLARE_CLASS();

    TUINT8 m_aUnk[0x3c];
};

class AAISchedulePure {
    TDECLARE_CLASS();

    TUINT8 m_aUnk[0x14];
};

TDEFINE_CLASS_EXTERN(AAISchedule, AAISchedulePure, 0x10000, 4);

TDEFINE_CLASS_NORUNTIME(AAISchedulePure, ANTEntityComponent, 0x10000, 1);
