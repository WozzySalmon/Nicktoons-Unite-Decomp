// Stub written by tools/gen_class_stubs.py: only the registration of
// class AGUIAudioContext: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class TGUIAudioContext {
public:
    virtual TClass *GetClass() const;
    virtual void Delete();
    virtual ~TGUIAudioContext();
    static TClass ms_oClass;
};

class AGUIAudioContext : public TGUIAudioContext {
    TDECLARE_CLASS();

public:
    virtual ~AGUIAudioContext();

};

TDEFINE_CLASS_EXTERN(AGUIAudioContext, TGUIAudioContext, 0x10000, 4);

AGUIAudioContext::~AGUIAudioContext() {}
