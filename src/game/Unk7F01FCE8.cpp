// Stub written by tools/gen_class_stubs.py: only the registration of
// class AFreeCamera: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class ACamera {
public:
    virtual TClass *GetClass() const;
    virtual void Delete();
    virtual ~ACamera();
    static TClass ms_oClass;
};

class AFreeCamera : public ACamera {
    TDECLARE_CLASS();

public:
    virtual ~AFreeCamera();

    AFreeCamera() __asm__("fn_7F01FF6C");

    TUINT8 m_aUnk[0x10c];
};

TClass *AFreeCamera::GetClass() const { return &ms_oClass; }
TObject *AFreeCamera::CreateTObject() { return (TObject *)new AFreeCamera(); }
TObject *AFreeCamera::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AFreeCamera(); }
void AFreeCamera::InitialiseClass() {}
void AFreeCamera::DeinitialiseClass() {}
TClass AFreeCamera::ms_oClass("AFreeCamera", &ACamera::ms_oClass, AFreeCamera::CreateTObject, AFreeCamera::CreateTObjectInPlace,
                       AFreeCamera::InitialiseClass, AFreeCamera::DeinitialiseClass, 0x10001,
                       sizeof(AFreeCamera), 16);

AFreeCamera::~AFreeCamera() {}
