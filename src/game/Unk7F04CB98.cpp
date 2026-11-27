// Stub written by tools/gen_class_stubs.py: only the registration of
// classes ALineShaderHAL, ALineMaterialHAL and ALineMeshHAL: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class ALineShader {
public:
    virtual TClass *GetClass() const;
    virtual void Delete();
    virtual ~ALineShader();
    static TClass ms_oClass;
};

class ALineMaterial {
public:
    static TClass ms_oClass;
};

class ALineMesh {
public:
    static TClass ms_oClass;
};

class ALineShaderHAL : public ALineShader {
    TDECLARE_CLASS();

public:
    virtual ~ALineShaderHAL() {};

    ALineShaderHAL() __asm__("fn_7F04CD58");

    TUINT8 m_aUnk[0xc];
};

class ALineMaterialHAL {
    TDECLARE_CLASS();

    TUINT8 m_aUnk[0x44];
};

class ALineMeshHAL {
    TDECLARE_CLASS();

    TUINT8 m_aUnk[0xc];
};

TClass *ALineShaderHAL::GetClass() const { return &ms_oClass; }
TObject *ALineShaderHAL::CreateTObject() { return (TObject *)new ALineShaderHAL(); }
TObject *ALineShaderHAL::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ALineShaderHAL(); }
void ALineShaderHAL::InitialiseClass() {}
void ALineShaderHAL::DeinitialiseClass() {}
TClass ALineShaderHAL::ms_oClass("ALineShaderHAL", &ALineShader::ms_oClass, ALineShaderHAL::CreateTObject, ALineShaderHAL::CreateTObjectInPlace,
                       ALineShaderHAL::InitialiseClass, ALineShaderHAL::DeinitialiseClass, 0x10000,
                       sizeof(ALineShaderHAL), 4);

TDEFINE_CLASS_EXTERN(ALineMaterialHAL, ALineMaterial, 0x10000, 4);

TDEFINE_CLASS_EXTERN(ALineMeshHAL, ALineMesh, 0x10000, 4);
