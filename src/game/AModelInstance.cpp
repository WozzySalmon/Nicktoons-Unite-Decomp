// Unit 0x7F05B9B0-0x7F05DBBC: AModelInstance (with the static initialiser).
#include <new>
#include "toshi/TRenderName.h"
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
#include "game/ArcCosine.h"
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

// Finds the slot with a key (or TNULL).
// The model an instance draws.
static inline TModel *ModelOf(AModelInstance *a_pInstance)
{
    return ((TModelSceneObject *)a_pInstance->m_pSceneObject)->m_pModelInstance->m_pModel;
}

// The signed distance of a point from a plane (as a vector: normal, then
// distance).
static inline TFLOAT PlaneDistance(const TVector4 &a_rPlane, const TVector4 &a_rPoint)
{
    return a_rPlane.x * a_rPoint.x + a_rPlane.y * a_rPoint.y + a_rPlane.z * a_rPoint.z - a_rPlane.w;
}

extern const TFLOAT g_fTwoPi __asm__("g_fTwoPi");

void RenderModelCallback(TModelInstance *a_pInstance, ASkinRenderData *a_pObject);

// The custom render callback the model instance sets on its TModelInstance:
// which of the two render functions takes it depends on a flag of the model.
void RenderModelCallback(TModelInstance *a_pInstance, ASkinRenderData *a_pObject)
{
    TBOOL bFlag = TTRUE;
    if (!(a_pObject->m_pModel->m_iFlags & 8))
        bFlag = TFALSE;
    if (bFlag)
        RenderSkinInTwoPasses(a_pInstance, a_pObject);
    else
        RenderWithSkin(a_pInstance, a_pObject);
}

extern TINT g_iModelMatricesReady __asm__("g_iModelMatricesReady");

extern TMatrix44 g_mRotatedTransform __asm__("g_mRotatedTransform");

extern TMatrix44 g_mModelToWorld __asm__("g_mModelToWorld");

extern TMatrix44 g_mWorldToModel __asm__("g_mWorldToModel");

// Builds a matrix that looks along a direction (LookAlong).
void LookAlong(TMatrix44 *a_pOut, const TVector4 *a_pDir);

// The model's translation (the member in the header has no argument: three
// callers leave r4 alone, so this is the same function with its argument).
void GetModelPosition(AModelInstance *a_pThis, TVector4 &a_rOut);

// The unit's static vectors and matrices: their constructors are the
// unit's static initialiser (fn_7F05DA2C, called by fn_7F05DB90).
TVector4 lbl_8010DA80(0.0f, -1.0f, 0.0f, 1.0f);

TVector4 lbl_8010DA90(0.0f, -1.0f, 0.0f, 1.0f);

TVector4 lbl_8010DAA0(0.0f, 0.0f, 1.0f, 1.0f);

TMatrix44 lbl_8010DAB0(0.0f, 1.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);

TMatrix44 g_mModelToWorld(-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);

TMatrix44 g_mWorldToModel(-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);

// Sets the two words at 0x98 from the entry the manager at g_pLevelWorld gives.
class ALevelWorldView {
public:
    TINT *GetPhase(TINT a_iIndex) __asm__("GetPhase__11ALevelWorldi");
    static ALevelWorldView *ms_pSingleton __asm__("g_pLevelWorld");
};

// The same plus the texture stages and alphas, and an opacity (the header's
// member has no argument: its callers leave f1 alone).
void SetUpOpacity(AModelInstance *a_pThis, TFLOAT a_fOpacity);

// Hands the model's transform to the next function (fn_7F05D254 is empty).
void Unk7F05D254(AModelInstance *a_pThis, TMatrix44 &a_rMatrix) __asm__("fn_7F05D254");

void UpdateBillboardMatrix(AModelInstance *a_pThis);

// Builds the matrix with the given up vector that looks along a direction
// (the direction is made square to the up vector first). OpenToshi's
// LookAtDirection does the same (TMatrix44::LookAtDirection).
void LookAlongWithUp(TMatrix44 *a_pOut, const TVector4 *a_pUp, const TVector4 *a_pDir);

// Stand-in for the constants of a function stripped from the retail build
// (the original has them just before the constructor's).
static TSTRIPPED void AModelInstance_StrippedUnitA(TFLOAT *a_pValues)
{
    a_pValues[0] = 1.0f;
    a_pValues[1] = 0.0f;
}

