#ifndef GAME_ACROCKERSHIELDEFFECT_H
#define GAME_ACROCKERSHIELDEFFECT_H

#include "game/AShieldEffect.h"

// One of the three small shield effects allocated by
// AShieldCalamitousCrocker's constructor: 0x40 bytes from TMalloc, vtable
// _vt.20ACrockerShieldEffect at 0x34. Its code is in game/ACrockerShieldEffect.cpp
// ("fx_ttshieldimpact"). The eight bytes after the 0x38-byte base make sizeof(this) the size the
// original allocates, so the ordinary operator new emits TMalloc(0x40,...).
// Its two overrides only call the base.
class ACrockerShieldEffect : public AShieldEffect {
public:
    ACrockerShieldEffect();
    virtual ~ACrockerShieldEffect();
    virtual void Start(const TVector4 &a_rcPosition, TVector4 *a_pHitPosition, void *a_pAttacker); // slot 1
    virtual void Update(TFLOAT a_fDeltaTime); // slot 3

    TUINT8 m_aUnk38[0x8]; // 0x38..0x3F
};

#endif
