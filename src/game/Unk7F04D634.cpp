// Stub written by tools/gen_class_stubs.py: only the registration of
// classes AWorldShaderHAL, AWorldMaterialHAL and AWorldMeshHAL: the TClass object, GetClass and the functions
// the TClass is built from (a non-empty initialise function stays the
// original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AWorldShader {
public:
    static TClass ms_oClass;
};

class AWorldMaterial {
public:
    static TClass ms_oClass;
};

class AWorldMesh {
public:
    static TClass ms_oClass;
};

class AWorldShaderHAL {
    TDECLARE_CLASS();

    TUINT8 m_aUnk[0x74];
};

class AWorldMaterialHAL {
    TDECLARE_CLASS();

    TUINT8 m_aUnk[0x5c];
};

class AWorldMeshHAL {
    TDECLARE_CLASS();

    TUINT8 m_aUnk[0x18];
};

TClass *AWorldShaderHAL::GetClass() const { return &ms_oClass; }
TClass AWorldShaderHAL::ms_oClass("AWorldShaderHAL", &AWorldShader::ms_oClass, AWorldShaderHAL::CreateTObject, AWorldShaderHAL::CreateTObjectInPlace,
                       AWorldShaderHAL::InitialiseClass, AWorldShaderHAL::DeinitialiseClass, 0x10000,
                       sizeof(AWorldShaderHAL), 4);

TDEFINE_CLASS_EXTERN(AWorldMaterialHAL, AWorldMaterial, 0x10000, 4);

TDEFINE_CLASS_EXTERN(AWorldMeshHAL, AWorldMesh, 0x10000, 4);