// The model instance's constructor: the defaults of its transform state and
// the hook it leaves in the transform object.
AModelInstance::AModelInstance(AModel *a_pModel, TModelSceneObjectView *a_pTransform, TINT a_iUnk)
    : m_pSceneObject(a_pTransform), m_oEmitter8(this), m_iFlags(0), m_pModel(a_pModel),
      m_vScale(1.0f, 1.0f, 1.0f, 1.0f), m_fTurn(0.0f), m_vFacing(0.0f, 0.0f, 0.0f, 0.0f),
      m_vHitColour(0.0f, 0.0f, 0.0f, 1.0f), m_vAmbientColour(0.0f, 0.0f, 0.0f, 1.0f),
      m_vSunDirection(0.0f, 0.0f, 0.0f, 1.0f), m_vSunColour(0.0f, 0.0f, 0.0f, 1.0f)
{
    m_aiStages[0] = 0;
    m_aiStages[1] = 0;
    m_aiStages[2] = 0;
    m_aiStages[3] = 0;
    m_aiStages[4] = 0;
    m_aiStages[5] = 0;
    m_fLightBlend = 1.0f;
    m_iFlags |= 1;
    m_fLightBlendSpeed = 0.0f;
    SetVisible(a_iUnk);
    m_pvScale = &m_vScale;
    m_pUnk94 = this;
    TModelInstance *pInstance = m_pSceneObject->m_pModelInstance;
    pInstance->m_fnCustomRenderCb = (TModelInstance::t_CustomRenderCB)RenderModelCallback;
    pInstance->m_pCustomRenderCbUserData = &m_pvScale;
}

// The destructor: deletes the transform object. TRefCounted's destructor
// then sets the count to -1, after the emitter's.
AModelInstance::~AModelInstance()
{
    ((TModelSceneObject *)m_pSceneObject)->Delete();
    m_pSceneObject = TNULL;
}

// The transform object's skeleton data, two and three pointers deep.
TSkeletonView *AModelInstance::GetSkeleton()
{
    return *(TSkeletonView **)(*(TINT *)(*(TINT *)((TUINT8 *)m_pSceneObject + 4) + 4) + 8);
}

TSkeletonInstance *AModelInstance::GetSkeletonInstance()
{
    return (TSkeletonInstance *)*(TINT *)(*(TINT *)((TUINT8 *)m_pSceneObject + 4) + 4);
}

TString8 *AModelInstance::GetModelName()
{
    return &m_pModel->m_oName;
}

// Sets the model's transform from a matrix: the matrix turned by a
// constant one, with the translation kept.
void AModelInstance::SetMatrix(const TMatrix44 &a_rcTransform)
{
    if (g_iModelMatricesReady == 0)
        g_iModelMatricesReady = 1;
    g_mRotatedTransform = a_rcTransform * g_mModelToWorld;
    g_mRotatedTransform.GetTranslation() = a_rcTransform.GetTranslation();
    ((TTransformObject *)((TUINT8 *)m_pSceneObject + 0x10))->SetMatrix(g_mRotatedTransform);
}

// Places the model at a position looking along a direction.
void AModelInstance::SetPositionAndDirection(const TVector4 &a_rVec, const TVector4 &a_rDir)
{
    TMatrix44 mTransform;
    LookAlong(&mTransform, &a_rDir);
    mTransform.GetTranslation() = a_rVec;
    SetMatrix(mTransform);
}

// Writes the model's world matrix (the transform turned by a constant
// matrix, translation kept).
void AModelInstance::GetMatrix(TMatrix44 &a_rMatrix)
{
    ((TTransformObject *)((TUINT8 *)m_pSceneObject + 0x10))->GetLocalMatrixImp(a_rMatrix);
    TVector4 vTranslation = a_rMatrix.GetTranslation();
    a_rMatrix.Multiply(g_mWorldToModel);
    a_rMatrix.GetTranslation() = vTranslation;
}

// Moves the model, keeping its direction.
void AModelInstance::SetPosition(const TVector4 &a_rVec)
{
    TMatrix44 mTransform;
    GetMatrix(mTransform);
    mTransform.GetTranslation() = a_rVec;
    SetMatrix(mTransform);
}

void GetModelPosition(AModelInstance *a_pThis, TVector4 &a_rOut)
{
    TMatrix44 mTransform;
    a_pThis->GetMatrix(mTransform);
    a_rOut = mTransform.GetTranslation();
}

