// Stub written by tools/gen_class_stubs.py: only the registration of
// class TGUILayoutManager: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class TGUIDeserialisable {
public:
    virtual TClass *GetClass() const;
    virtual void Delete();
    virtual ~TGUIDeserialisable();
    static TClass ms_oClass;
};

class TGUILayoutManager : public TGUIDeserialisable {
    TDECLARE_CLASS();

public:
    virtual ~TGUILayoutManager();

    TUINT8 m_aUnk[0x4];
};

TClass *TGUILayoutManager::GetClass() const { return &ms_oClass; }
TObject *TGUILayoutManager::CreateTObject() { return TNULL; }
TObject *TGUILayoutManager::CreateTObjectInPlace(void *a_pPtr) { return TNULL; }
TClass TGUILayoutManager::ms_oClass("TGUILayoutManager", &TGUIDeserialisable::ms_oClass, TGUILayoutManager::CreateTObject, TGUILayoutManager::CreateTObjectInPlace,
                       TGUILayoutManager::InitialiseClass, TGUILayoutManager::DeinitialiseClass, 0x10000,
                       sizeof(TGUILayoutManager), 1);

TGUILayoutManager::~TGUILayoutManager() {}
