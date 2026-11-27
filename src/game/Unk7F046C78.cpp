// Stub written by tools/gen_class_stubs.py: only the registration of
// classes ASysShader, ASysMaterial and ASysMesh: the TClass object, GetClass, the functions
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

class ASysShader {
    TDECLARE_CLASS();

    TUINT8 m_aUnk[0xc];
};

class ASysMaterial : public TMaterial {
    TDECLARE_CLASS();

public:
    virtual ~ASysMaterial();

    TUINT8 m_aUnk[0x6c];
};

class ASysMesh {
    TDECLARE_CLASS();

    TUINT8 m_aUnk[0x30];
};

TDEFINE_CLASS_NORUNTIME(ASysShader, TShader, 0x10000, 1);

TDEFINE_CLASS_NORUNTIME(ASysMaterial, TMaterial, 0x10000, 1);

ASysMaterial::~ASysMaterial() {}

TDEFINE_CLASS_NORUNTIME(ASysMesh, TMesh, 0x10000, 1);
