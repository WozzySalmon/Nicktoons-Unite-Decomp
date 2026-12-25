// Unit 0x7F21C73C-0x7F21FFD0: the particle effect manager.
#include <new>
#pragma implementation "AParticleSettingsNode.h"
#include "game/ASysShader.h"
#include "game/ASysMaterial.h"
#include "game/AGUITextureFactory.h"
#include "game/ALoadingScreenState.h"
#include "toshi/TTRB.h"
#include "game/AParticleSystemGeneric.h"
#include "toshi/PPropertyReader.h"
#include "toshi/TMemory.h"
#include "game/ALetterBoxHudElement.h"
#include "game/ALocationIcon.h"
#include "game/AGUIMessagePrompt.h"
#include "game/AGUIFader.h"
#include "game/AInputMapManager.h"
#include "game/AMenuFont.h"
#include "toshi/TStringManager.h"
#include "toshi/TString8.h"
#include "game/AParticle.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AHudTimer.h"
#include "game/AParticleQuadBatch.h"
#include "toshi/TRenderInterface.h"
#include "game/TPagedArrayBlocks.h"
#include "toshi/TRenderContext.h"
#include "game/AFreeCamera.h"
#include "game/AApplication.h"
#include "game/AParticleSystemTypes.h"
#include "game/AGenericParticles.h"

// ---- The particle effect manager (AParticleManager) ----

extern TPString8 g_strOpaque __asm__("g_strOpaque");

extern TPString8 g_strTranslucent __asm__("g_strTranslucent");

extern TPString8 g_strModulate __asm__("g_strModulate");

extern TPString8 g_strAdditive __asm__("g_strAdditive");

extern TPString8 g_strSubtractive __asm__("g_strSubtractive");

extern TPString8 g_strParticleMaterial __asm__("g_strParticleMaterial"); // "ParticleMaterial"

extern TPString8 g_strName __asm__("g_strName"); // "Name"

extern TPString8 g_strTextureFileName __asm__("g_strTextureFileName"); // "TextureFileName"

extern TPString8 g_strBlendMode __asm__("g_strBlendMode"); // "BlendMode"

extern TPString8 g_strPooledDoubleSided __asm__("g_strPooledDoubleSided"); // "DoubleSided"

// Node types of the manager's lists. The payloads' classes are not known;
// only what their destructors call is.
// A particle mesh in the manager's free list (0x14) or used list (0x4).
class AParticleMeshNode : public TNodeList<AParticleMeshNode>::TNode {
public:
    AParticleMeshNode() : m_pMesh(TNULL) {}
    ~AParticleMeshNode();
    ASysMesh *m_pMesh; // 0xC
};

class AParticleDefinitionNode;


class AParticleSystemView;

class AParticleLibraryNode : public TNodeList<AParticleLibraryNode>::TNode {
public:
    inline AParticleLibraryNode();
    ~AParticleLibraryNode();
    AParticleSettingsNode *FindE(const TCHAR *a_szName);
    TString8 m_strName;           // 0xC
    AParticleSystemView **m_ppObjects;     // 0x18: the effects
    TINT m_iObjects;              // 0x1C
    TNodeList<AParticleDefinitionNode> m_oListC; // 0x20
    TNodeList<AParticleSettingsNode> m_oListE; // 0x30
};

class AParticleMaterialView;

class AParticleSystemView {
public:
    TUINT8 m_aData[0x10];
    TVector4 m_vPosition;    // 0x10
    TUINT8 m_aUnk20[0x4];
    AParticleMaterialView *m_pOwner;    // 0x24
    TUINT8 m_aUnk28[0x4];
    virtual ~AParticleSystemView();
    // Gives a_iCount particles to the effect's batch.
    virtual void V1(TINT a_iCount);
    // The most and the fewest particles the effect draws.
    virtual TUINT V2();
    virtual TUINT V3();
    virtual void V4(TINT a_iCount);
    virtual void V5();
    // How fast the effect thins out with the distance (squared) from the camera.
    virtual TFLOAT V6();
    virtual void V7();
    // TFALSE while the effect is not drawn.
    virtual TBOOL V8();
    virtual void V9();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    // Steps the effect by a_fTime; TFALSE once it has finished.
    virtual TBOOL V13(TFLOAT a_fTime);
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19(AParticleSettingsNode *a_pNode);
};

class AParticleDefinitionNode : public TNodeList<AParticleDefinitionNode>::TNode {
public:
    AParticleDefinitionNode() : m_pHome(TNULL), m_pObj(TNULL) {}
    ~AParticleDefinitionNode();
    TNodeList<AParticleDefinitionNode> *m_pHome; // 0xC
    AParticleSystemView *m_pObj;              // 0x10
};

