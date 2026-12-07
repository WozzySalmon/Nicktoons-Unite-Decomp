#ifndef GAME_TUNK7F06A114_H
#define GAME_TUNK7F06A114_H

#include "toshi/T2DynamicVector.h"
#include "toshi/PPropertyReader.h"
#include "toshi/T2GlobalAllocator.h"
#include "game/ASkinMaterialHAL.h"
#include "toshi/TString8.h"
#include "toshi/TTRB.h"
#include "toshi/TVector4.h"
#include "game/TUnk7F028174.h"
#include "game/TUnkSingletonBase.h"

class ATerrainInterface;
class TUnk7F05A510;
extern T2GlobalAllocator lbl_80197624;

// The camera data of a level (levelnfo.trb) and the loading world that
// reads it. The objects of this unit have no names in the Toshi decomps, so
// they are named after the functions that build or use them.

// The regions a region touches: a count, then the region numbers.
class TUnk7F06A114Neighbours {
public:
    TUnk7F06A114Neighbours() { m_iCount = 0; }

    void Add(const TINT &a_rIndex);

    TINT m_iCount;       // 0x0
    TINT m_aIndices[0x41]; // 0x4
};

// A camera of the level (0x30 bytes: the vtable pointer is at 0x2C). The
// destructors are out of line (fn_7F06D2B0 and, in the camera below,
// fn_7F06D2E4).
class TUnk7F06A114CameraBase {
public:
    virtual ~TUnk7F06A114CameraBase() {}

    TVector4 m_vTarget; // 0x00: the "target" property
    TVector4 m_vEye;    // 0x10: the "eye" property
    TFLOAT m_fFov;      // 0x20
    TINT m_iType;       // 0x24
    TINT m_iId;         // 0x28
};

// The camera with the one it hands over to (0x40 bytes).
class TUnk7F06A114Camera : public TUnk7F06A114CameraBase {
public:
    TUnk7F06A114Camera() { m_pChild = TNULL; }
    virtual ~TUnk7F06A114Camera();

    TUnk7F06A114CameraBase *m_pChild; // 0x30
    TUINT8 m_aUnk34[0xC];             // 0x34: the class is padded to 0x40
};

// One camera region of the level, an oriented box (0x160 bytes). The
// camera that views it is m_iCamera, -1 until the cameras are read.
class TUnk7F06A114Region {
public:
    TUnk7F06A114Region() : m_iCamera(-1) {}

    // TTRUE if the two boxes overlap (fn_7F06B7FC).
    TBOOL Unk7F06B7FC(const TUnk7F06A114Region &a_rOther) const __asm__("fn_7F06B7FC");
    // TTRUE if the point is inside the box.
    TBOOL Unk7F06BDA4(const TVector4 &a_rPoint) const;

    TINT m_iId;                           // 0x0
    TINT m_iCamera;                       // 0x4
    TUnk7F06A114Neighbours m_oNeighbours; // 0x8
    TVector4 m_vCenter;                   // 0x110
    TVector4 m_avAxes[3];                 // 0x120
    TFLOAT m_afExtents[3];                // 0x150
    TUINT8 m_aUnk15C[4];                  // 0x15C
};

// The four lists the world keeps while it loads (0x60 bytes). Its destructor
// is out of line (`_._17TUnk7F06A114Lists`, 0x7F06D118).
class TUnk7F06A114Lists {
public:
    TUnk7F06A114Lists()
        : m_oUnk00(&lbl_80197624, 0x40, 0x40), m_oUnk18(&lbl_80197624, 0x20, 0x20),
          m_oUnk30(&lbl_80197624, 4, 4), m_oUnk48(&lbl_80197624, 4, 4)
    {
    }
    ~TUnk7F06A114Lists();

    T2DynamicVector<TString8> m_oUnk00;     // 0x00
    T2DynamicVector<TString8> m_oUnk18;     // 0x18
    T2DynamicVector<TUnk7F05A510 *> m_oUnk30; // 0x30
    T2DynamicVector<TString8> m_oUnk48;     // 0x48
};

// The 0x50 bytes the loading screen hands to the world (its copy of the
// state's request).
struct TUnk7F06A114Params {
    TINT m_iUnk00;              // 0x00
    const TCHAR *m_szUnk04;     // 0x04: the level's directory ("%slevelnfo.trb")
    TINT m_iUnk08;              // 0x08
    TINT *m_piUnk0C;            // 0x0C
    TINT m_iUnk10;              // 0x10
    TINT m_iUnk14;              // 0x14
    TINT m_iUnk18;              // 0x18
    const TCHAR *m_szUnk1C;     // 0x1C: the AI network
    const TCHAR *m_szUnk20;     // 0x20: levelnfo
    const TCHAR *m_szUnk24;     // 0x24: entity manager's file
    TINT m_iUnk28;              // 0x28
    TINT m_iUnk2C;              // 0x2C
    TINT m_iUnk30;              // 0x30
    TINT m_iUnk34;              // 0x34
    TINT m_iUnk38;              // 0x38
    TINT m_iUnk3C;              // 0x3C
    TINT m_iUnk40;              // 0x40
    TINT m_iUnk44;              // 0x44
    TINT m_iUnk48;              // 0x48
    TINT m_iUnk4C;              // 0x4C
};

