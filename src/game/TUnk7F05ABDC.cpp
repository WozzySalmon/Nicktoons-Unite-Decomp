// Unit 0x7F05ABDC-0x7F05B9F8: TUnk7F05ABDC.
#include <new>
#include "toshi/TTextureFactory.h"
#include "game/AApplication.h"
#include "game/ANTEntityManager.h"
#include "game/TUnk7F057970.h"
#include "game/TUnk80195870.h"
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
#include "game/TUnk7F054400.h"
#include "game/TUnk7F2A7624.h"
#include "game/TUnk7F05ABDC.h"
#include "toshi/TManagedModel.h"
#include "toshi/TDebug.h"
#include "toshi/T2DList.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TStringManager.h"
#include "game/ACameraCollisionEdge.h"
#include "toshi/Unk7F2A40E0.h"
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
#include "game/TUnk80195C20.h"
#include "game/AFXShader.h"
#include "game/ASkinShader.h"
#include "game/AStaticInstanceShader.h"
#include "game/ASysShader.h"
#include "game/AWorldShader.h"
#include "game/ALetterBoxHudElement.h"
#include "game/AMultiViewportManager.h"
#include "game/TUnk7F05EF50.h"
#include "game/TUnkGUIElement.h"
#include "game/AKeyFrameLibraryManager.h"
#include "game/AModelLoader.h"
#include "game/ASkinShaderHAL.h"
#include "game/ASpriteShaderHAL.h"
#include "game/ASysShaderHAL.h"
#include "game/AWorldShaderHAL.h"
#include "game/AModelInstance.h"
#include "game/TUnk7F059C10.h"
#include "game/TUnk80195864.h"
#include "toshi/TCameraObject.h"
#include "toshi/TPlane.h"
#include "toshi/TViewport.h"
#include "toshi/TRenderContext.h"
#include "toshi/TOrderTable.h"
#include "toshi/TRenderInterface.h"
#include "toshi/TVector4.h"
#include "game/TUnk7F1ACA78.h"

// The game's running number for these models.
extern TINT lbl_80195878 __asm__("lbl_80195878");

void Unk7F2BA138(TRenderInterface *a_pRenderer) __asm__("Unk7F2BA138__18TRenderGCInterface");

extern TINT lbl_8019587C __asm__("lbl_8019587C");

extern const TFLOAT lbl_8004F358 __asm__("lbl_8004F358");

extern const TFLOAT lbl_8004F35C __asm__("lbl_8004F35C");

TUnk7F2A40E0 *Unk7F2A498C(TManagedModel *a_pModel, const TCHAR *a_szName) __asm__("CreateSceneObject__13TManagedModel");
// The name is passed as a TString8 (the original keeps the temporary's
// address in a register for its destructor).
inline TUnk7F2A40E0 *Unk7F2A498C(TManagedModel *a_pModel, const TString8 &a_rName)
{
    return Unk7F2A498C(a_pModel, a_rName.m_pBuffer);
}

void Unk7F05B9B0(TModelInstance *a_pInstance, TUnk7F054400 *a_pObject) __asm__("fn_7F05B9B0");

// The vtable-less base of the reference vector (0x14 + 0x14 is its vptr).
TUnk7F05ABDC::TUnk7F05ABDC(TINT a_iFromFile, const TString8 &a_rPath, const TString8 &a_rName)
    : m_iUnk00(lbl_80195878), m_pModel(TNULL), m_oName(a_rName, TNULL), m_oRefs(&lbl_80197624, 0x20, 0x20)
{
    m_vUnk2C = TVector3::VEC_ZERO;
    m_vUnk38 = TVector3::VEC_ZERO;
    m_pCollision = TNULL;
    m_iUnk48 = 0;
    m_iUnk4C = a_iFromFile;
    m_iUnk50 = a_iFromFile;
    if (a_iFromFile == 0) {
        m_pModel = Unk7F05B034(a_rPath);
    } else {
        TString8 oShort((T2Allocator *)TNULL);
        Unk7F05B3CC(a_rPath, oShort);
        m_pModel = new TManagedModel;
    }
    lbl_80195878++;
    if (a_iFromFile == 0)
        Unk7F05AF44();
}

// Another constructor: the name is the path and the model comes from
// fn_7F05AFAC.
TUnk7F05ABDC::TUnk7F05ABDC(TFile *a_pFile, const TString8 &a_rPath)
    : m_iUnk00(lbl_80195878), m_pModel(TNULL), m_oName(a_rPath, TNULL), m_oRefs(&lbl_80197624, 0x20, 0x20)
{
    m_vUnk2C = TVector3::VEC_ZERO;
    m_vUnk38 = TVector3::VEC_ZERO;
    m_pCollision = TNULL;
    m_iUnk48 = 0;
    m_iUnk4C = 0;
    m_iUnk50 = 0;
    m_pModel = Unk7F05AFAC(a_pFile, a_rPath);
    lbl_80195878++;
    Unk7F05AF44();
}

