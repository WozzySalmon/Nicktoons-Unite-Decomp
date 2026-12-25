#ifndef GAME_ALEVELWORLD_H
#define GAME_ALEVELWORLD_H

#include "toshi/T2DynamicVector.h"
#include "toshi/T2Vector.h"
#include "toshi/PPropertyReader.h"
#include "toshi/T2GlobalAllocator.h"
#include "game/ASkinMaterialHAL.h"
#include "toshi/TString8.h"
#include "toshi/TTRB.h"
#include "toshi/TVector4.h"
#include "game/TUnk7F028174.h"
#include "game/TStaticSingleton.h"

class ATerrainInterface;
struct ALevelPackLoader;
class ATextureLibrary;
extern T2GlobalAllocator g_oGlobalAllocator;

// The camera data of a level (levelnfo.trb) and the loading world that
// reads it. The objects of this unit have no names in the Toshi decomps, so
// they are named after the functions that build or use them.

// The four lists the world keeps while it loads (0x60 bytes). Its implicit
// destructor is out of line (0x7F06D118).
class ALevelPackLists {
public:
    ALevelPackLists()
        : m_oModels(&g_oGlobalAllocator, 0x40, 0x40), m_oKeyLibraries(&g_oGlobalAllocator, 0x20, 0x20),
          m_oTextureLibraries(&g_oGlobalAllocator, 4, 4), m_oTerrainSections(&g_oGlobalAllocator, 4, 4)
    {
    }

    T2DynamicVector<TString8> m_oModels;     // 0x00
    T2DynamicVector<TString8> m_oKeyLibraries;     // 0x18
    T2DynamicVector<ATextureLibrary *> m_oTextureLibraries; // 0x30
    T2DynamicVector<TString8> m_oTerrainSections;     // 0x48
};

// A camera of the level (0x30 bytes: the vtable pointer is at 0x2C). The
// destructors are out of line (fn_7F06D2B0 and, in the camera below,
// fn_7F06D2E4).
class ALevelCameraBase {
public:
    virtual ~ALevelCameraBase() {}

    TVector4 m_vTarget; // 0x00: the "target" property
    TVector4 m_vEye;    // 0x10: the "eye" property
    TFLOAT m_fFov;      // 0x20
    TINT m_iType;       // 0x24
    TINT m_iId;         // 0x28
};

// The camera with the one it hands over to (0x40 bytes).
class ALevelCamera : public ALevelCameraBase {
public:
    ALevelCamera() { m_pChild = TNULL; }
    virtual ~ALevelCamera();

    ALevelCameraBase *m_pChild; // 0x30
    TUINT8 m_aUnk34[0xC];             // 0x34: the class is padded to 0x40
};

// One camera region of the level, an oriented box (0x160 bytes). The
// camera that views it is m_iCamera, -1 until the cameras are read.
class ACameraRegion {
public:
    ACameraRegion() : m_iCamera(-1) {}

    // TTRUE if the two boxes overlap (ACameraRegion::Overlaps).
    TBOOL Overlaps(const ACameraRegion &a_rOther) const;
    // TTRUE if the point is inside the box.
    TBOOL ContainsPoint(const TVector4 &a_rPoint) const;

    TINT m_iId;                           // 0x0
    TINT m_iCamera;                       // 0x4
    T2Vector<TINT, 0x41> m_oNeighbours;   // 0x8: the regions it touches
    TVector4 m_vCenter;                   // 0x110
    TVector4 m_avAxes[3];                 // 0x120
    TFLOAT m_afExtents[3];                // 0x150
    TUINT8 m_aUnk15C[4];                  // 0x15C
};

// The 0x50 bytes the loading screen hands to the world (its copy of the
// state's request).
struct ALevelLoadParams {
    TINT m_iWeather;              // 0x00: passed to AWeatherManager::SetWeather
    const TCHAR *m_szDirectory;     // 0x04: the level's directory ("%slevelnfo.trb")
    const TCHAR *m_szTextures;     // 0x08: a texture file
    const TCHAR **m_apszPacks;  // 0x0C: the four files of the NTA steps
    TINT m_iUnk10;              // 0x10
    TINT m_iTerrainNames;              // 0x14
    TINT m_iNumTerrainNames;              // 0x18
    const TCHAR *m_szNetwork;     // 0x1C: the AI network
    const TCHAR *m_szLevelInfo;     // 0x20: levelnfo
    const TCHAR *m_szEntities;     // 0x24: entity manager's file
    const TCHAR *m_szParticles;     // 0x28: the particles file
    const TCHAR *m_szLoadingScreen;     // 0x2C
    const TCHAR **m_apszCommonSounds;  // 0x30: the common sounds
    TINT m_iNumCommonSounds;              // 0x34: their count
    const TCHAR **m_apszLevelSounds;  // 0x38: the level's sounds
    TINT m_iNumLevelSounds;              // 0x3C: their count
    const TCHAR *m_szSequences;     // 0x40: the ASSeqController file
    const TCHAR *m_szLightingFile;     // 0x44
    const TINT *m_piProjectileCounts;      // 0x48: AProjectileManager's counts
    TINT m_iUnk4C;              // 0x4C
};

