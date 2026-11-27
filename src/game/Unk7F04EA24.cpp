// Stub written by tools/gen_class_stubs.py: only the registration of
// classes AWaterShader, AWaterMaterial and AWaterMesh: the TClass object, GetClass and the functions
// the TClass is built from (a non-empty initialise function stays the
// original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class TShader {
public:
    static TClass ms_oClass;
};

class TMaterial {
public:
    static TClass ms_oClass;
};

class TMesh {
public:
    static TClass ms_oClass;
};

class AWaterShader {
    TDECLARE_CLASS();

    TUINT8 m_aUnk[0x30];
};

class AWaterMaterial {
    TDECLARE_CLASS();

    TUINT8 m_aUnk[0x50];
};

class AWaterMesh {
    TDECLARE_CLASS();

    TUINT8 m_aUnk[0x20];
};

TDEFINE_CLASS_NORUNTIME(AWaterShader, TShader, 0x10000, 1);

TDEFINE_CLASS_NORUNTIME(AWaterMaterial, TMaterial, 0x10000, 1);

TDEFINE_CLASS_NORUNTIME(AWaterMesh, TMesh, 0x10000, 1);
