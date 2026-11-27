// Stub written by tools/gen_class_stubs.py: only the registration of
// class AGUIInputContext: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class TGUIInputContext {
public:
    virtual TClass *GetClass() const;
    virtual void Delete();
    virtual ~TGUIInputContext();
    static TClass ms_oClass;
};

class AGUIInputContext : public TGUIInputContext {
    TDECLARE_CLASS();

public:
    virtual ~AGUIInputContext();

    TUINT8 m_aUnk[0x24];
};

TDEFINE_CLASS_EXTERN(AGUIInputContext, TGUIInputContext, 0x10000, 4);

AGUIInputContext::~AGUIInputContext() {}
