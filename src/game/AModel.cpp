// Unit 0x7F05ABDC-0x7F05B9B0: AModel.
#include <new>
#include "toshi/TTextureFactory.h"
#include "game/AApplication.h"
#include "game/ANTEntityManager.h"
#include "game/ASkyDome.h"
#include "game/AStaticMeshManager.h"
#include "game/ACamera.h"
#include "game/AFXMaterial.h"
#include "game/AFXMesh.h"
#include "game/AFXShaderHAL.h"
#include "game/ANTWorldMaterial.h"
#include "game/ASkinMaterial.h"
#include "game/ASkinMaterialHAL.h"
#include "game/AWorldMaterial.h"
#include "toshi/TModel.h"
#include "toshi/TSkeleton.h"
#include "game/ASkinRenderData.h"
#include "game/TModelSceneObjectView.h"
#include "game/AModel.h"
#include "toshi/TManagedModel.h"
#include "toshi/TDebug.h"
#include "toshi/TComparator.h"
#include "toshi/T2DList.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TStringManager.h"
#include "game/ACameraCollisionEdge.h"
#include "toshi/TModelSceneObject.h"
#include "toshi/TQuaternion.h"
#include "toshi/TVector2.h"
#include "game/ASysMesh.h"
#include "game/ALoadingScreenState.h"
#include "game/ASysMaterial.h"
#include "game/TUnk7F311134.h"
#include "toshi/TMath.h"
#include "toshi/TResource.h"
#include "toshi/TShader.h"
#include "toshi/TTRB.h"
#include "game/ASSeqController.h"
#include "game/ATerrainInterface.h"
#include "game/AProjectileManager.h"
#include "game/AFXShader.h"
#include "game/ASkinShader.h"
#include "game/AStaticInstanceShader.h"
#include "game/ASysShader.h"
#include "game/AWorldShader.h"
#include "game/ALetterBoxHudElement.h"
#include "game/AMultiViewportManager.h"
#include "game/AModelManager.h"
#include "game/T2GUIElement.h"
#include "game/AKeyFrameLibraryManager.h"
#include "game/AModelLoader.h"
#include "game/ASkinShaderHAL.h"
#include "game/ASpriteShaderHAL.h"
#include "game/ASysShaderHAL.h"
#include "game/AWorldShaderHAL.h"
#include "game/AModelInstance.h"
#include "game/AStaticMesh.h"
#include "game/ALightingData.h"
#include "toshi/TCameraObject.h"
#include "toshi/TPlane.h"
#include "toshi/TViewport.h"
#include "toshi/TRenderContext.h"
#include "toshi/TOrderTable.h"
#include "toshi/TRenderInterface.h"
#include "toshi/TVector4.h"
#include "game/ALevelArea.h"

// The game's running number for these models.
extern TINT g_iNextModelNumber __asm__("g_iNextModelNumber");

void Unk7F2BA138(TRenderInterface *a_pRenderer) __asm__("Unk7F2BA138__18TRenderGCInterface");

extern TINT lbl_8019587C __asm__("lbl_8019587C");

extern const TFLOAT lbl_8004F358 __asm__("lbl_8004F358");

extern const TFLOAT lbl_8004F35C __asm__("lbl_8004F35C");

TModelSceneObject *TManagedModel_CreateSceneObject(TManagedModel *a_pModel, const TCHAR *a_szName) __asm__("CreateSceneObject__13TManagedModel");
// The name is passed as a TString8 (the original keeps the temporary's
// address in a register for its destructor).
inline TModelSceneObject *TManagedModel_CreateSceneObject(TManagedModel *a_pModel, const TString8 &a_rName)
{
    return TManagedModel_CreateSceneObject(a_pModel, a_rName.m_pBuffer);
}

// The vtable-less base of the reference vector (0x14 + 0x14 is its vptr).
AModel::AModel(TINT a_iFromFile, const TString8 &a_rPath, const TString8 &a_rName)
    : m_iNumber(g_iNextModelNumber), m_pModel(TNULL), m_oName(a_rName, TNULL), m_oRefs(&g_oGlobalAllocator, 0x20, 0x20)
{
    m_vUnk2C = TVector3::VEC_ZERO;
    m_vUnk38 = TVector3::VEC_ZERO;
    m_pCollision = TNULL;
    m_iUsed = 0;
    m_iFromFile = a_iFromFile;
    m_iUnk50 = a_iFromFile;
    if (a_iFromFile == 0) {
        m_pModel = LoadModel(a_rPath);
    } else {
        TString8 oShort((T2Allocator *)TNULL);
        GetShortName(a_rPath, oShort);
        m_pModel = new TManagedModel;
    }
    g_iNextModelNumber++;
    if (a_iFromFile == 0)
        CreateCollision();
}

// Another constructor: the name is the path and the model comes from
// AModel::LoadModel.
AModel::AModel(TFile *a_pFile, const TString8 &a_rPath)
    : m_iNumber(g_iNextModelNumber), m_pModel(TNULL), m_oName(a_rPath, TNULL), m_oRefs(&g_oGlobalAllocator, 0x20, 0x20)
{
    m_vUnk2C = TVector3::VEC_ZERO;
    m_vUnk38 = TVector3::VEC_ZERO;
    m_pCollision = TNULL;
    m_iUsed = 0;
    m_iFromFile = 0;
    m_iUnk50 = 0;
    m_pModel = LoadModel(a_pFile, a_rPath);
    g_iNextModelNumber++;
    CreateCollision();
}