// One phase material slot (0x14 bytes): two texture objects and three
// textures.
struct TUnk7F06A114Phase {
    ASkinMaterialHAL *m_pMaterialA; // 0x00
    ASkinMaterialHAL *m_pMaterialB; // 0x04
    TUnk7F05A510 *m_pTexture08;     // 0x08
    TUnk7F05A510 *m_pTexture0C;     // 0x0C
    TUnk7F05A510 *m_pTexture10;     // 0x10
};

// The time a loading step took and the memory it used.
struct TUnk7F06A114Step {
    TFLOAT m_fTime; // 0x0
    TUINT m_uiMem;  // 0x4
};

// The world a level is loaded into (0x568 bytes, the object in lbl_80195918).
// Its loader runs one step per call (Unk7F06BFA4) and times each step.
class TUnk7F06A114 : public TUnkSingletonBaseD<TUnk7F06A114> {
public:
    TUnk7F06A114(const TUnk7F06A114Params *a_pParams, TINT a_iUnk);
    // fn_7F06A950 (not written yet).
    virtual ~TUnk7F06A114();
    // The per-frame update of the world's systems (fn_7F06ADE0).
    virtual void Unk7F06ADE0(TFLOAT a_fDeltaTime);

    // The region that holds the point, or -1 (fn_7F06BE74).
    TUINT Unk7F06BE74(const TVector4 &a_rPoint);
    // Lists the regions every region overlaps (fn_7F06BEF8).
    void Unk7F06BEF8();
    // Rebuilds the terrain from the names in the parameters (fn_7F06AE7C);
    // a_pNames is the second list, or TNULL.
    void Unk7F06AE7C(const TUnk7F06A114Params *a_pParams, T2DynamicVector<TString8> *a_pNames);
    // Prints the time of each loading step (fn_7F06C644).
    void Unk7F06C644();
    // Reads the cameras of levelnfo.trb's "cameras" block (fn_7F06B158).
    void Unk7F06B158(const PProperties *a_pCameras);
    // Makes the two phase materials of both slots (fn_7F06CAD4).
    void Unk7F06CAD4() __asm__("fn_7F06CAD4");
    // Reads the regions of levelnfo.trb's "regions" block (fn_7F06B528).
    void Unk7F06B528(const PProperties *a_pRegions);
    // Reads the cameras and regions of the level (fn_7F06AF1C).
    TBOOL Unk7F06AF1C(const TString8 &a_rcFileName);
    // Frees the phase materials and lets go of their textures (fn_7F06CC6C).
    void Unk7F06CC6C();
    // The phase material slot (fn_7F06CDA0).
    TUnk7F06A114Phase *Unk7F06CDA0(TINT a_iIndex);
    // The camera of an index: with a_iMode 1 the one it hands over to, if any
    // (fn_7F06CDB0).
    TUnk7F06A114CameraBase *Unk7F06CDB0(TINT a_iIndex, TINT a_iMode);

    ATerrainInterface *m_pTerrain;     // 0x4
    TUnk7F06A114Params m_oParams;      // 0x8
    void *m_pUnk58;                    // 0x58: the "Main" symbol of levelnfo.trb
    TTRB *m_pTRB;                      // 0x5C
    TUINT32 m_uiNumCameras;            // 0x60
    TUnk7F06A114Camera *m_pCameras;    // 0x64
    TUINT32 m_uiNumRegions;            // 0x68
    TUnk7F06A114Region *m_pRegions;    // 0x6C
    TUINT8 m_aUnk70[4];                // 0x70
    TUnk7F06A114Lists m_oLists;        // 0x74
    TINT m_iUnkD4;                     // 0xD4: the step the loader is at
    TUnk7F06A114Step m_aSteps[33];     // 0xD8: each step's time and memory
    TINT m_iUnk1E0;                    // 0x1E0
    TUnk7F06A114Phase m_aPhases[2];    // 0x1E4
    TINT m_iUnk20C;                    // 0x20C
    TINT m_iUnk210;                    // 0x210
    TINT m_iUnk214;                    // 0x214
    TUnk7F028174 m_oUnk218;            // 0x218 (its vptr is at 0x540)
    TUINT8 m_aUnk544[4];               // 0x544
    // 0x548: a guess. The game allocates the world with 0x568 bytes, so
    // some member needs 8-byte alignment; nothing in this unit uses 0x544
    // to 0x55F.
    TUINT64 m_uiUnk548;                // 0x548
    TUINT8 m_aUnk550[0x10];            // 0x550
    // 0x560: the vptr.

    static TUnk7F06A114 *ms_pSingleton __asm__("lbl_80195918");
};

#endif
