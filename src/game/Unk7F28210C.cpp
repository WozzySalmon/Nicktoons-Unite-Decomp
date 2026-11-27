// Stub written by tools/gen_class_stubs.py: only the registration of
// class TGUITextureAnimationBlock: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class PPropertyBlock {
public:
    virtual TClass *GetClass() const;
    virtual void Delete();
    virtual ~PPropertyBlock();
    static TClass ms_oClass;
};

class TGUITextureAnimationBlock : public PPropertyBlock {
    TDECLARE_CLASS();

public:
    virtual ~TGUITextureAnimationBlock();

    TUINT8 m_aUnk[0xc];
};

TDEFINE_CLASS_NORUNTIME(TGUITextureAnimationBlock, PPropertyBlock, 0x10000, 1);

TGUITextureAnimationBlock::~TGUITextureAnimationBlock() {}