class AParticleMaterialView {
public:
    virtual void V0();
    virtual void V1();
    virtual ~AParticleMaterialView();
    virtual void V3();
};

struct AParticleTextureRefView {
    TUINT8 m_aData[0x18];
    TINT m_iCount; // 0x18
};

inline AParticleLibraryNode::AParticleLibraryNode() : m_ppObjects(TNULL), m_iObjects(1) {}

// A material of the effect library: its name, a batch, the material
// (an ASysMaterial) and the texture record it holds a count on.
class AParticleMaterialNode : public TNodeList<AParticleMaterialNode>::TNode {
public:
    AParticleMaterialNode() : m_pObj(TNULL), m_pRef(TNULL) {}
    ~AParticleMaterialNode();
    TString8 m_strName;   // 0xC
    AParticleQuadBatch m_oBatch; // 0x18
    AParticleMaterialView *m_pObj;   // 0x70
    AParticleTextureRefView *m_pRef;    // 0x74
};

extern void *g_pParticleManagerView __asm__("g_pParticleManagerView");

extern TINT g_iMaxParticleDetail __asm__("g_iMaxParticleDetail");

extern TFLOAT g_fFullDetailShare __asm__("g_fFullDetailShare");

extern TINT g_iMaxParticlesPerEmitter __asm__("g_iMaxParticlesPerEmitter");

extern TINT g_iMaxFreeParticleMeshes __asm__("g_iMaxFreeParticleMeshes");

extern void *MallocPool2(TTRB::AllocType, TUINT32, TINT16, TUINT32, void *) __asm__("MallocPool2__FUcUlsUlPv");

extern void FreePool2(TTRB::AllocType, void *, TINT16, TUINT32, void *) __asm__("FreePool2__FUcPvsUlT1");

// A block of a paged particle array: 32 elements.
template <class T>
struct TParticleBlock {
    T m_aData[32];
};

// The fifth kind: 16-byte elements with a constructor, used by no particle
// system in the game (its pages are never read).
struct TParticleQuadElement {
    TParticleQuadElement() {}
    TFLOAT m_afData[4];
};

// The blocks the pools of the paged particle arrays start with: a count
// and one allocation per element type.
extern TINT s_iFloatBlocks __asm__("s_iFloatBlocks");

extern TParticleBlock<TFLOAT> *s_pFloatBlocks __asm__("s_pFloatBlocks");

extern TINT s_iVec4Blocks __asm__("s_iVec4Blocks");

extern TParticleBlock<TVector4> *s_pVec4Blocks __asm__("s_pVec4Blocks");

extern TINT s_iByteBlocks __asm__("s_iByteBlocks");

extern TParticleBlock<TUINT8> *s_pByteBlocks __asm__("s_pByteBlocks");

extern TINT s_iColourBlocks __asm__("s_iColourBlocks");

extern TParticleBlock<TUINT32> *s_pColourBlocks __asm__("s_pColourBlocks");

extern TINT s_iPage16Blocks __asm__("s_iPage16Blocks");

extern TParticleBlock<TParticleQuadElement> *s_pPage16Blocks __asm__("s_pPage16Blocks");

struct TQuadPageSize {
    static TINT sm_iShift __asm__("_13TQuadPageSize.sm_iShift");
    static TINT sm_iMask __asm__("_13TQuadPageSize.sm_iMask");
};

// The exponent of a_fValue: log2 of a power of two.
static inline TINT GetFloatExponent(TFLOAT a_fValue)
{
    return (*(TINT *)&a_fValue >> 23) - 127;
}

// Sets a block table's page size (a power of two). The name is made up.
template <class PageSize>
static inline void SetPageSize(TINT a_iSize)
{
    PageSize::sm_iShift = GetFloatExponent((TFLOAT)a_iSize);
    PageSize::sm_iMask = (1 << PageSize::sm_iShift) - 1;
}

TINT AParticleManager::GetEffectKind(const TPString8 &a_rName)
{
    if (a_rName == g_strOpaque)
        return 0;
    if (a_rName == g_strTranslucent)
        return 1;
    if (a_rName == g_strModulate)
        return 2;
    if (a_rName == g_strAdditive)
        return 3;
    if (a_rName == g_strSubtractive)
        return 4;
    return 1;
}

AParticleManager::AParticleManager() : AParticleManagerSingleton(this)
{
    m_fPendingTime = 0.0f;
    m_avWorldPlanes[0] = TVector4::VEC_POSX;
    m_avWorldPlanes[1] = TVector4::VEC_NEGX;
    m_avWorldPlanes[2] = TVector4::VEC_POSY;
    m_avWorldPlanes[3] = TVector4::VEC_NEGY;
    m_avWorldPlanes[4] = TVector4::VEC_POSZ;
    m_avWorldPlanes[5] = TVector4::VEC_NEGZ;
    g_pParticleManagerView = this;
}

