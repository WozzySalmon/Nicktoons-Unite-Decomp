#ifndef GAME_AMODELLOADER_H
#define GAME_AMODELLOADER_H

#include "toshi/Defines.h"
#include "toshi/TSphere.h"
#include "toshi/TObject.h"
#include "toshi/TSingleton.h"
#include "toshi/T2DList.h"
#include "toshi/TString8.h"
#include "toshi/TRef.h"
#include "toshi/TRefCounted.h"

class TMaterial;
class ASpriteTexture;
class TShader;
class TUnk7F05A510;
class TUnk7F05A498;
class TTRB;
class TFile;
class TModel;
struct TModelLOD;

// The "Header" symbol of a model's TRB: its levels of detail.
struct TUnk7F0605D0Lod {
    TUINT32 m_uiNumMeshes;   // 0x0: the meshes that are skinned (or all of them)
    TUINT32 m_uiNumMeshes2;  // 0x4: the meshes added to the count
    TUINT8 m_aUnk08[2];      // 0x8
    TUINT16 m_uiType;        // 0xA: 0 skin, 2 world, 7 effect
    TUINT8 m_aUnk0C[4];      // 0xC
    TSphere m_oSphere;       // 0x10
};

struct TUnk7F0605D0Header {
    TUINT32 m_uiNumLODs;     // 0x0
    TFLOAT m_fUnk04;         // 0x4
    TUnk7F0605D0Lod *m_pLODs; // 0x8
};

// The "Materials" symbol: a header of four words and then the material
// table that is copied to lbl_8010DBA0.
struct TUnk7F0605D0Materials {
    TUINT32 m_uiUnk00;       // 0x0
    TUINT32 m_uiUnk04;       // 0x4
    TINT m_iNumEntries;      // 0x8
    TUINT32 m_uiSize;        // 0xC
};

// The model loader (OpenToshi's and OpenBarnyard's AModelLoader): the
// TModel TRB/TMD callbacks, the shader-prefixed materials the meshes ask
// for, and their use-counted records. The code is in src/game/AModelLoader.cpp.
class AModelLoader : public TObject, public TSingleton<AModelLoader> {
    TDECLARE_CLASS();

public:
    // OpenBarnyard's MaterialNode: a 0x84-byte material record.
    struct TUnk7F05EBC4 : public T2DList<TUnk7F05EBC4>::Node {
        TUnk7F05EBC4() TSTRIPPED;
        ~TUnk7F05EBC4() TSTRIPPED;

        TMaterial *m_pMaterial;              // 0x8
        TCHAR m_szName[0x40];                // 0xC
        TINT m_iUseCount;                    // 0x4C
        TUnk7F05A510 *m_aRefs[5];            // 0x50..0x60
        TCHAR m_szName2[0x20];               // 0x64

        void AddUse() { m_iUseCount++; }
        TINT ReleaseUse() { return --m_iUseCount; }
    };

    // The 0xC-byte record that points back at a MaterialNode.
    struct TUnk7F05EBF0 : public T2DList<TUnk7F05EBF0>::Node {
        // Empty, but it gives DeleteAll's delete its null test.
        ~TUnk7F05EBF0() {}

        TUnk7F05EBC4 *m_pMaterial; // 0x8
    };

    AModelLoader();
    virtual ~AModelLoader();

    // The two callbacks TModel installs (OpenToshi's names): plain function
    // pointers (lbl_801960D4, lbl_801960D8), so they are static members.
    static void AModelLoaderLoadTRBCallback2(void *a_pFile, void *a_pModel, void *a_pUser);
    static TBOOL AModelLoaderLoadTRBCallback(void *a_pTRB, void *a_pModel);
    TBOOL LoadFromFile(TFile *a_pFile, TModel *a_pModel, void *a_pUser) __asm__("fn_7F060420");
    static void Unk7F060958(TFile *a_pFile, TModel *a_pModel, TModelLOD *a_pLOD, TUnk7F0605D0Lod *a_pInfo, void *a_pUser);
    static void CreateMaterials();
    static void CreateSkinMaterial();
    static void DestroyTextures();
    TBOOL LoadFromTRB(TTRB *a_pTRB, TModel *a_pModel) __asm__("fn_7F0605D0");
    // The meshes of one level of detail: a skin, a world and an effect
    // version (their model type is 0, 2 and 7).
    static void LoadSkinMeshes(TTRB *a_pTRB, TModel *a_pModel, TINT a_iLOD, TModelLOD *a_pLOD, TUnk7F0605D0Lod *a_pInfo) __asm__("fn_7F06095C");
    static void LoadWorldMeshes(TTRB *a_pTRB, TModel *a_pModel, TINT a_iLOD, TModelLOD *a_pLOD, TUnk7F0605D0Lod *a_pInfo) __asm__("fn_7F060AB4");
    static void LoadFXMeshes(TTRB *a_pTRB, TModel *a_pModel, TINT a_iLOD, TModelLOD *a_pLOD, TUnk7F0605D0Lod *a_pInfo) __asm__("fn_7F060754");

    // GetMaterial is OpenToshi's name; the outer function also asks for the
    // two named texture variants, so it keeps its address name.
    static TMaterial *GetMaterialWithVariants(TShader *a_pShader, const TCHAR *a_szName, TMaterial **a_ppOut);
    static TMaterial *GetMaterial(TShader *a_pShader, const TCHAR *a_szName, const TCHAR *a_szSuffix, TINT a_iType);

    // OpenToshi's name: called by the meshes' OnDestroy.
    static void DestroyMaterial(TMaterial *a_pMaterial);
    static ASpriteTexture *Unk7F060948();
    static ASpriteTexture *Unk7F060950();
};

inline AModelLoader::TUnk7F05EBC4::TUnk7F05EBC4()
    : m_pMaterial(TNULL), m_iUseCount(0)
{
    m_aRefs[0] = TNULL;
    m_aRefs[1] = TNULL;
    m_aRefs[2] = TNULL;
    m_aRefs[3] = TNULL;
    m_aRefs[4] = TNULL;
}

inline AModelLoader::TUnk7F05EBC4::~TUnk7F05EBC4() {}

// The 4-byte .sbss object before the material lists (AModelInstance
// reads and sets it as a flag). Its constructor emits nothing, but it
// places the object with the constructed statics (before the lists).
struct TUnk7F05EDC4 {
    TUnk7F05EDC4() {}
    TINT m_iUnk0;
};

#endif
