#ifndef GAME_AJELLYFISH_H
#define GAME_AJELLYFISH_H

#include "game/APropPlatform.h"
#include "game/AJellyFishSchedule.h"
#include "game/AEntityParams.h"

class ANTWorldEntity;
class TPString8Static;
class ADoodleLure;

// A jellyfish (0x280 bytes, aligned to 16): a platform prop that swims
// between the entries of a table at 0x230. Its main vtable is
// lbl_800635B0, its TObject vtable lbl_800638D8 and the
// ATriggerUtil one lbl_80063590. The code is in src/game/AJellyFish.cpp.
class AJellyFish : public APropPlatform {
    TDECLARE_CLASS();

public:
    AJellyFish();
    virtual ~AJellyFish(); // slot 1

    // The non-virtual helpers keep their addresses' names.
    void SetStage(TINT a_iUnk);
    void CheckContact();
    TBOOL PlayLoopingAnimation(const class TPString8 &a_rName);
    TINT ChooseDestination();
    void EndMove(TINT a_iUnk);
    void ClearLure(ADoodleLure *a_pUnk);

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void SetState(TINT a_iUnk1, TFLOAT a_fUnk); // slot 25
    virtual void OnTouched(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3); // slot 32
    virtual void HandleMessage(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut); // slot 33
    virtual void ProcessParams(class AEntityParams *a_pProperties); // slot 34
    virtual void OnSteppedOn(ANTWorldEntity *a_pEntity); // slot 89
    virtual void SelectSchedule(); // slot 90
    virtual TObject *CreateBehaviour(); // slot 91
    virtual void CreateSchedule(); // slot 92
    virtual void CreateNavigator(); // slot 93
    virtual void CreateMotor(); // slot 94
    virtual void SetLure(ADoodleLure *a_pUnk); // slot 95
    virtual void StartMove(const TVector4 &a_rFrom, const TVector4 &a_rTo, TVector4 &a_rOut); // slot 96
    virtual void UpdateFacing(TFLOAT a_fDeltaTime); // slot 97
    virtual void PlayStateAnimation(TINT a_iUnk); // slot 98
    virtual void UpdateIdleAnimation(TFLOAT a_fDeltaTime); // slot 99

    ADoodleLure *m_pDoodleLure;   // 0x260: the DoodleBob state being used, TNULL when none
    TINT m_iFishState;            // 0x264: the jellyfish's state (0..5)
    TINT m_iWaypoint;            // 0x268: the current waypoint, -1 when none
    class APropTramp *m_pTramp; // 0x26C
    TUINT8 m_aUnk270[0x10];     // 0x270..0x27F: alignment padding
};

#endif
