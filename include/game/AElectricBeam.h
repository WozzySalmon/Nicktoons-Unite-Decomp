#ifndef GAME_AELECTRICBEAM_H
#define GAME_AELECTRICBEAM_H

#include "toshi/TRef.h"
#include "game/AModelInstance.h"
#include "game/AKeyframedPair.h"

class TMatrix44;
class TVector4;
class AEntityParams;


// One of the three 0x34-byte electric beams of APropDoorElectric. It holds a
// counted model instance and the indexed state at +0x4. The constructor,
// destructor and the other functions below are in
// src/game/AElectricBeam.cpp.
class AElectricBeam {
public:
    AElectricBeam();
    ~AElectricBeam();

    void CreateBeam(TINT a_iIndex);
    void SetBeamMatrix(TMatrix44 &a_rMatrix);
    void SetBeamPosition(TVector4 &a_rOut);
    void GetBeamPosition(TVector4 &a_rVector);
    void UpdateBeam(TFLOAT a_fUnk);
    void UpdateBeamBillboard();
    void HideBeam();

    TRef<AModelInstance> m_oModel; // 0x0: the counted model instance
    ARandomKeyframedPair m_oState;         // 0x4..0x33

private:
    // The unit's .rodata has an empty string after "bad_alloc" that no code
    // uses (a stripped inline).
    const TCHAR *UnkStripped() TSTRIPPED;
};

inline const TCHAR *AElectricBeam::UnkStripped() { return ""; }

#endif