// Looks the model along a direction from where it is.
void AModelInstance::SetDirection(const TVector4 &a_rVec)
{
    TVector4 vPosition;
    ::GetModelPosition(this, vPosition);
    SetPositionAndDirection(vPosition, a_rVec);
}

// The model's second matrix row (its direction).
void AModelInstance::GetUpAxis(TVector4 &a_rOut)
{
    TMatrix44 mTransform;
    GetMatrix(mTransform);
    a_rOut = mTransform.AsBasisVector4(BASISVECTOR_UP);
}

// Shows or hides the model and tells the listeners (events 2 and 3).
void AModelInstance::SetVisible(TINT a_iUnk)
{
    if (a_iUnk == 1 && (m_iFlags & 1) == 0) {
        TModelSceneObject *pObject = (TModelSceneObject *)m_pSceneObject;
        pObject->m_eFlags |= 1;
        TINT iEvent = 2;
        m_oEmitter8.Throw(&iEvent);
    } else if (a_iUnk == 0 && (m_iFlags & 1)) {
        TModelSceneObject *pObject = (TModelSceneObject *)m_pSceneObject;
        pObject->m_eFlags &= ~1;
        TINT iEvent = 3;
        m_oEmitter8.Throw(&iEvent);
    }
    if (a_iUnk == 1)
        m_iFlags |= 1;
    else
        m_iFlags &= ~1U;
}

// Sets bit 1 of the flags and tells the listeners (event 1 or 0).
void AModelInstance::SetCulled(TINT a_iUnk)
{
    if (a_iUnk == 1 && ((m_iFlags >> 1) & 1) == 0) {
        TINT iEvent = 0;
        m_oEmitter8.Throw(&iEvent);
    } else if (a_iUnk == 0) {
        // The bit is kept and compared with 1: the original stores the
        // extracted bit as the event (`extrwi.`, then `stw` of it).
        TBOOL bVisible = (m_iFlags >> 1) & 1;
        if (bVisible == TTRUE) {
            TINT iEvent = 1;
            m_oEmitter8.Throw(&iEvent);
        }
    }
    // Each arm reads and writes the byte itself (the original reloads it
    // in both; only the store is shared).
    if (a_iUnk == 1)
        m_iFlags |= 2;
    else
        m_iFlags = (TUINT8)m_iFlags & 0xFD;
}

// Looks a bone up by name in the skeleton.
TINT AModelInstance::FindBone(const TString8 &a_rName)
{
    TUINT8 *pTransform = (TUINT8 *)m_pSceneObject;
    TUINT8 *pSecond = *(TUINT8 **)(pTransform + 4);
    TSkeleton *pSkeleton = *(TSkeleton **)(*(TUINT8 **)(pSecond + 4) + 8);
    return pSkeleton->GetBoneID(a_rName, a_rName.Length());
}

TINT AModelInstance::GetBone(const TString8 &a_rName)
{
    TINT iBone = FindBone(a_rName);
    if (iBone == -1)
        (*(TSkeleton **)(*(TUINT8 **)(*(TUINT8 **)((TUINT8 *)m_pSceneObject + 4) + 4) + 8))->DecompressKeys(0);
    return iBone;
}

// A bone's transform with the model's scale applied to its translation.
void AModelInstance::GetBoneLocalMatrix(TINT a_iBone, TMatrix44 &a_rMatrix)
{
    ((TModelSceneObject *)m_pSceneObject)->m_pModelInstance->m_pSkeletonInstance->GetBoneTransformCurrent(a_iBone, a_rMatrix);
    a_rMatrix.GetTranslation().Multiply(m_vScale);
}

// The bone's transform in the world: the model's own matrix times the
// bone's.
void AModelInstance::GetBoneMatrix(TINT a_iBone, TMatrix44 &a_rMatrix)
{
    TMatrix44 mBone;
    ((TModelSceneObject *)m_pSceneObject)->m_pModelInstance->m_pSkeletonInstance->GetBoneTransformCurrent(a_iBone, mBone);
    mBone.GetTranslation().Multiply(m_vScale);
    ((TTransformObject *)((TUINT8 *)m_pSceneObject + 0x10))->GetLocalMatrixImp(a_rMatrix);
    a_rMatrix.Multiply(mBone);
}

// Stand-in for the constants of a function stripped from the retail build.
static TSTRIPPED TFLOAT AModelInstance_StrippedOne() { return 1.0f; }

