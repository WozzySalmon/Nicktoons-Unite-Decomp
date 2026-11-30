#ifndef GAME_APROJECTILEWATERSPRAY_H
#define GAME_APROJECTILEWATERSPRAY_H

#include "game/AProjectile.h"
#include "game/AParticle.h"
#include "game/TUnk801958E8.h"

// A 0x70-byte, 16-aligned projectile (the class's name comes from the string
// in its unit's static initialiser). It derives from AProjectile (a list node
// at 0, TObject at 8). The code is in src/game/AProjectileWaterSpray.cpp.
class AProjectileWaterSpray : public AProjectile {
    TDECLARE_CLASS();

public:
    AProjectileWaterSpray();
    virtual ~AProjectileWaterSpray();

    virtual void Unk03(TFLOAT a_fDeltaTime);
    virtual void Unk05(const TVector4 &a_rUnk10, const TVector4 &a_rUnk20);
    virtual void Unk06();
    virtual void Unk07();

    void Unk7F18AB18(AParticle *a_pParticle, void *a_pEntity, TINT a_iType,
                     TINT a_iUnk64, const TVector4 &a_rVec, TFLOAT a_fUnk44);

    // Stand-in for a function the original linker removed: its constants are
    // the ones this unit's .rodata holds after TTextureFactory's strings.
    TSTRIPPED TFLOAT UnkStripped1() const;

    TUnk7F063540Source *m_pUnk40; // 0x40: the ignored entity is at +0x20
    TFLOAT m_fUnk44;       // 0x44
    TUINT8 m_aUnk48[8];    // 0x48..0x4F
    TVector4 m_vUnk50;     // 0x50
    AParticle *m_pUnk60;   // 0x60: the particle that is reset on release
    TINT m_iUnk64;         // 0x64
    TUINT8 m_aUnk68[8];    // 0x68..0x6F
};

inline TFLOAT AProjectileWaterSpray::UnkStripped1() const
{
    return -1.0f;
}

#endif