AParticleDefinitionNode::~AParticleDefinitionNode() {}

AParticleLibraryNode::~AParticleLibraryNode()
{
    for (TINT i = 0; i < m_iObjects; i++) {
        if (m_ppObjects[i])
            delete m_ppObjects[i];
        m_ppObjects[i] = TNULL;
    }
    if (m_ppObjects)
        delete[] m_ppObjects;
    m_ppObjects = TNULL;
    m_oListC.RemoveAll();
    m_oListE.DeleteAll();
}

AParticleMaterialNode::~AParticleMaterialNode()
{
    AParticleMaterialView *pObj = m_pObj;
    if (pObj) {
        pObj->V3();
        delete pObj;
    }
    AParticleTextureRefView *pRef = m_pRef;
    if (pRef) {
        pRef->m_iCount--;
        m_pRef = TNULL;
    }
}

AParticleMeshNode::~AParticleMeshNode()
{
    ASysMesh *pMesh = m_pMesh;
    if (pMesh) {
        pMesh->Invalidate();
        pMesh->OnDestroy();
        delete pMesh;
    }
}

AParticleManager::~AParticleManager()
{
    Clear();
    StopAllEffects();
    Shutdown();
}

AParticleSettingsNode *AParticleLibraryNode::FindE(const TCHAR *a_szName)
{
    TNodeList<AParticleSettingsNode>::Iterator it;
    for (it = m_oListE.Begin(); it != m_oListE.End(); it++) {
        if (it->m_strName.CompareNoCase(a_szName, -1) == 0)
            return it;
    }
    return TNULL;
}

AParticleMaterialView *AParticleManager::GetDefinitionAt(TINT a_iIndex)
{
    TNodeList<AParticleMaterialNode>::Iterator it = m_oMaterials.Begin();
    for (TINT i = 0; i < a_iIndex; i++)
        it++;
    return it->m_pObj;
}

AParticleLibraryNode *AParticleManager::FindLibraryEntry(const TCHAR *a_szName)
{
    TNodeList<AParticleLibraryNode>::Iterator it;
    for (it = m_oLibraries.Begin(); it != m_oLibraries.End(); it++) {
        if (it->m_strName.CompareNoCase(a_szName, -1) == 0)
            return it;
    }
    return TNULL;
}

AParticleLibraryNode *AParticleManager::GetLibraryEntryAt(TINT a_iIndex)
{
    TNodeList<AParticleLibraryNode>::Iterator it = m_oLibraries.Begin();
    for (TINT i = 0; i < a_iIndex; i++)
        it++;
    return it;
}

TINT AParticleManager::FindDefinition(const TCHAR *a_szName)
{
    TNodeList<AParticleMaterialNode>::Iterator it;
    for (it = m_oMaterials.Begin(); it != m_oMaterials.End(); it++) {
        if (it->m_strName.CompareNoCase(a_szName, -1) == 0)
            return (TINT)it->m_pObj;
    }
    return 0;
}

ATextureLibrary *AParticleManager::CreateTextureMaterial(ASysMaterial **a_ppMaterial, const TCHAR *a_szName)
{
    *a_ppMaterial = ASysShader::ms_pSingleton->CreateMaterial(TNULL);
    (*a_ppMaterial)->Create(0);
    TString8 oName;
    oName.Format("%s.tga", a_szName);
    ATextureLibrary *pTexture = ATextureLibraryManager::ms_pSingleton->FindTexture((const TCHAR *)oName);
    TINT iTexture = (TINT)pTexture->m_pTexture;
    if (iTexture == 0)
        iTexture = TTextureFactoryHALView::ms_pSingleton->m_iDefaultTexture;
    (*a_ppMaterial)->m_iNumTex = 1;
    (*a_ppMaterial)->m_pTextures[0] = (TTexture *)iTexture;
    if (pTexture)
        pTexture->m_iUseCount++;
    return pTexture;
}

AParticleSystemView *AParticleManager::TakeEffect(const TCHAR *a_szName, const TCHAR *a_szPart)
{
    AParticleLibraryNode *pB = FindLibraryEntry(a_szName);
    if (pB && pB->m_oListC.Count() > 0) {
        AParticleDefinitionNode *pC = pB->m_oListC.RemoveHead();
        if (!pC)
            return TNULL;
        pC->m_pObj->V11();
        if (a_szPart) {
            AParticleSettingsNode *pE = pB->FindE(a_szPart);
            if (pE)
                pC->m_pObj->V19(pE);
        }
        m_oUpdatedSystems.InsertTail(pC);
        return pC->m_pObj;
    }
    return TNULL;
}