// Builds a matrix that looks along a direction, with the up axis +Y (the
// first row is up x direction).
void LookAlong(TMatrix44 *a_pOut, const TVector4 *a_pDir)
{
    TVector3 vDir = *(const TVector3 *)a_pDir;
    TVector4 &rRight = a_pOut->AsBasisVector4(BASISVECTOR_RIGHT);
    TVector4 &rUp = a_pOut->AsBasisVector4(BASISVECTOR_UP);
    TVector4 &rForward = a_pOut->AsBasisVector4(BASISVECTOR_FORWARD);
    rUp.AsVector3() = TVector3::VEC_POSY;
    rForward.AsVector3() = vDir;
    a_pOut->GetTranslation() = TVector4::VEC_ZERO;
    rRight.AsVector3().CrossProduct(TVector3::VEC_POSY, vDir);
    rRight.w = 0.0f;
    rUp.w = 0.0f;
    rForward.w = 0.0f;
}

void LookAlongWithUp(TMatrix44 *a_pOut, const TVector4 *a_pUp, const TVector4 *a_pDir)
{
    TFLOAT fDot = a_pUp->DotProduct3(*a_pDir);
    // One expression: the original keeps the product's temporary at 0x18,
    // which the right vector takes after it.
    TVector4 vForward = *a_pDir - *a_pUp * fDot;
    vForward.Normalise();
    TVector4 vRight;
    vRight.CrossProduct(vForward, *a_pUp);
    vRight.Normalise();
    TVector4 vDown = *a_pUp;
    vDown.Negate3(vDown);
    a_pOut->Identity();
    a_pOut->AsBasisVector3(BASISVECTOR_RIGHT) = (const TVector3 &)vRight;
    a_pOut->AsBasisVector3(BASISVECTOR_UP) = (const TVector3 &)vDown;
    a_pOut->AsBasisVector3(BASISVECTOR_FORWARD) = (const TVector3 &)vForward;
}

void AModelInstance::SetOpacity(TFLOAT a_fUnk)
{
    TUINT8 *pObject = (TUINT8 *)m_pSceneObject;
    *(TFLOAT *)(pObject + 0x88) = a_fUnk;
    *(TUINT32 *)(pObject + 0x70) |= 4;
}

TFLOAT AModelInstance::GetOpacity()
{
    return *(TFLOAT *)((TUINT8 *)m_pSceneObject + 0x88);
}

TINT AModelInstance::HasFXMaterial()
{
    TMaterial *pMaterial = ModelOf(this)->m_LODs[0].ppMeshes[0]->m_pMaterial;
    return pMaterial->IsA(&AFXMaterial::ms_oClass);
}

// The model behind an instance (instance -> scene object -> model instance
// -> model).
TBOOL AModelInstance::HasSkinMaterial()
{
    TMaterial *pMaterial = ModelOf(this)->m_LODs[0].ppMeshes[0]->m_pMaterial;
    return pMaterial->IsA(&ASkinMaterial::ms_oClass);
}

// Sets the blend mode of every material of the model (0 for the lit ones
// and the FX ones).
void AModelInstance::SetBlendModeOpaque()
{
    TModel *pModel = ModelOf(this);
    for (TINT iLOD = 0; iLOD < pModel->m_iNumLODs; iLOD++) {
        TModelLOD *pLOD = &pModel->m_LODs[iLOD];
        for (TINT iMesh = 0; iMesh < pLOD->iNumMeshes; iMesh++) {
            TMaterial *pMaterial = pLOD->ppMeshes[iMesh]->m_pMaterial;
            if (pMaterial->IsA(&ASkinMaterial::ms_oClass) ||
                pMaterial->IsA(&AWorldMaterial::ms_oClass) ||
                pMaterial->IsA(&ANTWorldMaterial::ms_oClass)) {
                ((AWorldMaterial *)pMaterial)->SetBlendMode(0);
            } else if (pMaterial->IsA(&AFXMaterial::ms_oClass)) {
                ((AFXMaterial *)pMaterial)->SetBlendMode(0);
            }
        }
    }
}

void AModelInstance::SetBlendModeAlpha()
{
    TModel *pModel = ModelOf(this);
    for (TINT iLOD = 0; iLOD < pModel->m_iNumLODs; iLOD++) {
        TModelLOD *pLOD = &pModel->m_LODs[iLOD];
        for (TINT iMesh = 0; iMesh < pLOD->iNumMeshes; iMesh++) {
            TMaterial *pMaterial = pLOD->ppMeshes[iMesh]->m_pMaterial;
            if (pMaterial->IsA(&ASkinMaterial::ms_oClass))
                ((ASkinMaterial *)pMaterial)->SetBlendMode(1);
            else if (pMaterial->IsA(&AWorldMaterial::ms_oClass))
                ((AWorldMaterial *)pMaterial)->SetBlendMode(2);
            else if (pMaterial->IsA(&ANTWorldMaterial::ms_oClass))
                ((ANTWorldMaterial *)pMaterial)->SetBlendMode(1);
            else if (pMaterial->IsA(&AFXMaterial::ms_oClass))
                ((AFXMaterial *)pMaterial)->SetBlendMode(1);
        }
    }
}

