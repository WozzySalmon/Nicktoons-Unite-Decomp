#ifndef GAME_APROPDOORELECTRIC_H
#define GAME_APROPDOORELECTRIC_H

#include "game/AWorldPropStatic.h"
#include "game/AElectricBeam.h"

// A static prop with three electric beams (0x1B0 bytes). The beams are at
// +0x110, 0x34 bytes apart; m_iSwitchedOff says whether the beams have been
// switched on. The code is in src/game/APropDoorElectric.cpp.
class APropDoorElectric : public AWorldPropStatic {
    TDECLARE_CLASS();

public:
    APropDoorElectric();
    virtual ~APropDoorElectric();

    // The slots whose functions differ from AWorldPropStatic's
    // (tools/vtdiff.py _vt.17APropDoorElectric _vt.16AWorldPropStatic).
    virtual void Tick(TFLOAT a_fDeltaTime);   // slot 11
    virtual void SetMatrix(const TMatrix44 &a_rcTransform); // slot 12
    virtual void SetPosition(const TVector4 &a_rcPosition);   // slot 14
    virtual void UpdateVisibility(void *a_pPlanes, TINT a_iCount); // slot 20
    virtual void ProcessParams(AEntityParams *a_pProperties); // slot 34
    virtual void OnTriggered(ANTWorldEntity *a_pActivator, void *a_pData); // slot 43

    void SwitchOff();
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left

    static const TFLOAT ms_afBeamOffsets[3]; // the beams' heights
    static const TVector4 ms_vUnk;

    AElectricBeam m_aBeams[3]; // 0x110
    TINT m_iSwitchedOff;            // 0x1AC
};

#endif
