#ifndef GAME_APROPWATER_H
#define GAME_APROPWATER_H

#include "game/AWorldPropStatic.h"
#include "game/ACameraCollisionEdge.h"
#include "game/AModelInstance.h"
#include "game/TUnk7F05EF50.h"
#include "game/TUnk80195870.h"
#include "game/TUnk7F069E78.h"
#include "game/TUnk7F1F6E64.h"
#include "toshi/TRef.h"
#include "toshi/TMatrix44.h"
#include "toshi/TString8.h"
#include "toshi/TPString8.h"

class TUnk8019599CInner;
class TMatrix44;
class TVector4;
class TUnk7F059C10;

extern const TCHAR *lbl_800B818C[4];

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

    virtual void Unk7F082B5C(TFLOAT a_fDelta);                          // slot 11
    virtual void Unk7F084118(const TVector4 &a_rcPosition);             // slot 14
    virtual void Unk7F0836B8(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3);      // slot 32
    virtual void Unk7F084650(void *a_pUnk, TINT a_iId, TVector4 *a_pUnk2); // slot 33
    virtual void Unk7F0828CC(TUnk7F069E78 *a_pProperties);              // slot 34
    virtual void Unk7F084654();                                         // slot 35
    virtual void Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2);     // slot 43
    virtual TBOOL Unk7F08469C();                                        // slot 48
    virtual TINT Unk7F0846B4();                                         // slot 51
    virtual TINT Unk7F08470C();                                         // slot 56
    virtual void Unk7F084714(TINT a_iUnk);                                         // slot 58
    virtual TINT Unk7F08471C();                                         // slot 60

    // r4 goes to slot 14 (the position) and r5 to slot 66 (lha 0x70 and
    // 0x210 in the original), then r5 is copied to the 0x20 object.
    void Unk7F13B418(const TVector4 &a_rcPosition, const TVector4 &a_rcColour, const TCHAR *a_szName, TINT a_iLevel, TFLOAT a_f1, TINT a_iInfinite, TFLOAT a_f2, TFLOAT a_f3);
    TBOOL Unk7F13BE50();
    void Unk7F13BE88(TINT a_iLevel);
    void Unk7F13BECC();
    void Unk7F13BF70();
    static TINT Unk7F13C00C(const TCHAR *a_szName);

    // The four WATER_LEVEL_* strings of lbl_800B818C are read by no code in
    // this unit; they are the data of a removed inline member.
    static const TCHAR *UnkStripped(TINT a_iLevel) TSTRIPPED;

    TFLOAT m_fUnk110;                  // 0x110
    TFLOAT m_fUnk114;                  // 0x114: current water height
    TFLOAT m_fUnk118;                  // 0x118: level of the current state
    TINT m_iUnk11C;                    // 0x11C: enabled
    TINT m_iUnk120;                    // 0x120: water level
    TINT m_iUnk124;                    // 0x124: 0 falling, 1 rising, 2 stopped
    TFLOAT m_fUnk128;                  // 0x128: UV scroll speed
    TUINT8 m_aUnk12C[4];               // 0x12C
    TVector4 m_vUnk130;                // 0x130: the full position
    TINT m_iUnk140;                    // 0x140: hit counter
    TFLOAT m_fUnk144;                  // 0x144: hit counter's limit
    TINT m_iUnk148;                    // 0x148: InfiniteWater
    TFLOAT m_fUnk14C;                  // 0x14C: water height
    TFLOAT m_fUnk150;                  // 0x150: full height
    TINT m_iUnk154;                    // 0x154: hit counter's period
    TFLOAT m_fUnk158;                  // 0x158: rise/fall speed per level
    TINT m_iUnk15C;                    // 0x15C: toggle
    TINT m_iUnk160;                    // 0x160: frozen
    TUnk7F1F6E64 m_oUnk164;             // 0x164
    TRef<AModelInstance> m_aRef178[3];  // 0x178
    TUnk7F1F6E64 m_aUnk184[3];          // 0x184
}; // 0x1C0

#endif