AParticleSystemGeneric *AParticleManager::StartEffect(const TPString8 &a_rName, const TVector4 &a_rcPosition,
                                                  const TVector4 &a_rcDirection, TBOOL a_bUnk)
{
    const TCHAR *szType = "ParticleSystemType";
    AParticleSystemView *pObj = TakeEffect(szType, (const TCHAR *)*(const TString8 *)a_rName);
    if (!pObj)
        return TNULL;
    AParticleSystemGeneric *pSystem = (AParticleSystemGeneric *)pObj;
    AParticleSystemCreateData oData(a_rcPosition, a_rcDirection, a_bUnk);
    pSystem = (AParticleSystemGeneric *)((TUINT8 *)pSystem + 0x30);
    pSystem->Restart(oData);
    return pSystem;
}

void AParticleManager::ReturnEffect(AParticleDefinitionNode *a_pNode)
{
    a_pNode->m_pObj->V12();
    if (a_pNode->m_pHome)
        a_pNode->m_pHome->InsertHead(a_pNode);
}

// Turns the quad's half width and half height to face the view and sets
// the four corner offsets of a flat particle from them.
void AParticleManager::UpdateView()
{
    ACameraManager::ms_pSingleton->GetCurrentCamera();
    m_vHalfRight.Set(0.5f, 0.0f, 0.0f, 1.0f);
    m_vHalfUp.Set(0.0f, 0.5f, 0.0f, 1.0f);
    const TMatrix44 &rMatrix = TRenderInterface::ms_pSingleton->GetCurrentContext()->GetViewWorldMatrix();
    TMatrix44::RotateVector(m_vHalfRight, rMatrix, m_vHalfRight);
    TMatrix44::RotateVector(m_vHalfUp, rMatrix, m_vHalfUp);
    m_vCornerTopLeft = m_vHalfUp - m_vHalfRight;
    m_vCornerTopRight = m_vHalfUp + m_vHalfRight;
    m_vCornerBottomLeft = TVector4::VEC_ZERO - m_vHalfUp - m_vHalfRight;
    m_vCornerBottomRight = m_vHalfRight - m_vHalfUp;
}

// Narrows a count for CreatePools. TGUIFont::BreakStringEuropean needs the same
// inline for its segments' sizes; the name is a guess.
static inline TUINT16 MeshSize(TINT a_iSize) { return (TUINT16)a_iSize; }

// Makes the free list of meshes g_iMaxFreeParticleMeshes long (one mesh for each
// definition, with its material), then, the first time, the nodes of the
// effects: one for each effect of each library entry, in the entry's list.
void AParticleManager::CreateMeshes()
{
    TINT i;
    ASysShader *pShader = ASysShader::ms_pSingleton;
    if (m_oFreeMeshes.Count() > g_iMaxFreeParticleMeshes) {
        while (m_oFreeMeshes.Count() > g_iMaxFreeParticleMeshes) {
            AParticleMeshNode *pNode = m_oFreeMeshes.RemoveHead();
            if (pNode)
                delete pNode;
        }
    } else {
        // CONSTLOCAL: the function matches only with the two sizes in locals
        // (the original keeps them in registers); the names are Volcano
        // Island's (TParticleSystem::CreateMeshes).
        TINT iMaxVerts = 64;
        TINT iMaxIndices = 96;
        for (i = m_oFreeMeshes.Count(); i < g_iMaxFreeParticleMeshes; i++) {
            AParticleMeshNode *pNode = new AParticleMeshNode;
            pNode->m_pMesh = pShader->CreateMesh(TNULL);
            if (pNode->m_pMesh) {
                if (pNode->m_pMesh->CreatePools((ASysMesh::FLAGS)0x64, MeshSize(iMaxVerts), MeshSize(iMaxIndices)) == TTRUE) {
                    if (i >= m_oMaterials.Count())
                        pNode->m_pMesh->m_pMaterial = (TMaterial *)GetDefinitionAt(0);
                    else
                        pNode->m_pMesh->m_pMaterial = (TMaterial *)GetDefinitionAt(i);
                    m_oFreeMeshes.InsertHead(pNode);
                    continue;
                }
                ASysMesh *pMesh = pNode->m_pMesh;
                if (pMesh) {
                    pMesh->Invalidate();
                    pMesh->OnDestroy();
                    delete pMesh;
                    pNode->m_pMesh = TNULL;
                }
            }
            delete pNode;
            pNode = TNULL;
        }
    }
    if (m_oDefinitionNodes.m_pValue == TNULL) {
        TINT iTotal = 0;
        TINT iNode = 0;
        for (i = 0; i < m_oLibraries.Count(); i++)
            iTotal += GetLibraryEntryAt(i)->m_iObjects;
        m_oDefinitionNodes.m_pValue = new AParticleDefinitionNode[iTotal];
        for (i = 0; i < m_oLibraries.Count(); i++) {
            AParticleLibraryNode *pEntry = GetLibraryEntryAt(i);
            if (pEntry->m_iObjects != 0) {
                for (TINT j = 0; j < pEntry->m_iObjects; j++) {
                    AParticleDefinitionNode *pNode = &((AParticleDefinitionNode *)m_oDefinitionNodes.m_pValue)[iNode++];
                    pNode->m_pObj = pEntry->m_ppObjects[j];
                    pNode->m_pObj->V12();
                    pEntry->m_oListC.InsertHead(pNode);
                    pNode->m_pHome = &pEntry->m_oListC;
                }
            }
        }
    }
}

