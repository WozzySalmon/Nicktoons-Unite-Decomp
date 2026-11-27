// Stub written by tools/gen_class_stubs.py: only the registration of
// class ADialogHudElement: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AHudElement {
public:
    static TClass ms_oClass;
};

class ADialogHudElement {
    TDECLARE_CLASS();

    TUINT8 m_aUnk[0x18];
};

TDEFINE_CLASS_NORUNTIME(ADialogHudElement, AHudElement, 0x10000, 1);
