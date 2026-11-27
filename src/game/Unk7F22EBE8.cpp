// Stub written by tools/gen_class_stubs.py: only the registration of
// class AParticleScale: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AParticleAffector {
public:
    virtual TClass *GetClass() const;
    virtual void Delete();
    virtual ~AParticleAffector();
    static TClass ms_oClass;
};

class AParticleScale : public AParticleAffector {
    TDECLARE_CLASS();

public:
    virtual ~AParticleScale() {};

    AParticleScale() __asm__("fn_7F22EC58");

    TUINT8 m_aUnk[0x1c];
};

TClass *AParticleScale::GetClass() const { return &ms_oClass; }
TObject *AParticleScale::CreateTObject() { return (TObject *)new AParticleScale(); }
TObject *AParticleScale::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AParticleScale(); }
void AParticleScale::InitialiseClass() {}
void AParticleScale::DeinitialiseClass() {}
TClass AParticleScale::ms_oClass("AParticleScale", &AParticleAffector::ms_oClass, AParticleScale::CreateTObject, AParticleScale::CreateTObjectInPlace,
                       AParticleScale::InitialiseClass, AParticleScale::DeinitialiseClass, 0x10000,
                       sizeof(AParticleScale), 4);