// Takes every running effect back, empties the lists of the library and
// the lists of the definitions.
void AParticleManager::ClearLibrary()
{
    TNodeList<AParticleDefinitionNode>::Iterator it;
    TNodeList<AParticleDefinitionNode>::Iterator next;
    for (it = m_oUpdatedSystems.Begin(); it != m_oUpdatedSystems.End(); it = next) {
        next = it;
        next++;
        AParticleDefinitionNode *pNode = it;
        m_oUpdatedSystems.Remove(pNode);
        ReturnEffect(pNode);
    }
    for (it = m_oOtherSystems.Begin(); it != m_oOtherSystems.End(); it = next) {
        next = it;
        next++;
        AParticleDefinitionNode *pNode = it;
        m_oOtherSystems.Remove(pNode);
        ReturnEffect(pNode);
    }
    if (m_oDefinitionNodes.m_pValue) {
        for (TINT i = 0; i < m_oLibraries.Count(); i++)
            GetLibraryEntryAt(i)->m_oListC.RemoveAll();
        if (m_oDefinitionNodes.m_pValue)
            delete[] (AParticleDefinitionNode *)m_oDefinitionNodes.m_pValue;
        m_oDefinitionNodes.m_pValue = TNULL;
    }
    m_oFreeMeshes.DeleteAll();
}

// Loads an effect file: its "Main" symbol is the table of properties.
TINT AParticleManager::LoadLibrary(const TCHAR *a_szFile)
{
    TTRB trb;
    trb.SetMemoryFunctions(MallocPool2, FreePool2, TNULL);
    if (trb.Load(a_szFile, 0) == 0) {
        void *pSymbol = trb.GetSymbolAddress("Main");
        if (pSymbol) {
            PProperties oProperties;
            if (PProperties::LoadFromSymbol(pSymbol, oProperties))
                return ReadLibrary(oProperties, 1);
        }
    }
    return 0;
}

