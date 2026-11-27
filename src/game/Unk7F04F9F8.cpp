// Stub written by tools/gen_class_stubs.py: only the registration of
// classes AFXShaderHAL, AFXMaterialHAL and AFXMeshHAL: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AFXShader {
public:
    static TClass ms_oClass;
};

class AFXMaterial {
public:
    static TClass ms_oClass;
};

class AFXMesh {
public:
    static TClass ms_oClass;
};

class AFXShaderHAL {
    TDECLARE_CLASS();

public:
    AFXShaderHAL() __asm__("fn_7F04FB48");

    TUINT8 m_aUnk[0x7c];
};

class AFXMaterialHAL {
    TDECLARE_CLASS();

public:
    AFXMaterialHAL() __asm__("fn_7F04FFDC");

    TUINT8 m_aUnk[0x98];
};

class AFXMeshHAL {
    TDECLARE_CLASS();

public:
    AFXMeshHAL() __asm__("fn_7F0508AC");

    TUINT8 m_aUnk[0x24];
};

TClass *AFXShaderHAL::GetClass() const { return &ms_oClass; }
TObject *AFXShaderHAL::CreateTObject() { return (TObject *)new AFXShaderHAL(); }
TObject *AFXShaderHAL::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AFXShaderHAL(); }
void AFXShaderHAL::InitialiseClass() {}
void AFXShaderHAL::DeinitialiseClass() {}
TClass AFXShaderHAL::ms_oClass("AFXShaderHAL", &AFXShader::ms_oClass, AFXShaderHAL::CreateTObject, AFXShaderHAL::CreateTObjectInPlace,
                       AFXShaderHAL::InitialiseClass, AFXShaderHAL::DeinitialiseClass, 0x10000,
                       sizeof(AFXShaderHAL), 16);

TClass *AFXMaterialHAL::GetClass() const { return &ms_oClass; }
TObject *AFXMaterialHAL::CreateTObject() { return (TObject *)new AFXMaterialHAL(); }
TObject *AFXMaterialHAL::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AFXMaterialHAL(); }
void AFXMaterialHAL::InitialiseClass() {}
void AFXMaterialHAL::DeinitialiseClass() {}
TClass AFXMaterialHAL::ms_oClass("AFXMaterialHAL", &AFXMaterial::ms_oClass, AFXMaterialHAL::CreateTObject, AFXMaterialHAL::CreateTObjectInPlace,
                       AFXMaterialHAL::InitialiseClass, AFXMaterialHAL::DeinitialiseClass, 0x10000,
                       sizeof(AFXMaterialHAL), 4);

TClass *AFXMeshHAL::GetClass() const { return &ms_oClass; }
TObject *AFXMeshHAL::CreateTObject() { return (TObject *)new AFXMeshHAL(); }
TObject *AFXMeshHAL::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AFXMeshHAL(); }
void AFXMeshHAL::InitialiseClass() {}
void AFXMeshHAL::DeinitialiseClass() {}
TClass AFXMeshHAL::ms_oClass("AFXMeshHAL", &AFXMesh::ms_oClass, AFXMeshHAL::CreateTObject, AFXMeshHAL::CreateTObjectInPlace,
                       AFXMeshHAL::InitialiseClass, AFXMeshHAL::DeinitialiseClass, 0x10000,
                       sizeof(AFXMeshHAL), 4);
