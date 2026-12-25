#ifndef GAME_ATIMMYWEAPON_H
#define GAME_ATIMMYWEAPON_H

#include "game/AWeapon.h"
#include "game/AApplication.h"
#include "game/ANamedAnimation.h"
#include "toshi/T2Allocator.h"
#include "toshi/TRef.h"
#include "toshi/TRefCounted.h"
#include "toshi/TPString8.h"
#include "toshi/TVector4.h"

class TPString8;
class PProperties;
class TSkeleton;
class AAnimationBreakpoint;
class AAnimationBreakpointSound;

// AApplication's animation-breakpoint database, whose singleton pointer is
// g_pAnimatableObjectManager. The four methods below are the string-table calls made by
// the powerup helpers.
typedef AAnimatableObjectManager AAnimatableObjectManagerView;

// Timmy's weapon (0x10 bytes, no data of its own): the base of the other
// Timmy weapons, such as AWeaponFreezeRay. Its unit also holds the loading
// of the game's "PowerupData" symbol and the helpers that make powerups.
class ATimmyWeapon : public AWeapon {
    TDECLARE_CLASS();

public:
    virtual ~ATimmyWeapon() {}

    class AAnimatableObject *CreateModel(TPString8 *a_pString);
    void DestroyModel(void *a_pObj);
    void AddNamedAnimation(class AAnimatableObject *a_pData, TPString8 *a_pName, TBOOL a_bFlag);

    // AWeapon::SetVisible overridden with an empty body.
    virtual void SetVisible(TBOOL a_bUnk);

    virtual void *GetEntity();
    virtual void AttachTo(void *a_pUnk);
    virtual void SetFiring(TINT a_iUnk);
    virtual void *GetWeaponModel();
    virtual void UpdateAttachments();
    virtual TVector4 GetMuzzlePosition();
};

void LoadPowerupData(const TCHAR *a_szFile);
void UnloadPowerupData();

#endif