// Sets every material to blend mode 2 if the model's are FX ones.
void AModelInstance::SetFXBlendMode2()
{
    if (HasFXMaterial() == 1) {
        TModel *pModel = ModelOf(this);
        for (TINT iLOD = 0; iLOD < pModel->m_iNumLODs; iLOD++) {
            TModelLOD *pLOD = &pModel->m_LODs[iLOD];
            for (TINT iMesh = 0; iMesh < pLOD->iNumMeshes; iMesh++)
                ((AFXMaterial *)pLOD->ppMeshes[iMesh]->m_pMaterial)->SetBlendMode(2);
        }
    } else {
        SetBlendModeAlpha();
    }
}

// Calls SetUVMode(1) on every FX mesh's materials (CA5C) or (0) (CB24).
void AModelInstance::SetUVMode1()
{
    if (HasFXMaterial() == 1) {
        TModel *pModel = ModelOf(this);
        for (TINT iLOD = 0; iLOD < pModel->m_iNumLODs; iLOD++) {
            TModelLOD *pLOD = &pModel->m_LODs[iLOD];
            for (TINT iMesh = 0; iMesh < pLOD->iNumMeshes; iMesh++) {
                AFXMesh *pMesh = (AFXMesh *)pLOD->ppMeshes[iMesh];
                for (TINT i = 0; i < 3; i++) {
                    AFXMaterialHAL *pMaterial = (AFXMaterialHAL *)pMesh->m_apMaterials[i];
                    if (pMaterial)
                        pMaterial->SetUVMode(1);
                }
            }
        }
    }
}

void AModelInstance::SetUVMode0()
{
    if (HasFXMaterial() == 1) {
        TModel *pModel = ModelOf(this);
        for (TINT iLOD = 0; iLOD < pModel->m_iNumLODs; iLOD++) {
            TModelLOD *pLOD = &pModel->m_LODs[iLOD];
            for (TINT iMesh = 0; iMesh < pLOD->iNumMeshes; iMesh++) {
                AFXMesh *pMesh = (AFXMesh *)pLOD->ppMeshes[iMesh];
                for (TINT i = 0; i < 3; i++) {
                    AFXMaterialHAL *pMaterial = (AFXMaterialHAL *)pMesh->m_apMaterials[i];
                    if (pMaterial)
                        pMaterial->SetUVMode(0);
                }
            }
        }
    }
}

// Blend modes by class: skin 5, world 4, NT world 3, FX 4.
void AModelInstance::SetBlendModeByClass()
{
    TModel *pModel = ModelOf(this);
    for (TINT iLOD = 0; iLOD < pModel->m_iNumLODs; iLOD++) {
        TModelLOD *pLOD = &pModel->m_LODs[iLOD];
        for (TINT iMesh = 0; iMesh < pLOD->iNumMeshes; iMesh++) {
            TMaterial *pMaterial = pLOD->ppMeshes[iMesh]->m_pMaterial;
            if (pMaterial->IsA(&ASkinMaterial::ms_oClass))
                ((ASkinMaterial *)pMaterial)->SetBlendMode(5);
            else if (pMaterial->IsA(&AWorldMaterial::ms_oClass))
                ((AWorldMaterial *)pMaterial)->SetBlendMode(4);
            else if (pMaterial->IsA(&ANTWorldMaterial::ms_oClass))
                ((ANTWorldMaterial *)pMaterial)->SetBlendMode(3);
            else if (pMaterial->IsA(&AFXMaterial::ms_oClass))
                ((AFXMaterial *)pMaterial)->SetBlendMode(4);
        }
    }
}