// The loading steps, in order: the names PrintLoadingTimes prints.
enum {
    LOADINGSTATE_Collision,
    LOADINGSTATE_NTARead1a,
    LOADINGSTATE_NTARead1b,
    LOADINGSTATE_NTARead1c,
    LOADINGSTATE_NTARead1d,
    LOADINGSTATE_NTARead1e,
    LOADINGSTATE_NTARead1f,
    LOADINGSTATE_NTARead1g,
    LOADINGSTATE_NTARead1h,
    LOADINGSTATE_NTARead1i,
    LOADINGSTATE_NTARead2,
    LOADINGSTATE_NTARead3a,
    LOADINGSTATE_NTARead3b,
    LOADINGSTATE_NTARead3c,
    LOADINGSTATE_NTARead3d,
    LOADINGSTATE_NTARead3e,
    LOADINGSTATE_NTARead3f,
    LOADINGSTATE_NTARead3g,
    LOADINGSTATE_NTARead3h,
    LOADINGSTATE_NTARead3i,
    LOADINGSTATE_LoadPhaseMats,
    LOADINGSTATE_LoadWorld,
    LOADINGSTATE_LoadCameras,
    LOADINGSTATE_Particles,
    LOADINGSTATE_CommonSound,
    LOADINGSTATE_LevelSound,
    LOADINGSTATE_EntityManager,
    LOADINGSTATE_PathFinding,
    LOADINGSTATE_Projectile,
    LOADINGSTATE_EnemyFactory,
    LOADINGSTATE_CreateEntities,
    LOADINGSTATE_SS,
    LOADINGSTATE_Misc,
};

// One phase material slot (0x14 bytes): two texture objects and three
// textures.
struct APhaseMaterialSlot {
    ASkinMaterialHAL *m_pMaterialA; // 0x00
    ASkinMaterialHAL *m_pMaterialB; // 0x04
    ATextureLibrary *m_pTexture08;     // 0x08
    ATextureLibrary *m_pTexture0C;     // 0x0C
    ATextureLibrary *m_pTexture10;     // 0x10
};

// The time a loading step took and the memory it used.
struct ALoadStepStats {
    TFLOAT m_fTime; // 0x0
    TUINT m_uiMem;  // 0x4
};

// The world a level is loaded into (0x568 bytes, the object in g_pLevelWorld).
// Its loader runs one step per call (UpdateLoading) and times each step.
class ALevelWorld : public TStaticSingletonCleared<ALevelWorld> {
public:
    ALevelWorld(const ALevelLoadParams *a_pParams, TINT a_iUnk);
    virtual ~ALevelWorld();
    // The per-frame update of the world's systems (fn_7F06ADE0).
    virtual void Update(TFLOAT a_fDeltaTime);

    // Runs the next loading step and times it; TTRUE once all are done.
    TBOOL UpdateLoading(TFLOAT a_fDeltaTime);
    // Finds the four players (making any that is missing) and sets up their
    // HUD. It doesn't use the world.
    void CreatePlayers();

    // The region that holds the point, or -1 (fn_7F06BE74).
    TUINT FindRegion(const TVector4 &a_rPoint);
    // Lists the regions every region overlaps (fn_7F06BEF8).
    void FindNeighbours();
    // Rebuilds the terrain from the names in the parameters (fn_7F06AE7C);
    // a_pNames is the second list, or TNULL.
    void RebuildTerrain(const ALevelLoadParams *a_pParams, T2DynamicVector<TString8> *a_pNames);
    // Prints the time of each loading step (fn_7F06C644).
    void PrintLoadingTimes();
    // Reads the cameras of levelnfo.trb's "cameras" block (fn_7F06B158).
    void LoadCameras(const PProperties *a_pCameras);
    // Makes the two phase materials of both slots (fn_7F06CAD4).
    void CreatePhaseMaterials();
    // Reads the regions of levelnfo.trb's "regions" block (fn_7F06B528).
    void LoadRegions(const PProperties *a_pRegions);
    // Reads the cameras and regions of the level (fn_7F06AF1C).
    TBOOL LoadLevelInfo(const TString8 &a_rcFileName);
    // Frees the phase materials and lets go of their textures (fn_7F06CC6C).
    void DestroyPhaseMaterials();
    // The phase material slot (fn_7F06CDA0).
    APhaseMaterialSlot *GetPhase(TINT a_iIndex);
    // The camera of an index: with a_iMode 1 the one it hands over to, if any
    // (fn_7F06CDB0).
    ALevelCameraBase *GetCamera(TINT a_iIndex, TINT a_iMode);

    ATerrainInterface *m_pTerrain;     // 0x4
    ALevelLoadParams m_oParams;      // 0x8
    void *m_pLevelInfo;                    // 0x58: the "Main" symbol of levelnfo.trb
    TTRB *m_pTRB;                      // 0x5C
    TUINT32 m_uiNumCameras;            // 0x60
    ALevelCamera *m_pCameras;    // 0x64
    TUINT32 m_uiNumRegions;            // 0x68
    ACameraRegion *m_pRegions;    // 0x6C
    TUINT8 m_aUnk70[4];                // 0x70
    ALevelPackLists m_oLists;        // 0x74
    TINT m_iLoadingStep;                     // 0xD4: the step the loader is at
    ALoadStepStats m_aSteps[33];     // 0xD8: each step's time and memory
    TINT m_iCreatesPlayers;                    // 0x1E0
    APhaseMaterialSlot m_aPhases[2];    // 0x1E4
    TINT m_iPhaseTextures;                    // 0x20C
    TINT m_iLevelTextures;                    // 0x210
    ALevelPackLoader *m_pLoader;          // 0x214: the NTA file being read
    TUnk7F028174 m_oUnk218;            // 0x218 (its vptr is at 0x540)
    TUINT8 m_aUnk544[4];               // 0x544
    // 0x548: a guess. The game allocates the world with 0x568 bytes, so
    // some member needs 8-byte alignment; nothing in this unit uses 0x544
    // to 0x55F.
    TUINT64 m_uiUnk548;                // 0x548
    TUINT8 m_aUnk550[0x10];            // 0x550
    // 0x560: the vptr.

    static ALevelWorld *ms_pSingleton __asm__("g_pLevelWorld");
};

#endif