// Reads an effect library: first its "ParticleMaterial" entries (only when
// a_iUnk is set; each makes a material, textured when it names a
// "TextureFileName"), then the effects, whose names are particle-system
// types: one entry per type (with its objects) and a settings node per
// effect.
TINT AParticleManager::ReadLibrary(PProperties &a_rProperties, TINT a_iUnk)
{
    TQList<PProperty>::Iterator it = a_rProperties.m_llProperties.Begin();
    PProperty *pProperty;
    for (; it != a_rProperties.m_llProperties.End(); ++it) {
        pProperty = it;
        TPString8 strType = pProperty->GetName().GetName();
        if (strType != g_strParticleMaterial)
            break;
        if (!a_iUnk)
            continue;
        PProperties *pMaterialProperties = pProperty->GetValue().GetProperties();
        TPString8 strName(TNULL);
        TPString8 strTexture(TNULL);
        pMaterialProperties->GetRequiredPropertyValue(strName, g_strName);
        ASysMaterial *pMaterial = TNULL;
        ATextureLibrary *pTexture = TNULL;
        if (pMaterialProperties->GetOptionalPropertyValue(strTexture, g_strTextureFileName)) {
            pTexture = CreateTextureMaterial(&pMaterial, *(const TString8 *)strTexture);
            TPString8 strBlendMode(TNULL);
            pMaterialProperties->GetRequiredPropertyValue(strBlendMode, g_strBlendMode);
            pMaterial->SetBlendMode(GetEffectKind(strBlendMode));
            TBOOL bDoubleSided = TFALSE;
            pMaterialProperties->GetRequiredPropertyBool(bDoubleSided, g_strPooledDoubleSided);
            pMaterial->SetFlags(1, bDoubleSided);
            pMaterial->SetFlags(2, 1);
        } else {
            pMaterial = ASysShader::ms_pSingleton->CreateMaterial(TNULL);
            pMaterial->Create(0);
        }
        AParticleMaterialNode *pNode = new AParticleMaterialNode;
        pNode->m_pObj = (AParticleMaterialView *)pMaterial;
        pNode->m_strName.Copy(*(const TString8 *)strName);
        pNode->m_pRef = (AParticleTextureRefView *)pTexture;
        m_oMaterials.InsertHead(pNode);
    }

    AParticleSystemTypes oTypes;
    for (; it != a_rProperties.m_llProperties.End(); ++it) {
        pProperty = it;
        TPString8 strType = pProperty->GetName().GetName();
        AParticleSystemBase *pType = oTypes.Find(strType.GetString8());
        if (!pType)
            continue;
        AParticleLibraryNode *pEntry = FindLibraryEntry(strType.GetString8());
        if (!pEntry) {
            pEntry = new AParticleLibraryNode;
            pEntry->m_strName.Copy(strType.GetString8());
            pEntry->m_iObjects = pType->GetType();
            pEntry->m_ppObjects = new AParticleSystemView *[pEntry->m_iObjects];
            for (TINT i = 0; i < pEntry->m_iObjects; i++)
                pEntry->m_ppObjects[i] = (AParticleSystemView *)pType->Create();
            m_oLibraries.InsertTail(pEntry);
        }
        AParticleSettingsNode *pSettings = (AParticleSettingsNode *)pType->CreateSettings();
        if (pSettings) {
            PProperties *pEffectProperties = pProperty->GetValue().GetProperties();
            TPString8 strName;
            pEffectProperties->GetRequiredPropertyValue(strName, g_strName);
            pSettings->m_strName.Copy(strName.GetString8());
            pSettings->V1(pEffectProperties);
            pEntry->m_oListE.InsertTail(pSettings);
        }
    }
    SetLimits(2);
    CreateMeshes();
    return 1;
}

// Deletes the list of effects, the library and the list of definitions.
void AParticleManager::Clear()
{
    m_oMaterials.DeleteAll();
    ClearLibrary();
    m_oLibraries.DeleteAll();
}

// The batch of the effect drawn with a_pMaterial, with room for
// a_uiVertices more vertices: the effect's own batch while its mesh has
// room, else a fresh mesh (the first free one with at least
// a_uiMinVertices, or the last free one). TNULL when there is none.
AParticleQuadBatch *AParticleManager::GetBatch(TUINT a_uiMinVertices, TUINT a_uiVertices, AParticleMaterialView *a_pMaterial)
{
    AParticleQuadBatch *pBatch = &FindDefinitionNode(a_pMaterial)->m_oBatch;
    if (pBatch->HasMesh() == TTRUE) {
        if (pBatch->m_pMesh->m_uiMaxVertices - pBatch->m_uiNumVertices >= a_uiVertices)
            return pBatch;
        pBatch->End();
    }
    if (!pBatch->HasMesh() && m_oFreeMeshes.Count() > 0) {
        AParticleMeshNode *pNode;
        TNodeList<AParticleMeshNode>::Iterator it = m_oFreeMeshes.Begin();
        for (; it != m_oFreeMeshes.End(); it++) {
            if (it->m_pMesh->m_uiMaxVertices >= a_uiMinVertices) {
                pNode = m_oFreeMeshes.Remove(it);
                m_oUsedMeshes.InsertTail(pNode);
                pBatch->Begin(pNode->m_pMesh, (TMaterial *)a_pMaterial);
                return pBatch;
            }
        }
        pNode = m_oFreeMeshes.RemoveTail();
        m_oUsedMeshes.InsertTail(pNode);
        pBatch->Begin(pNode->m_pMesh, (TMaterial *)a_pMaterial);
        return pBatch;
    }
    return TNULL;
}

AParticleMaterialNode *AParticleManager::FindDefinitionNode(AParticleMaterialView *a_pObj)
{
    TNodeList<AParticleMaterialNode>::Iterator it;
    for (it = m_oMaterials.Begin(); it != m_oMaterials.End(); it++) {
        if (it->m_pObj == a_pObj)
            return it;
    }
    return TNULL;
}