// Stores a value in every FX material (the other classes' checks do nothing).
void AModelInstance::SetFXMaterialFlag(TINT a_iUnk)
{
    TModel *pModel = ModelOf(this);
    for (TINT iLOD = 0; iLOD < pModel->m_iNumLODs; iLOD++) {
        TModelLOD *pLOD = &pModel->m_LODs[iLOD];
        for (TINT iMesh = 0; iMesh < pLOD->iNumMeshes; iMesh++) {
            TMaterial *pMaterial = pLOD->ppMeshes[iMesh]->m_pMaterial;
            if (pMaterial->IsA(&AFXMaterial::ms_oClass)) {
                ((AFXMaterial *)pMaterial)->m_iFXFlag = a_iUnk;
            } else if (!pMaterial->IsA(&ASkinMaterial::ms_oClass)) {
                if (!pMaterial->IsA(&AWorldMaterial::ms_oClass))
                    pMaterial->IsA(&ANTWorldMaterial::ms_oClass);
            }
        }
    }
}

// Calls SetUVWrap / SetUVOffset on the FX materials of the meshes.
void AModelInstance::SetUVWrap(TINT a_iUnk1, TINT a_iUnk2)
{
    TModel *pModel = ModelOf(this);
    for (TINT iLOD = 0; iLOD < pModel->m_iNumLODs; iLOD++) {
        TModelLOD *pLOD = &pModel->m_LODs[iLOD];
        for (TINT iMesh = 0; iMesh < pLOD->iNumMeshes; iMesh++) {
            TMesh *pMesh = pLOD->ppMeshes[iMesh];
            if (pMesh->IsA(&AFXMesh::ms_oClass)) {
                AFXMaterialHAL *pMaterial = (AFXMaterialHAL *)((AFXMesh *)pMesh)->m_apMaterials[a_iUnk2];
                if (pMaterial)
                    pMaterial->SetUVWrap(a_iUnk1, 1);
            }
        }
    }
}

void AModelInstance::SetFXMeshValues(TFLOAT a_fUnk1, TINT a_iUnk1, TFLOAT a_fUnk2, TINT a_iUnk2)
{
    TModel *pModel = ModelOf(this);
    for (TINT iLOD = 0; iLOD < pModel->m_iNumLODs; iLOD++) {
        TModelLOD *pLOD = &pModel->m_LODs[iLOD];
        for (TINT iMesh = 0; iMesh < pLOD->iNumMeshes; iMesh++) {
            TMesh *pMesh = pLOD->ppMeshes[iMesh];
            if (pMesh->IsA(&AFXMesh::ms_oClass)) {
                AFXMaterialHAL *pMaterial = (AFXMaterialHAL *)((AFXMesh *)pMesh)->m_apMaterials[a_iUnk2];
                if (pMaterial)
                    pMaterial->SetUVOffset(a_fUnk1, a_iUnk1, a_fUnk2);
            }
        }
    }
}

// Sets (D0AC) or clears (D180) the flag at 0x60 of every skin material's
// HAL copy, and bit 6 of the model's flags.
void AModelInstance::Unk7F05D0AC()
{
    m_iFlags |= 0x40;
    TModel *pModel = ModelOf(this);
    for (TINT iLOD = 0; iLOD < pModel->m_iNumLODs; iLOD++) {
        TModelLOD *pLOD = &pModel->m_LODs[iLOD];
        for (TINT iMesh = 0; iMesh < pLOD->iNumMeshes; iMesh++) {
            TMaterial *pMaterial = pLOD->ppMeshes[iMesh]->m_pMaterial;
            if (pMaterial->IsA(&ASkinMaterialHAL::ms_oClass))
                ((ASkinMaterialHAL *)pMaterial)->m_iMultiTexture = 0;
        }
    }
}

void AModelInstance::Unk7F05D180()
{
    m_iFlags &= 0xBF;
    TModel *pModel = ModelOf(this);
    for (TINT iLOD = 0; iLOD < pModel->m_iNumLODs; iLOD++) {
        TModelLOD *pLOD = &pModel->m_LODs[iLOD];
        for (TINT iMesh = 0; iMesh < pLOD->iNumMeshes; iMesh++) {
            TMaterial *pMaterial = pLOD->ppMeshes[iMesh]->m_pMaterial;
            if (pMaterial->IsA(&ASkinMaterialHAL::ms_oClass))
                ((ASkinMaterialHAL *)pMaterial)->m_iMultiTexture = 1;
        }
    }
}

void Unk7F05D254(AModelInstance *, TMatrix44 &) {}

void UpdateBillboardMatrix(AModelInstance *a_pThis)
{
    TMatrix44 mTransform;
    a_pThis->GetMatrix(mTransform);
    Unk7F05D254(a_pThis, mTransform);
}

