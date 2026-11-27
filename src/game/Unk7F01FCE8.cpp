// Stub written by tools/gen_class_stubs.py: only the registration of
// class AFreeCamera: its TClass object, GetClass and the functions
// the TClass is built from. The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class ACamera {
public:
    static TClass ms_oClass;
};

class AFreeCamera {
    TDECLARE_CLASS();

    TUINT8 m_aUnk[0x10c];
};

TDEFINE_CLASS_EXTERN(AFreeCamera, ACamera, 0x10001, 16);
