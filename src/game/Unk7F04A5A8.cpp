// Stub written by tools/gen_class_stubs.py: only the registration of
// classes ASpriteShader, ASpriteMaterial and ASpriteMesh: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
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
    virtual TClass *GetClass() const;
    virtual void Delete();
    virtual ~TMaterial();
    static TClass ms_oClass;
};

class TMesh {
public:
    static TClass ms_oClass;
};

class ASpriteShader {
    TDECLARE_CLASS();

    TUINT8 m_aUnk[0xfc];
};

class ASpriteMaterial : public TMaterial {
    TDECLARE_CLASS();

public:
    virtual ~ASpriteMaterial();

    TUINT8 m_aUnk[0x50];
};

class ASpriteMesh {
    TDECLARE_CLASS();

    TUINT8 m_aUnk[0x1c];
};

TDEFINE_CLASS_NORUNTIME(ASpriteShader, TShader, 0x10000, 1);

TDEFINE_CLASS_NORUNTIME(ASpriteMaterial, TMaterial, 0x10000, 1);

ASpriteMaterial::~ASpriteMaterial() {}

TDEFINE_CLASS_NORUNTIME(ASpriteMesh, TMesh, 0x10000, 1);