// Scales every LOD's bounding radius (once per mesh, as the original does).
void AModelInstance::ScaleBoundingRadius(TFLOAT a_fScale)
{
    TModel *pModel = ModelOf(this);
    for (TINT iLOD = 0; iLOD < pModel->m_iNumLODs; iLOD++) {
        TModelLOD *pLOD = &pModel->m_LODs[iLOD];
        for (TINT iMesh = 0; iMesh < pLOD->iNumMeshes; iMesh++)
            pLOD->m_BoundingSphere.m_fRadius *= a_fScale;
    }
}

// Sets every LOD's bounding sphere centre and, if it is larger, its radius.
void AModelInstance::SetBoundingSphere(const TVector4 &a_rVec)
{
    TModel *pModel = ModelOf(this);
    for (TINT iLOD = 0; iLOD < pModel->m_iNumLODs; iLOD++) {
        TModelLOD *pLOD = &pModel->m_LODs[iLOD];
        for (TINT iMesh = 0; iMesh < pLOD->iNumMeshes; iMesh++) {
            pLOD->m_BoundingSphere.m_Origin = a_rVec.AsVector3();
            if (pLOD->m_BoundingSphere.m_fRadius < a_rVec.w)
                pLOD->m_BoundingSphere.m_fRadius = a_rVec.w;
        }
    }
}

// Sets flag 8 on every material.
// Sets material flag 8 on every mesh of every LOD (inlined by both
// SetMaterialFlag8 and SetUpOpacity).
static inline void SetMeshMaterialFlag8(TModel *a_pModel)
{
    for (TINT iLOD = 0; iLOD < a_pModel->m_iNumLODs; iLOD++) {
        TModelLOD *pLOD = &a_pModel->m_LODs[iLOD];
        for (TINT iMesh = 0; iMesh < pLOD->iNumMeshes; iMesh++)
            pLOD->ppMeshes[iMesh]->m_pMaterial->SetFlags(8, 1);
    }
}

void AModelInstance::SetMaterialFlag8()
{
    SetMeshMaterialFlag8(ModelOf(this));
}

void SetUpOpacity(AModelInstance *a_pThis, TFLOAT a_fOpacity)
{
    SetMeshMaterialFlag8(ModelOf(a_pThis));
    ((TModelSceneObject *)a_pThis->m_pSceneObject)->SetTextureStages(0, -1, -1, -1);
    ((TModelSceneObject *)a_pThis->m_pSceneObject)->SetTextureAlphas(0x80, 0, 0, 0);
    TUINT8 *pBytes = (TUINT8 *)a_pThis->m_pSceneObject;
    *(TFLOAT *)(pBytes + 0x88) = a_fOpacity;
    *(TUINT32 *)(pBytes + 0x70) |= 4;
}

// Stores an opacity on the scene object and flags it (the same as
// AModelInstance::SetOpacity, a second copy).
void AModelInstance::SetObjectOpacity(TFLOAT a_fUnk)
{
    TUINT8 *pObject = (TUINT8 *)m_pSceneObject;
    *(TFLOAT *)(pObject + 0x88) = a_fUnk;
    *(TUINT32 *)(pObject + 0x70) |= 4;
}

// Keeps the angle at 0x30 in [0, 2 pi] after adding a turn.
void AModelInstance::AddTurn(TFLOAT a_fUnk)
{
    m_fTurn += a_fUnk;
    if (g_fTwoPi < m_fTurn) {
        do {
            m_fTurn -= g_fTwoPi;
        } while (g_fTwoPi < m_fTurn);
    }
    TFLOAT fAngle = m_fTurn;
    if (fAngle < 0.0f) {
        do {
            fAngle += g_fTwoPi;
            m_fTurn = fAngle;
        } while (fAngle < 0.0f);
    }
}

void AModelInstance::SetBillboardUp(const TVector4 &a_rVec)
{
    m_vFacing = a_rVec;
}

