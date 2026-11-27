#ifndef TOSHI_TRESOURCE_H
#define TOSHI_TRESOURCE_H

#include "toshi/TObject.h"

// Toshi's render resource (OpenBarnyard's TResource), with only what the
// classes derived from it here need. Its code is in game/Unk7F2A4DB4.cpp,
// not decompiled yet: the functions keep their address names. It has five
// of OpenBarnyard's seven virtual functions; the names are OpenBarnyard's,
// matched by the slots the derived classes call (Create from their Create,
// OnDestroy from TIndexPoolResourceInterface's).
class TResource : public TObject {
public:
    TResource() __asm__("fn_7F2A65D4");
    virtual ~TResource();

    virtual TBOOL Create() __asm__("fn_7F2A6674");
    virtual TBOOL Validate() __asm__("fn_7F2A66A0");
    virtual void Invalidate() __asm__("fn_7F2A68C4");
    virtual void DestroyResource() __asm__("fn_7F2A676C");
    virtual void OnDestroy() __asm__("fn_7F2A668C");

    static TClass ms_oClass;

    TUINT8 m_aUnk04[0x28]; // 0x4
};

#endif
