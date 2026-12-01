// Stub written by tools/gen_class_stubs.py (moved from game/Unk7F2AE338.cpp,
// whose range holds the eleven source files before this one): only the registration of
// class TLightingNode: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class TSceneObject : public TObject {
public:
    virtual ~TSceneObject();
    static TClass ms_oClass;
};

class TLightingNode : public TSceneObject {
    TDECLARE_CLASS();

public:
    virtual ~TLightingNode();

    TLightingNode() __asm__("fn_7F2B0394");

    TUINT8 m_aUnk[0xec];
};

TClass *TLightingNode::GetClass() const { return &ms_oClass; }
TObject *TLightingNode::CreateTObject() { return (TObject *)new TLightingNode(); }
TObject *TLightingNode::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) TLightingNode(); }
void TLightingNode::InitialiseClass() {}
void TLightingNode::DeinitialiseClass() {}
TClass TLightingNode::ms_oClass("TLightingNode", &TSceneObject::ms_oClass, TLightingNode::CreateTObject, TLightingNode::CreateTObjectInPlace,
                       TLightingNode::InitialiseClass, TLightingNode::DeinitialiseClass, 0x10000,
                       sizeof(TLightingNode), 16);

TLightingNode::~TLightingNode() {}