TBOOL AParticleManager::CreatePools()
{
    s_iFloatBlocks = 300;
    TPagedArrayBlocks<TFLOAT>::sm_oPool.SetNumElements(300);
    s_pFloatBlocks = new TParticleBlock<TFLOAT>[s_iFloatBlocks];
    for (TINT i = 0; i < s_iFloatBlocks; i++)
        TPagedArrayBlocks<TFLOAT>::sm_oPool[i] = s_pFloatBlocks[i].m_aData;
    SetPageSize<TFloatPageSize>(32);

    s_iVec4Blocks = 500;
    TPagedArrayBlocks<TVector4>::sm_oPool.SetNumElements(500);
    s_pVec4Blocks = new TParticleBlock<TVector4>[s_iVec4Blocks];
    for (TINT i = 0; i < s_iVec4Blocks; i++)
        TPagedArrayBlocks<TVector4>::sm_oPool[i] = s_pVec4Blocks[i].m_aData;
    SetPageSize<TVec4PageSize>(32);

    s_iByteBlocks = 128;
    TPagedArrayBlocks<TUINT8>::sm_oPool.SetNumElements(128);
    s_pByteBlocks = new TParticleBlock<TUINT8>[s_iByteBlocks];
    for (TINT i = 0; i < s_iByteBlocks; i++)
        TPagedArrayBlocks<TUINT8>::sm_oPool[i] = s_pByteBlocks[i].m_aData;
    SetPageSize<TBytePageSize>(32);

    s_iColourBlocks = 300;
    TPagedArrayBlocks<TUINT32>::sm_oPool.SetNumElements(300);
    s_pColourBlocks = new TParticleBlock<TUINT32>[s_iColourBlocks];
    for (TINT i = 0; i < s_iColourBlocks; i++)
        TPagedArrayBlocks<TUINT32>::sm_oPool[i] = s_pColourBlocks[i].m_aData;
    SetPageSize<TColourPageSize>(32);

    s_iPage16Blocks = 128;
    TPagedArrayBlocks<TParticleQuadElement>::sm_oPool.SetNumElements(128);
    s_pPage16Blocks = new TParticleBlock<TParticleQuadElement>[s_iPage16Blocks];
    for (TINT i = 0; i < s_iPage16Blocks; i++)
        TPagedArrayBlocks<TParticleQuadElement>::sm_oPool[i] = s_pPage16Blocks[i].m_aData;
    SetPageSize<TQuadPageSize>(32);

    m_oParticlePool.m_pValue = new AParticle[1024];
    for (TINT i = 0; i < 1024; i++)
        m_oFreeParticles.InsertTail(&((AParticle *)m_oParticlePool.m_pValue)[i]);
    return TTRUE;
}

// Gives everything back: the effects, the particles and the pools' blocks.
// Not matched (30 lines differ): in the particle loop the original keeps
// the head it read for the empty test and removes that one, where
// RemoveHead here reads it again.
void AParticleManager::Shutdown()
{
    Clear();
    ClearLibrary();
    if (m_oParticlePool.m_pValue) {
        TNodeList<AParticle> &rList = m_oFreeParticles;
        while (!rList.IsEmpty())
            rList.RemoveHead();
        delete[] (AParticle *)m_oParticlePool.m_pValue;
        m_oParticlePool.m_pValue = TNULL;
    }
    TPagedArrayBlocks<TFLOAT>::sm_oPool.FreeData();
    delete[] s_pFloatBlocks;
    s_iFloatBlocks = 0;
    s_pFloatBlocks = TNULL;
    TPagedArrayBlocks<TVector4>::sm_oPool.FreeData();
    delete[] s_pVec4Blocks;
    s_iVec4Blocks = 0;
    s_pVec4Blocks = TNULL;
    TPagedArrayBlocks<TUINT8>::sm_oPool.FreeData();
    delete[] s_pByteBlocks;
    s_iByteBlocks = 0;
    s_pByteBlocks = TNULL;
    TPagedArrayBlocks<TUINT32>::sm_oPool.FreeData();
    delete[] s_pColourBlocks;
    s_iColourBlocks = 0;
    s_pColourBlocks = TNULL;
    TPagedArrayBlocks<TParticleQuadElement>::sm_oPool.FreeData();
    delete[] s_pPage16Blocks;
    s_iPage16Blocks = 0;
    s_pPage16Blocks = TNULL;
}

TINT AParticleManager::AddTime(TFLOAT a_fDelta)
{
    m_fPendingTime += a_fDelta;
    return 1;
}

