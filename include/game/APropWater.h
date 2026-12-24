#ifndef GAME_APROPWATER_H
#define GAME_APROPWATER_H

#include "game/AWorldPropStatic.h"
#include "game/ACameraCollisionEdge.h"
#include "game/AModelInstance.h"
#include "game/AModelManager.h"
#include "game/AStaticMeshManager.h"
#include "game/AEntityParams.h"
#include "game/ALinearPair.h"
#include "toshi/TRef.h"
#include "toshi/TMatrix44.h"
#include "toshi/TString8.h"
#include "toshi/TPString8.h"

class APlayerData;
class TMatrix44;
class TVector4;
class AStaticMesh;

// A static water prop (0x1C0 bytes). The "WaterLevel", "WaterDepth" and
// "InfiniteWater" properties set its rise/fall; "Model%d" names up to three
// extra models whose UV scroll is set with "UVScroll%d_U"/"UVScroll%d_V".
// The code is in src/game/APropWater.cpp; the virtual slots are numbered as
// in the parent's headers (tools/vtdiff.py lbl_800797E0 lbl_8007A528).
class APropWater : public AWorldPropStatic {
    TDECLARE_CLASS();

public:
    APropWater();
    virtual ~APropWater();

    virtual void Tick(TFLOAT a_fDelta);                          // slot 11
    virtual void SetPosition(const TVector4 &a_rcPosition);             // slot 14
    virtual void OnTouched(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3);      // slot 32
    virtual void HandleMessage(void *a_pUnk, TINT a_iId, TVector4 *a_pUnk2); // slot 33
    virtual void ProcessParams(AEntityParams *a_pProperties);              // slot 34
    virtual void PostCreate();                                         // slot 35
    virtual void OnTriggered(ANTWorldEntity *a_pUnk, void *a_pUnk2);     // slot 43
    virtual TBOOL CanInteract();                                        // slot 48
    virtual TINT IsWater();                                         // slot 51
    virtual TINT CanBeFrozen();                                         // slot 56
    virtual void OnFrozen(TINT a_iUnk);                                         // slot 58
    virtual TINT ShowsIceCube();                                         // slot 60

    // r4 goes to slot 14 (the position) and r5 to slot 66 (lha 0x70 and
    // 0x210 in the original), then r5 is copied to the 0x20 object.
    void Create(const TVector4 &a_rcPosition, const TVector4 &a_rcColour, const TCHAR *a_szName, TINT a_iLevel, TFLOAT a_f1, TINT a_iInfinite, TFLOAT a_f2, TFLOAT a_f3);
    TBOOL IsDrying();
    void SetLevel(TINT a_iLevel);
    void LowerLevel();
    void RaiseLevel();
    static TINT GetLevelByName(const TCHAR *a_szName);

    // Returns the WATER_LEVEL_* names: the data of a removed inline member.
    // Its strings are the ones GetLevelByName's table points to.
    static const TCHAR *UnkStripped(TINT a_iLevel) TSTRIPPED;

    TFLOAT m_fChangeDelayLeft;                  // 0x110
    TFLOAT m_fHeight;                  // 0x114: current water height
    TFLOAT m_fTargetHeight;                  // 0x118: level of the current state
    TINT m_iHasWater;                    // 0x11C: enabled
    TINT m_iLevel;                    // 0x120: water level
    TINT m_iWaterState;                    // 0x124: 0 falling, 1 rising, 2 stopped
    TFLOAT m_fWaterDepth;                  // 0x128: UV scroll speed
    TUINT8 m_aUnk12C[4];               // 0x12C
    TVector4 m_vFullPosition;                // 0x130: the full position
    TINT m_iHits;                    // 0x140: hit counter
    TFLOAT m_fRiseCooldown;                  // 0x144: hit counter's limit
    TINT m_iInfiniteWater;                    // 0x148: InfiniteWater
    TFLOAT m_fChangeDelay;                  // 0x14C: water height
    TFLOAT m_fRiseDelay;                  // 0x150: full height
    TINT m_iHitsToRise;                    // 0x154: hit counter's period
    TFLOAT m_fLevelSpeed;                  // 0x158: rise/fall speed per level
    TINT m_iToggle;                    // 0x15C: toggle
    TINT m_iFrozen;                    // 0x160: frozen
    ALinearPair m_oUnk164;             // 0x164
    TRef<AModelInstance> m_aRef178[3];  // 0x178
    ALinearPair m_aUnk184[3];          // 0x184
}; // 0x1C0

#endif