// The destructor: deletes the collision entity, frees the instances and
// the model.
AModel::~AModel()
{
    if (m_pCollision != TNULL)
        delete m_pCollision;
    TRenderInterface::ms_pSingleton->FlushDyingResources();
    Unk7F2BA138(TRenderInterface::ms_pSingleton);
    if (m_pModel)
        delete m_pModel;
}

// Lets go of the collision entity (and makes it again if it was asked for).
void AModel::UpdateCollision()
{
    if (m_iFromFile != 0) {
        m_iFromFile = 0;
        CreateCollision();
    }
}

// Makes the 0x94-byte collision set if the model has any collision data.
TBOOL AModel::CreateCollision()
{
    if (*(TINT *)((TUINT8 *)*(TINT **)m_pModel + 0xD0) > 0) {
        m_pCollision = new ACollisionModelSet;
        m_pCollision->Create(*(TModel **)m_pModel);
    }
    return TFALSE;
}

// Loads the model for a path (the one with a number).
TManagedModel *AModel::LoadModel(TFile *a_pFile, const TString8 &a_rPath)
{
    TString8 oShort((T2Allocator *)TNULL);
    GetShortName(a_rPath, oShort);
    TManagedModel *pModel = new TManagedModel;
    if (pModel != TNULL)
        pModel->Create2(a_pFile);
    return pModel;
}

// Loads the model for a path (a lower-case name ending in ".trb").
// Stand-in for a stripped function: the original has an unreferenced 1.0f
// before LoadModel's ".trb".
static TSTRIPPED void AModel_Stripped01(TFLOAT *a_pOut) { a_pOut[0] = 1.0f; }

TManagedModel *AModel::LoadModel(const TString8 &a_rPath)
{
    TString8 oShort((T2Allocator *)TNULL);
    GetShortName(a_rPath, oShort);
    TManagedModel *pModel = new TManagedModel;
    if (pModel != TNULL) {
        TString8 oFile(a_rPath, TNULL);
        oFile.MakeLower();
        if (oFile.Find(".trb", 0) < 0)
            oFile.Concat(".trb", -1);
        pModel->Create(oFile.m_pBuffer);
    }
    return pModel;
}

// Makes a model instance of the model and keeps a reference to it.
TRef<AModelInstance> AModel::CreateInstance()
{
    TManagedModel *pModel = m_pModel;
    TModelSceneObject *pScene = TManagedModel_CreateSceneObject(pModel, MakeInstanceName(m_oName));
    TRef<AModelInstance> oRef(new AModelInstance(this, (TModelSceneObjectView *)pScene, 0));
    m_oRefs.PushBack(oRef);
    TFLOAT fFar = ARenderer::ms_pSingleton->m_fFogEnd;
    pScene->SetFadeDistances(fFar * 0.7f, fFar * 0.8f);
    pScene->EnableDistanceCulling();
    return oRef;
}

// Takes one instance out of the list of references.
void AModel::RemoveInstance(AModelInstance *a_pInstance)
{
    RefVector::Iterator itEnd = m_oRefs.End();
    for (RefVector::Iterator it = m_oRefs.Begin(); it != itEnd; ++it) {
        if (TComparator<AModelInstance *>::IsEqual(it.Value(), a_pInstance)) {
            m_oRefs.At(it.Index()) = m_oRefs.Back();
            m_oRefs.PopBack();
            return;
        }
    }
}

// Makes the model's short name from a path: the part after the last slash,
// up to the first underscore, at most 8 characters.
void AModel::GetShortName(const TString8 &a_rPath, TString8 &a_rOut)
{
    TINT iFound = 0;
    TString8 oPath(a_rPath, TNULL);
    if (oPath.Length() > 8) {
        TINT iSlash;
        do {
            iSlash = iFound;
            iFound = oPath.Find('\\', iSlash + 1);
        } while (iFound >= 0);
        iFound = iSlash;
        do {
            iSlash = iFound;
            iFound = oPath.Find('/', iSlash + 1);
        } while (iFound >= 0);
        if (iSlash < 0 || iSlash >= oPath.Length() - 1)
            iSlash = 0;
        TINT iFirst = iSlash + 1;
        TINT iEnd = oPath.Find('_', iFirst);
        if (iEnd < 0)
            iEnd = oPath.Length() - 1;
        TINT iCount = iEnd - iFirst;
        if (iCount <= 0) {
            iCount = 8;
            iFirst = 0;
        } else if (iCount > 8) {
            iCount = 8;
        }
        a_rOut.Copy(oPath.m_pBuffer + iFirst, iCount);
    } else {
        a_rOut = oPath;
    }
}

// A unique instance name: the short model name and a running number.
TString8 AModel::MakeInstanceName(const TString8 &a_rPath)
{
    TString8 oShort((T2Allocator *)TNULL);
    TString8 oName((T2Allocator *)TNULL);
    GetShortName(a_rPath, oShort);
    TINT iNumber = lbl_8019587C++;
    TString8 &rShort = oShort;
    oName.Format("%s%i", rShort.m_pBuffer, iNumber % 1000);
    return oName;
}

// Updates and draws every instance of the model.
void AModel::UpdateInstances(TFLOAT a_fDeltaTime)
{
    RefVector::Iterator itEnd = m_oRefs.End();
    for (RefVector::Iterator it = m_oRefs.Begin(); it != itEnd; ++it) {
        (*it)->GetSceneObject()->Update(a_fDeltaTime);
        (*it)->UpdateStateBlend(a_fDeltaTime);
    }
}

void AModel::RenderInstances()
{
    RefVector::Iterator itEnd = m_oRefs.End();
    for (RefVector::Iterator it = m_oRefs.Begin(); it != itEnd; ++it)
        ((TModelSceneObject *)it.Value()->m_pSceneObject)->RenderIfVisible();
}