// Turns the model to face the camera: its up vector at 0x40 is kept unless
// it is (nearly) along the view direction.
void AModelInstance::FaceCamera()
{
    ACamera *pCamera = (ACamera *)ACameraManager::ms_pSingleton->GetCurrentCamera();
    TVector4 vCamera = pCamera->m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_TRANSLATION);
    TVector4 vDirection = vCamera;
    TVector4 vPosition;
    ::GetModelPosition(this, vPosition);
    vDirection.x -= vPosition.x;
    vDirection.y -= vPosition.y;
    vDirection.z -= vPosition.z;
    vDirection.Normalise();
    TMatrix44 mTurn = TMatrix44::IDENTITY;
    // The camera-up case is written twice; GCC merges the copies, but the
    // first one's 1.0f comes before 0.99f in the pool.
    if (m_vFacing.MagnitudeSq() < 0.01f) {
        ACamera *pCamera2 = (ACamera *)ACameraManager::ms_pSingleton->GetCurrentCamera();
        TVector4 vForward = pCamera2->m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_UP);
        vForward.x = -vForward.x;
        vForward.y = -vForward.y;
        vForward.z = -vForward.z;
        vForward.w = 1.0f;
        mTurn.LookAtDirection(vDirection, vForward);
    } else if (__builtin_fabsf(TVector4::DotProduct3(m_vFacing, vDirection)) > 0.99f) {
        ACamera *pCamera2 = (ACamera *)ACameraManager::ms_pSingleton->GetCurrentCamera();
        TVector4 vForward = pCamera2->m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_UP);
        vForward.x = -vForward.x;
        vForward.y = -vForward.y;
        vForward.z = -vForward.z;
        vForward.w = 1.0f;
        mTurn.LookAtDirection(vDirection, vForward);
    } else {
        mTurn.LookAtDirection(m_vFacing, vDirection);
        TVector4 &rRight = mTurn.AsBasisVector4(BASISVECTOR_RIGHT);
        rRight.Negate3(rRight);
        TVector4 &rUp = mTurn.AsBasisVector4(BASISVECTOR_UP);
        rUp.x = -rUp.x;
        rUp.y = -rUp.y;
        rUp.z = -rUp.z;
    }
    if (m_fTurn != 0.0f)
        mTurn.RotateZ2(m_fTurn);
    ::GetModelPosition(this, mTurn.GetTranslation());
    SetMatrix(mTurn);
}

void AModelInstance::SetPhase0()
{
    TINT *pEntry = ALevelWorldView::ms_pSingleton->GetPhase(0);
    m_aiStages[0] = pEntry[0];
    m_aiStages[1] = pEntry[1];
}

void AModelInstance::SetPhase1()
{
    TINT *pEntry = ALevelWorldView::ms_pSingleton->GetPhase(1);
    m_aiStages[0] = pEntry[0];
    m_aiStages[1] = pEntry[1];
}

// Turns the model to face the camera.
void AModelInstance::UpdateBillboard()
{
    if (m_iFlags & 0x10)
        FaceCamera();
    if (m_iFlags & 0x20)
        ::UpdateBillboardMatrix(this);
}

// Moves the blend of the state at 0xA8 towards the one at 0xAC.
void AModelInstance::UpdateStateBlend(TFLOAT a_fDeltaTime)
{
    TINT iTarget = m_aiStages[5];
    if (m_aiStages[4] != iTarget) {
        TFLOAT fBlend = m_fLightBlendSpeed * a_fDeltaTime + m_fLightBlend;
        m_fLightBlend = fBlend;
        if (fBlend >= 1.0f) {
            m_fLightBlend = 1.0f;
            m_aiStages[4] = iTarget;
            m_fLightBlendSpeed = 0.0f;
        }
    }
}

// Registers a callback and its argument.
void AModelInstance::SetCallback(void (*a_pCallback)(void *), void *a_pArg)
{
    if (a_pCallback != TNULL)
        MarkModelUsed();
    m_aiStages[2] = (TINT)a_pCallback;
    m_aiStages[3] = (TINT)a_pArg;
}

void AModelInstance::RunCallback()
{
    void (*pCallback)(void *) = (void (*)(void *))m_aiStages[2];
    if (pCallback != TNULL)
        pCallback((void *)m_aiStages[3]);
}

// Starts a blend to a state over a time (m_aiUnk98[4] is the current state).
void AModelInstance::BlendToState(TINT a_iState, TFLOAT a_fTime)
{
    if (a_fTime > 0.0f && a_iState != m_aiStages[4]) {
        m_fLightBlend = 0.0f;
        m_aiStages[5] = a_iState;
        m_fLightBlendSpeed = 1.0f / a_fTime;
        return;
    }
    m_aiStages[4] = a_iState;
    m_aiStages[5] = a_iState;
    m_fLightBlend = 1.0f;
    m_fLightBlendSpeed = 0.0f;
}

// Sets the model cache's 0x48 flag.
void AModelInstance::MarkModelUsed()
{
    m_pModel->m_iUsed = 1;
}
