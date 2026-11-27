// Stub written by tools/gen_class_stubs.py: only the registration of
// class TGUIDisplayContext: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class TGUIDisplayContext : public TObject {
    TDECLARE_CLASS();

public:
    virtual ~TGUIDisplayContext();

    TUINT8 m_aUnk[0x20c];
};

TDEFINE_CLASS_NORUNTIME(TGUIDisplayContext, TObject, 0x10000, 1);

TGUIDisplayContext::~TGUIDisplayContext() {}