// Steps every running effect by the time gathered since the last call and
// takes the finished ones back into their home lists.
TINT AParticleManager::UpdateEffects()
{
    if (m_fPendingTime == 0.0f)
        return 1;
    if (m_oUpdatedSystems.Count() <= 0) {
        m_fPendingTime = 0.0f;
        return 1;
    }
    TNodeList<AParticleDefinitionNode>::Iterator it = m_oUpdatedSystems.Begin();
    TNodeList<AParticleDefinitionNode>::Iterator next;
    for (; it != m_oUpdatedSystems.End(); it = next) {
        next = it;
        next++;
        if (!it->m_pObj->V13(m_fPendingTime)) {
            AParticleDefinitionNode *pNode = it;
            m_oUpdatedSystems.Remove(pNode);
            ReturnEffect(pNode);
        }
    }
    for (it = m_oOtherSystems.Begin(); it != m_oOtherSystems.End(); it = next) {
        next = it;
        next++;
        if (!it->m_pObj->V13(m_fPendingTime)) {
            AParticleDefinitionNode *pNode = it;
            m_oOtherSystems.Remove(pNode);
            ReturnEffect(pNode);
        }
    }
    m_fPendingTime = 0.0f;
    return 1;
}

void AParticleManager::SetLimits(TINT a_iUnk)
{
    g_iMaxParticleDetail = a_iUnk;
    // Summed up from 0 (a plain assignment gives the count another register;
    // the step from 0 leaves no instruction).
    g_iMaxFreeParticleMeshes = 0;
    g_iMaxFreeParticleMeshes += m_oMaterials.Count();
    g_fFullDetailShare = 0.7f;
    g_iMaxParticlesPerEmitter = 2000;
}

// The update: steps the effects, turns the view's planes around, sets each
// drawn effect's particle count, lets the definitions' effects add to their
// batches and draws those, then moves the new effects to the running list.
void AParticleManager::Update()
{
    UpdateEffects();
    UpdateView();
    TRenderContext *pContext = TRenderInterface::ms_pSingleton->GetCurrentContext();
    m_iPlaneCount = 6;
    pContext->GetWorldPlanes((TPlane *)m_avWorldPlanes, 6);
    for (TINT i = 0; i < m_iPlaneCount; i++) {
        TVector4 &rPlane = m_avWorldPlanes[i];
        rPlane.x = -rPlane.x;
        rPlane.y = -rPlane.y;
        rPlane.z = -rPlane.z;
        rPlane.w = -rPlane.w;
    }
    TVector4 vCamera = ACameraManager::ms_pSingleton->GetCurrentCamera()->GetMatrix().GetTranslation();
    TFLOAT fFull = g_fFullDetailShare;
    TFLOAT fScale = 1.0f / fFull;
    TNodeList<AParticleDefinitionNode>::Iterator it;
    for (it = m_oUpdatedSystems.Begin(); it != m_oUpdatedSystems.End(); it++) {
        AParticleSystemView *pObj = it->m_pObj;
        if (!pObj->V8()) {
            pObj->V4(0);
            continue;
        }
        TFLOAT fNear = 1.0f - TVector4::DistanceSq(vCamera, pObj->m_vPosition) * pObj->V6();
        // The count by distance is worked out and then thrown away: every
        // effect gets its most particles (the original keeps the unused
        // conversion's range test).
        TUINT uiCount;
        if (fNear >= 0.0f) {
            TFLOAT fRange = pObj->V2() - pObj->V3();
            if (fNear >= fFull)
                fNear = 1.0f;
            else
                fNear *= fScale;
            uiCount = pObj->V3() + (TUINT)(fNear * fRange);
        }
        uiCount = pObj->V2();
        pObj->V4(uiCount);
        if (it->m_pObj->m_pOwner)
            pObj->V1(uiCount);
    }
    TNodeList<AParticleMaterialNode>::Iterator itD;
    TNodeList<AParticleDefinitionNode>::Iterator itC;
    for (itD = m_oMaterials.Begin(); itD != m_oMaterials.End(); itD++) {
        for (itC = m_oUpdatedSystems.Begin(); itC != m_oUpdatedSystems.End(); itC++) {
            if (itD->m_pObj == itC->m_pObj->m_pOwner)
                itC->m_pObj->V14();
        }
        if (itD->m_oBatch.HasMesh() == TTRUE)
            itD->m_oBatch.End();
    }
    m_oFreeMeshes.InsertListTail(m_oUsedMeshes);
}

// Takes every running effect back into its home list.
void AParticleManager::StopAllEffects()
{
    while (!m_oOtherSystems.IsEmpty())
        ReturnEffect(m_oOtherSystems.RemoveHead());
    while (!m_oUpdatedSystems.IsEmpty())
        ReturnEffect(m_oUpdatedSystems.RemoveHead());
}

AParticle *AParticleManager::TakeParticle()
{
    if (m_oFreeParticles.IsEmpty())
        return TNULL;
    return m_oFreeParticles.RemoveHead();
}

void AParticleManager::ReturnParticle(AParticle *a_pParticle)
{
    m_oFreeParticles.InsertTail(a_pParticle);
}
