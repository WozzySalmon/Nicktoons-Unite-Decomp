// Stub written by tools/gen_class_stubs.py: only the registration of
// classes ASkinShaderHAL, ASkinMaterialHAL and ASkinMeshHAL: the TClass object, GetClass and the functions
// the TClass is built from (a non-empty initialise function stays the
// original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class ASkinShader {
public:
    static TClass ms_oClass;
};

class ASkinMaterial {
public:
    static TClass ms_oClass;
};

class ASkinMesh {
public:
    static TClass ms_oClass;
};

class ASkinShaderHAL {
    TDECLARE_CLASS();

    TUINT8 m_aUnk[0x9c];
};

class ASkinMaterialHAL {
    TDECLARE_CLASS();

    TUINT8 m_aUnk[0x60];
};

class ASkinMeshHAL {
    TDECLARE_CLASS();

    TUINT8 m_aUnk[0x24];
};

TDEFINE_CLASS_EXTERN(ASkinShaderHAL, ASkinShader, 0x10000, 16);

TDEFINE_CLASS_EXTERN(ASkinMaterialHAL, ASkinMaterial, 0x10000, 4);

TDEFINE_CLASS_EXTERN(ASkinMeshHAL, ASkinMesh, 0x10000, 4);
