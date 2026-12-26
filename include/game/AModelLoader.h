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
class TTextureResourceHAL;
class TShader;
class AT2TextureNode;
class ATextureLibraryManager;
class TTRB;
class TFile;
class TModel;
struct TModelLOD;

// The "Header" symbol of a model's TRB: its levels of detail.
struct AModelFileHeader {
    TUINT32 m_uiNumMeshes;   // 0x0: the meshes that are skinned (or all of them)
    TUINT32 m_uiNumMeshes2;  // 0x4: the meshes added to the count
    TUINT8 m_aUnk08[2];      // 0x8
    TUINT16 m_uiType;        // 0xA: 0 skin, 2 world, 7 effect
    TUINT8 m_aUnk0C[4];      // 0xC: garbage in the files (addresses of the program that made them)
    TSphere m_oSphere;       // 0x10
};

struct AModelTRBHeader {
    TUINT32 m_uiNumLODs;     // 0x0
    TFLOAT m_fRenderDistance; // 0x4
    AModelFileHeader *m_pLODs; // 0x8
};

// The "Materials" symbol: a header of four words and then the material
// table that is copied to g_aMaterialTable.
struct AMaterialTableHeader {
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
    struct AMaterialNode : public T2DList<AMaterialNode>::Node {
        AMaterialNode() TSTRIPPED;
        ~AMaterialNode() TSTRIPPED;

        TMaterial *m_pMaterial;              // 0x8
        TCHAR m_szName[0x40];                // 0xC
        TINT m_iUseCount;                    // 0x4C
        AT2TextureNode *m_aRefs[5];            // 0x50..0x60
        TCHAR m_szName2[0x20];               // 0x64

        void AddUse() { m_iUseCount++; }
        TINT ReleaseUse() { return --m_iUseCount; }
    };

    // The 0xC-byte record that points back at a MaterialNode.
    struct AMaterialNodeRef : public T2DList<AMaterialNodeRef>::Node {
        // Empty, but it gives DeleteAll's delete its null test.
        ~AMaterialNodeRef() {}

        AMaterialNode *m_pMaterial; // 0x8
    };

    AModelLoader();
    virtual ~AModelLoader();

    static TMutex *ms_pMutex; // held while a model loads
    static AMaterialTableHeader ms_oTableHeader; // of the material table of the file being loaded

    // The two callbacks TModel installs (OpenToshi's names): plain function
    // pointers (g_pfnMaterialCallback, g_pfnTextureCallback), so they are static members.
    static void AModelLoaderLoadTRBCallback2(void *a_pFile, void *a_pModel, void *a_pUser);
    static TBOOL AModelLoaderLoadTRBCallback(TTRB *a_pTRB, TModel *a_pModel);
    TBOOL LoadFromFile(TFile *a_pFile, TModel *a_pModel, void *a_pUser);
    static void Unk7F060958(TFile *a_pFile, TModel *a_pModel, TModelLOD *a_pLOD, AModelFileHeader *a_pInfo, void *a_pUser);
    static void CreateMaterials();
    static void CreateSkinMaterial();
    static void DestroyTextures();
    TBOOL LoadFromTRB(TTRB *a_pTRB, TModel *a_pModel);
    // The meshes of one level of detail: a skin, a world and an effect
    // version (their model type is 0, 2 and 7).
    static void LoadSkinMeshes(TTRB *a_pTRB, TModel *a_pModel, TINT a_iLOD, TModelLOD *a_pLOD, AModelFileHeader *a_pInfo);
    static void LoadWorldMeshes(TTRB *a_pTRB, TModel *a_pModel, TINT a_iLOD, TModelLOD *a_pLOD, AModelFileHeader *a_pInfo);
    static void LoadFXMeshes(TTRB *a_pTRB, TModel *a_pModel, TINT a_iLOD, TModelLOD *a_pLOD, AModelFileHeader *a_pInfo);

    // GetMaterial is OpenToshi's name; the outer function also asks for the
    // two named texture variants.
    static TMaterial *GetMaterialWithVariants(TShader *a_pShader, const TCHAR *a_szName, TMaterial **a_ppOut);
    static TMaterial *GetMaterial(TShader *a_pShader, const TCHAR *a_szName, const TCHAR *a_szSuffix, TINT a_iType);

    // OpenToshi's name: called by the meshes' OnDestroy.
    static void DestroyMaterial(TMaterial *a_pMaterial);
    static TTextureResourceHAL *Unk7F060948();
    static TTextureResourceHAL *Unk7F060950();
};

inline AModelLoader::AMaterialNode::AMaterialNode()
    : m_pMaterial(TNULL), m_iUseCount(0)
{
    m_aRefs[0] = TNULL;
    m_aRefs[1] = TNULL;
    m_aRefs[2] = TNULL;
    m_aRefs[3] = TNULL;
    m_aRefs[4] = TNULL;
}

inline AModelLoader::AMaterialNode::~AMaterialNode() {}

// The 4-byte .sbss object before the material lists (AModelInstance
// reads and sets it as a flag). Its constructor emits nothing, but it
// places the object with the constructed statics (before the lists).
struct TUnk7F05EDC4 {
    TUnk7F05EDC4() {}
    TINT m_iUnk0;
};

#endif
