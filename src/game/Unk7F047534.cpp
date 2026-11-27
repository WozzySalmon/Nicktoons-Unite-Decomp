// Stub written by tools/gen_class_stubs.py: only the registration of
// classes ASysShaderHAL, ASysMaterialHAL and ASysMeshHAL: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class ASysShader {
public:
    static TClass ms_oClass;
};

class ASysMaterial {
public:
    static TClass ms_oClass;
};

class ASysMesh {
public:
    virtual TClass *GetClass() const;
    virtual void Delete();
    virtual ~ASysMesh();
    static TClass ms_oClass;
};

class ASysShaderHAL {
    TDECLARE_CLASS();

    TUINT8 m_aUnk[0x5c];
};

class ASysMaterialHAL {
    TDECLARE_CLASS();

    TUINT8 m_aUnk[0x7c];
};

class ASysMeshHAL : public ASysMesh {
    TDECLARE_CLASS();

public:
    virtual ~ASysMeshHAL();

    TUINT8 m_aUnk[0x44];
};

TDEFINE_CLASS_EXTERN(ASysShaderHAL, ASysShader, 0x10000, 4);

TDEFINE_CLASS_EXTERN(ASysMaterialHAL, ASysMaterial, 0x10000, 16);

TDEFINE_CLASS_EXTERN(ASysMeshHAL, ASysMesh, 0x10000, 4);

ASysMeshHAL::~ASysMeshHAL() {}
