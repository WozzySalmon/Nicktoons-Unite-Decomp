// Unit 0x7F16C240-0x7F16C7F8 (was game/Unk7F16C240.cpp): AProjectile
// (include/game/AProjectile.h).

#include <new>
#include "game/AProjectile.h"
#include "game/ARandom.h"
#include "toshi/TStringManager.h"

// Tables of projectile names in the game's .data; their strings are the
// ones the two lookups compare.
extern const TCHAR *lbl_800B81FC[10];
extern const TCHAR *lbl_800B8224[3];

// The object at lbl_80195C20, which Unk06 hands the projectile back to.
class TUnk80195C20 {
public:
    void Unk7F16D650(AProjectile *a_pProjectile) __asm__("fn_7F16D650");
};
extern TUnk80195C20 *lbl_80195C20;

TINT Unk7F16C240(TINT a_iUnk) __asm__("fn_7F16C240");
TINT Unk7F16C368(const TCHAR *a_szName) __asm__("fn_7F16C368");
TINT Unk7F16C3D8(const TCHAR *a_szName) __asm__("fn_7F16C3D8");
TINT Unk7F16C440(TINT a_iUnk) __asm__("fn_7F16C440");

TINT Unk7F16C240(TINT a_iUnk)
{
    TRandom *pRandom = &ARandom::GetSingleton()->m_oRandom;

    switch (a_iUnk) {
    case 4:
        return 3;
    case 5:
        return 4;
    case 6:
        return 5;
    case 7: {
        TINT iRandom = pRandom->GetInt(100);
        if (iRandom <= 0x4F)
            goto ret2;
        if (iRandom < 0x5A) return 1;
        return 0;
    }
    case 3:
    ret2:
        return 2;
    case 8: {
        TINT iRandom = pRandom->GetInt(100);
        if (iRandom <= 0x4F) {
        ret1:
            return 1;
        }
        if (iRandom < 0x5A) return 2;
        return 0;
    }
    case 2:
        goto ret1;
    case 9: {
        TINT iRandom = pRandom->GetInt(100);
        if (iRandom <= 0x4F) {
        ret0:
            return 0;
        }
        if (iRandom <= 0x59) return 1;
        return 2;
    }
    case 1:
        goto ret0;
    case 0:
        return 10;
    default:
        return 10;
    }
}

TINT Unk7F16C368(const TCHAR *a_szName)
{
    if (a_szName == TNULL)
        return 0;

    for (TINT i = 0; i <= 9; i++) {
        if (TStringManager::String8CompareNoCase(lbl_800B81FC[i], a_szName) == 0)
            return i;
    }
    return 0;
}

TINT Unk7F16C3D8(const TCHAR *a_szName)
{
    for (TINT i = 0; i <= 2; i++) {
        if (TStringManager::String8CompareNoCase(lbl_800B8224[i], a_szName) == 0)
            return i;
    }
    return 0xC;
}

TINT Unk7F16C440(TINT a_iUnk)
{
    switch (a_iUnk) {
    case 1:
        return 10;
    case 2:
        return 10;
    case 0:
        return 10;
    default:
        return 0;
    }
}

TDEFINE_CLASS_NORUNTIME(AProjectile, TObject, 0x10000, 1);

AProjectile::AProjectile(void *a_pUnk38)
{
    m_iUnk30 = 0;
    m_pUnk38 = a_pUnk38;
}

AProjectile::~AProjectile() {}

void AProjectile::Unk7F16C540()
{
    m_fUnk34 = 6.0f;
}

void AProjectile::Unk03(TFLOAT a_fDeltaTime)
{
    TVector4 vOffset = m_vUnk20 * a_fDeltaTime;
    m_vUnk10.Add(vOffset);
}

void AProjectile::Unk7F16C5DC(TFLOAT a_fDeltaTime)
{
    m_fUnk34 -= a_fDeltaTime;
    if (m_fUnk34 > 0.0f)
        return;

    // The virtual function at vtable offset 0x40 (slot 7, pure here).
    Unk07();
}

void AProjectile::Unk06()
{
    if (m_iUnk30 == 0)
        return;

    lbl_80195C20->Unk7F16D650(this);
    m_iUnk30 = 0;
}
