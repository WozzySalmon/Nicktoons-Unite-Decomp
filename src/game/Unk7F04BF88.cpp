// Stub written by tools/gen_class_stubs.py: only the registration of
// classes ASpriteShaderHAL, ASpriteMaterialHAL and ASpriteMeshHAL: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class ASpriteShader {
public:
    virtual TClass *GetClass() const;
    virtual void Delete();
    virtual ~ASpriteShader();
    static TClass ms_oClass;
};

class ASpriteMaterial {
public:
    virtual TClass *GetClass() const;
    virtual void Delete();
    virtual ~ASpriteMaterial();
    static TClass ms_oClass;
};

class ASpriteMesh {
public:
    static TClass ms_oClass;
};

class ASpriteShaderHAL : public ASpriteShader {
    TDECLARE_CLASS();

public:
    virtual ~ASpriteShaderHAL();

    TUINT8 m_aUnk[0xfc];
};

class ASpriteMaterialHAL : public ASpriteMaterial {
    TDECLARE_CLASS();

public:
    virtual ~ASpriteMaterialHAL();

    TUINT8 m_aUnk[0x50];
};

class ASpriteMeshHAL {
    TDECLARE_CLASS();

    TUINT8 m_aUnk[0x1c];
};

TDEFINE_CLASS_EXTERN(ASpriteShaderHAL, ASpriteShader, 0x10000, 16);

ASpriteShaderHAL::~ASpriteShaderHAL() {}

TDEFINE_CLASS_EXTERN(ASpriteMaterialHAL, ASpriteMaterial, 0x10000, 4);

ASpriteMaterialHAL::~ASpriteMaterialHAL() {}

TDEFINE_CLASS_EXTERN(ASpriteMeshHAL, ASpriteMesh, 0x10000, 4);