// The destructor: deletes the collision entity, frees the instances and
// the model.
TUnk7F05ABDC::~TUnk7F05ABDC()
{
    if (m_pCollision != TNULL)
        delete m_pCollision;
    TRenderInterface::ms_pSingleton->FlushDyingResources();
    Unk7F2BA138(TRenderInterface::ms_pSingleton);
    if (m_pModel)
        delete m_pModel;
}

// Lets go of the collision entity (and makes it again if it was asked for).
void TUnk7F05ABDC::Unk7F05AF0C()
{
    if (m_iUnk4C != 0) {
        m_iUnk4C = 0;
        Unk7F05AF44();
    }
}

// Makes the 0x94-byte collision set if the model has any collision data.
TBOOL TUnk7F05ABDC::Unk7F05AF44()
{
    if (*(TINT *)((TUINT8 *)*(TINT **)m_pModel + 0xD0) > 0) {
        m_pCollision = new TUnk7F067434;
        m_pCollision->Unk7F0674F8(*(TModel **)m_pModel);
    }
    return TFALSE;
}

// Loads the model for a path (the one with a number).
TManagedModel *TUnk7F05ABDC::Unk7F05AFAC(TFile *a_pFile, const TString8 &a_rPath)
{
    TString8 oShort((T2Allocator *)TNULL);
    Unk7F05B3CC(a_rPath, oShort);
    TManagedModel *pModel = new TManagedModel;
    if (pModel != TNULL)
        pModel->Create2(a_pFile);
    return pModel;
}

// Loads the model for a path (a lower-case name ending in ".trb").
// Stand-in for a stripped function: the original has an unreferenced 1.0f
// before Unk7F05B034's ".trb".
static TSTRIPPED void TUnk7F05ABDC_Stripped01(TFLOAT *a_pOut) { a_pOut[0] = 1.0f; }

TManagedModel *TUnk7F05ABDC::Unk7F05B034(const TString8 &a_rPath)
{
    TString8 oShort((T2Allocator *)TNULL);
    Unk7F05B3CC(a_rPath, oShort);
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
TRef<AModelInstance> TUnk7F05ABDC::Unk7F05B10C()
{
    TManagedModel *pModel = m_pModel;
    TUnk7F2A40E0 *pScene = Unk7F2A498C(pModel, Unk7F05B4E8(m_oName));
    TRef<AModelInstance> oRef(new AModelInstance(this, (TUnk7F2A7624 *)pScene, 0));
    m_oRefs.PushBack(oRef);
    TFLOAT fFar = TUnk7F055728::ms_pSingleton->m_fUnk14;
    pScene->SetFadeDistances(fFar * 0.7f, fFar * 0.8f);
    pScene->EnableDistanceCulling();
    return oRef;
}

// Takes one instance out of the list of references.
void TUnk7F05ABDC::Unk7F05B290(AModelInstance *a_pInstance)
{
    RefVector::Iterator itEnd = m_oRefs.End();
    for (RefVector::Iterator it = m_oRefs.Begin(); it != itEnd; ++it) {
        if (it.Value() == a_pInstance) {
            m_oRefs.At(it.Index()) = m_oRefs.Back();
            m_oRefs.PopBack();
            return;
        }
    }
}

// Makes the model's short name from a path: the part after the last slash,
// up to the first underscore, at most 8 characters.
void TUnk7F05ABDC::Unk7F05B3CC(const TString8 &a_rPath, TString8 &a_rOut)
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
TString8 TUnk7F05ABDC::Unk7F05B4E8(const TString8 &a_rPath)
{
    TString8 oShort((T2Allocator *)TNULL);
    TString8 oName((T2Allocator *)TNULL);
    Unk7F05B3CC(a_rPath, oShort);
    TINT iNumber = lbl_8019587C++;
    TString8 &rShort = oShort;
    oName.Format("%s%i", rShort.m_pBuffer, iNumber % 1000);
    return oName;
}

// Updates and draws every instance of the model.
void TUnk7F05ABDC::Unk7F05B5C0(TFLOAT a_fDeltaTime)
{
    RefVector::Iterator itEnd = m_oRefs.End();
    for (RefVector::Iterator it = m_oRefs.Begin(); it != itEnd; ++it) {
        ((TUnk7F2A40E0 *)it.Value()->m_pUnk04)->Update(a_fDeltaTime);
        it.Value()->Unk7F05D900(a_fDeltaTime);
    }
}

void TUnk7F05ABDC::Unk7F05B68C()
{
    RefVector::Iterator itEnd = m_oRefs.End();
    for (RefVector::Iterator it = m_oRefs.Begin(); it != itEnd; ++it)
        ((TUnk7F2A40E0 *)it.Value()->m_pUnk04)->RenderIfVisible();
}

// The custom render callback the model instance sets on its TModelInstance:
// which of the two render functions takes it depends on a flag of the model.
void Unk7F05B9B0(TModelInstance *a_pInstance, TUnk7F054400 *a_pObject)
{
    TBOOL bFlag = TTRUE;
    if (!(a_pObject->m_pModel->m_uiUnk14 & 8))
        bFlag = TFALSE;
    if (bFlag)
        Unk7F054400(a_pInstance, a_pObject);
    else
        Unk7F054764(a_pInstance, a_pObject);
}
