// Stub written by tools/gen_class_stubs.py: only the registration of
// classes ASpriteShaderHAL, ASpriteMaterialHAL and ASpriteMeshHAL: the TClass object, GetClass and the functions
// the TClass is built from (a non-empty initialise function stays the
// original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class ASpriteShader {
public:
    static TClass ms_oClass;
};

class ASpriteMaterial {
public:
    static TClass ms_oClass;
};

class ASpriteMesh {
public:
    static TClass ms_oClass;
};

class ASpriteShaderHAL {
    TDECLARE_CLASS();

    TUINT8 m_aUnk[0xfc];
};

class ASpriteMaterialHAL {
    TDECLARE_CLASS();

    TUINT8 m_aUnk[0x50];
};

class ASpriteMeshHAL {
    TDECLARE_CLASS();

    TUINT8 m_aUnk[0x1c];
};

TDEFINE_CLASS_EXTERN(ASpriteShaderHAL, ASpriteShader, 0x10000, 16);

TDEFINE_CLASS_EXTERN(ASpriteMaterialHAL, ASpriteMaterial, 0x10000, 4);

TDEFINE_CLASS_EXTERN(ASpriteMeshHAL, ASpriteMesh, 0x10000, 4);
