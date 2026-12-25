// Unit 0x7F16C240-0x7F16C7F8 (was game/Unk7F16C240.cpp): AProjectile
// (include/game/AProjectile.h).

#include <new>
#include "game/AProjectile.h"
#include "game/ARandom.h"
#include "game/AProjectileManager.h"
#include "toshi/TStringManager.h"

// Tables of projectile names in the game's .data; their strings are the
// ones the two lookups compare.
extern const TCHAR *g_apszPickupKinds[10];
extern const TCHAR *g_apszMaterialKinds[3];

TINT PickRandomPickup(TINT a_iUnk);
TINT GetPickupKind(const TCHAR *a_szName);
TINT GetMaterialKind(const TCHAR *a_szName);
TINT GetPieceCount(TINT a_iUnk);

TINT PickRandomPickup(TINT a_iUnk)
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

TINT GetPickupKind(const TCHAR *a_szName)
{
    if (a_szName == TNULL)
        return 0;

    for (TINT i = 0; i <= 9; i++) {
        if (TStringManager::String8CompareNoCase(g_apszPickupKinds[i], a_szName) == 0)
            return i;
    }
    return 0;
}

TINT GetMaterialKind(const TCHAR *a_szName)
{
    for (TINT i = 0; i <= 2; i++) {
        if (TStringManager::String8CompareNoCase(g_apszMaterialKinds[i], a_szName) == 0)
            return i;
    }
    return 0xC;
}

TINT GetPieceCount(TINT a_iUnk)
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

AProjectile::AProjectile(TINT a_iUnk38)
{
    m_iActive = 0;
    m_iPool = a_iUnk38;
}

AProjectile::~AProjectile() {}

void AProjectile::ResetLifeTime()
{
    m_fLifeTime = 6.0f;
}

void AProjectile::Update(TFLOAT a_fDeltaTime)
{
    TVector4 vOffset = m_vVelocity * a_fDeltaTime;
    m_vPosition.Add(vOffset);
}

void AProjectile::UpdateLifeTime(TFLOAT a_fDeltaTime)
{
    m_fLifeTime -= a_fDeltaTime;
    if (m_fLifeTime > 0.0f)
        return;

    // The virtual function at vtable offset 0x40 (slot 7, pure here).
    OnLifeTimeEnd();
}

void AProjectile::Finish()
{
    if (m_iActive == 0)
        return;

    AProjectileManager::ms_pSingleton->Finish(this);
    m_iActive = 0;
}
