// Unit 0x7F21C73C-0x7F21FFD0: the particle effect manager.


#include <new>
#include "game/ASysShader.h"
#include "game/ASysMaterial.h"
#include "game/AGUITextureFactory.h"
#include "game/ALoadingScreenState.h"
#include "toshi/TTRB.h"
#include "game/AParticleSystemGeneric.h"
#include "toshi/PPropertyReader.h"
#include "toshi/TMemory.h"
#include "game/ALoadingScreenState.h"
#include "toshi/TTRB.h"
#include "toshi/PPropertyReader.h"
#include "game/AWeaponUpgradeState.h"
#include "game/ALetterBoxHudElement.h"
#include "game/TUnk7F21B410.h"
#include "game/TUnk7F21863C.h"
#include "game/TUnk7F219FDC.h"
#include "game/ASoundManager.h"
#include "game/AInputMapManager.h"
#include "game/TUnk801956C0.h"
#include "toshi/TStringManager.h"
#include "toshi/TString8.h"
#include "game/AParticle.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/TUnk7F218C84.h"
#include "game/TUnk7F221854Batch.h"
#include "toshi/TRenderInterface.h"
#include "game/TUnkBlockTable.h"
#include "toshi/TRenderContext.h"
#include "game/AFreeCamera.h"
#include "game/AApplication.h"
#include "game/TUnk7F21C30C.h"
#include "game/TUnk7F221854.h"


// ---- The particle effect manager (TUnk7F21D4E8) ----

extern TPString8 lbl_80196D10 __asm__("lbl_80196D10");
extern TPString8 lbl_80196DD4 __asm__("lbl_80196DD4");
extern TPString8 lbl_80196CF8 __asm__("lbl_80196CF8");
extern TPString8 lbl_80196B94 __asm__("lbl_80196B94");
extern TPString8 lbl_80196D98 __asm__("lbl_80196D98");
extern TPString8 lbl_80196D30 __asm__("lbl_80196D30"); // "ParticleMaterial"
extern TPString8 lbl_80196CFC __asm__("lbl_80196CFC"); // "Name"
extern TPString8 lbl_80196DC4 __asm__("lbl_80196DC4"); // "TextureFileName"
extern TPString8 lbl_80196BD0 __asm__("lbl_80196BD0"); // "BlendMode"
extern TPString8 lbl_80196C28 __asm__("lbl_80196C28"); // "DoubleSided"

TINT TUnk7F21D4E8::Unk7F21C73C(const TPString8 &a_rName)
{
    if (a_rName == lbl_80196D10)
        return 0;
    if (a_rName == lbl_80196DD4)
        return 1;
    if (a_rName == lbl_80196CF8)
        return 2;
    if (a_rName == lbl_80196B94)
        return 3;
    if (a_rName == lbl_80196D98)
        return 4;
    return 1;
}

// Node types of the manager's lists. The payloads' classes are not known;
// only what their destructors call is.
// A particle mesh in the manager's free list (0x14) or used list (0x4).
class TUnkFxNodeA : public TNodeList<TUnkFxNodeA>::TNode {
public:
    TUnkFxNodeA() : m_pMesh(TNULL) {}
    ~TUnkFxNodeA();
    ASysMesh *m_pMesh; // 0xC
};
class TUnkFxNodeC;
// A node with a virtual destructor, 0x1C bytes (vtable pointer at 0x18).
class TUnkFxNodeE : public TNodeList<TUnkFxNodeE>::TNode {
public:
    virtual ~TUnkFxNodeE();
    virtual void V1(const PProperties *a_pProperties) = 0;
    virtual void V2(TUINT32 a_uiColour);
    TString8 m_strName; // 0xC
};
class TUnkFxObjC;
class TUnkFxNodeB : public TNodeList<TUnkFxNodeB>::TNode {
public:
    inline TUnkFxNodeB();
    ~TUnkFxNodeB();
    TUnkFxNodeE *FindE(const TCHAR *a_szName);
    TString8 m_strName;           // 0xC
    TUnkFxObjC **m_ppObjects;     // 0x18: the effects
    TINT m_iObjects;              // 0x1C
    TNodeList<TUnkFxNodeC> m_oListC; // 0x20
    TNodeList<TUnkFxNodeE> m_oListE; // 0x30
};
class TUnkFxObjD;
class TUnkFxObjC {
public:
    TUINT8 m_aData[0x10];
    TVector4 m_vPosition;    // 0x10
    TUINT8 m_aUnk20[0x4];
    TUnkFxObjD *m_pOwner;    // 0x24
    TUINT8 m_aUnk28[0x4];
    virtual ~TUnkFxObjC();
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
    virtual void V19(TUnkFxNodeE *a_pNode);
};
class TUnkFxNodeC : public TNodeList<TUnkFxNodeC>::TNode {
public:
    TUnkFxNodeC() : m_pHome(TNULL), m_pObj(TNULL) {}
    ~TUnkFxNodeC();
    TNodeList<TUnkFxNodeC> *m_pHome; // 0xC
    TUnkFxObjC *m_pObj;              // 0x10
};
class TUnkFxObjD {
public:
    virtual void V0();
    virtual void V1();
    virtual ~TUnkFxObjD();
    virtual void V3();
};
struct TUnkFxRef {
    TUINT8 m_aData[0x18];
    TINT m_iCount; // 0x18
};
inline TUnkFxNodeB::TUnkFxNodeB() : m_ppObjects(TNULL), m_iObjects(1) {}

// A material of the effect library: its name, a batch, the material
// (an ASysMaterial) and the texture record it holds a count on.
class TUnkFxNodeD : public TNodeList<TUnkFxNodeD>::TNode {
public:
    TUnkFxNodeD() : m_pObj(TNULL), m_pRef(TNULL) {}
    ~TUnkFxNodeD();
    TString8 m_strName;   // 0xC
    TUnk7F221854Batch m_oBatch; // 0x18
    TUnkFxObjD *m_pObj;   // 0x70
    TUnkFxRef *m_pRef;    // 0x74
};

TUnkFxNodeA::~TUnkFxNodeA()
{
    ASysMesh *pMesh = m_pMesh;
    if (pMesh) {
        pMesh->Invalidate();
        pMesh->OnDestroy();
        delete pMesh;
    }
}

TUnkFxNodeE::~TUnkFxNodeE() {}

void TUnkFxNodeE::V2(TUINT32 a_uiColour) {}

TUnkFxNodeC::~TUnkFxNodeC() {}

TUnkFxNodeB::~TUnkFxNodeB()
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

TUnkFxNodeD::~TUnkFxNodeD()
{
    TUnkFxObjD *pObj = m_pObj;
    if (pObj) {
        pObj->V3();
        delete pObj;
    }
    TUnkFxRef *pRef = m_pRef;
    if (pRef) {
        pRef->m_iCount--;
        m_pRef = TNULL;
    }
}

extern void *lbl_80195E70 __asm__("lbl_80195E70");
extern const TFLOAT lbl_800A54E8 __asm__("lbl_800A54E8");

TUnk7F21D4E8::TUnk7F21D4E8() : TUnk7F21D4E8Singleton(this)
{
    m_fUnk150 = 0.0f;
    m_avUnk80[0] = TVector4::VEC_POSX;
    m_avUnk80[1] = TVector4::VEC_NEGX;
    m_avUnk80[2] = TVector4::VEC_POSY;
    m_avUnk80[3] = TVector4::VEC_NEGY;
    m_avUnk80[4] = TVector4::VEC_POSZ;
    m_avUnk80[5] = TVector4::VEC_NEGZ;
    lbl_80195E70 = this;
}

TUnk7F21D4E8::~TUnk7F21D4E8()
{
    Unk7F21E78C();
    Unk7F21FB20();
    Shutdown();
}

TUnk7F05A510 *TUnk7F21D4E8::Unk7F21D2C8(ASysMaterial **a_ppMaterial, const TCHAR *a_szName)
{
    *a_ppMaterial = ASysShader::ms_pSingleton->CreateMaterial(TNULL);
    (*a_ppMaterial)->Create(0);
    TString8 oName;
    oName.Format("%s.tga", a_szName);
    TUnk7F05A510 *pTexture = TUnk7F05A498::ms_pSingleton->Unk7F05A510(oName);
    TINT iTexture = (TINT)pTexture->m_pTexture;
    if (iTexture == 0)
        iTexture = TUnk80196130::ms_pSingleton->m_iUnk8;
    (*a_ppMaterial)->m_iNumTex = 1;
    (*a_ppMaterial)->m_pTextures[0] = (TTexture *)iTexture;
    if (pTexture)
        pTexture->m_iUnk18++;
    return pTexture;
}

extern TINT lbl_80195DF4 __asm__("lbl_80195DF4");
extern TFLOAT lbl_80195DF8 __asm__("lbl_80195DF8");
extern TINT lbl_80195DFC __asm__("lbl_80195DFC");
extern TINT lbl_80195E00 __asm__("lbl_80195E00");

void TUnk7F21D4E8::Unk7F21F6BC(TINT a_iUnk)
{
    lbl_80195DF4 = a_iUnk;
    lbl_80195E00 = m_oListD68.Count();
    lbl_80195DF8 = 0.7f;
    lbl_80195DFC = 2000;
}

extern void *Unk7F0067F4(TTRB::AllocType, TUINT32, TINT16, TUINT32, void *) __asm__("fn_7F0067F4");
extern void Unk7F006820(TTRB::AllocType, void *, TINT16, TUINT32, void *) __asm__("fn_7F006820");

// Loads an effect file: its "Main" symbol is the table of properties.
TINT TUnk7F21D4E8::Unk7F21DF2C(const TCHAR *a_szFile)
{
    TTRB trb;
    trb.SetMemoryFunctions(Unk7F0067F4, Unk7F006820, TNULL);
    if (trb.Load(a_szFile, 0) == 0) {
        void *pSymbol = trb.GetSymbolAddress("Main");
        if (pSymbol) {
            PProperties oProperties;
            if (PProperties::Unk7F2854F0(pSymbol, oProperties))
                return Unk7F21E01C(oProperties, 1);
        }
    }
    return 0;
}

// Reads an effect library: first its "ParticleMaterial" entries (only when
// a_iUnk is set; each makes a material, textured when it names a
// "TextureFileName"), then the effects, whose names are particle-system
// types: one entry per type (with its objects) and a settings node per
// effect.
TINT TUnk7F21D4E8::Unk7F21E01C(PProperties &a_rProperties, TINT a_iUnk)
{
    TDList<PProperty>::Iterator it = a_rProperties.m_llProperties.IteratorBegin();
    PProperty *pProperty;
    for (; it != a_rProperties.m_llProperties.IteratorEnd(); ++it) {
        pProperty = it;
        TPString8 strType = pProperty->GetName().GetName();
        if (strType != lbl_80196D30)
            break;
        if (!a_iUnk)
            continue;
        PProperties *pMaterialProperties = pProperty->GetValue().GetProperties();
        TUnk7F05A510 *pTexture = TNULL;
        TPString8 strName;
        TPString8 strTexture;
        pMaterialProperties->GetRequiredPropertyValue(strName, lbl_80196CFC);
        ASysMaterial *pMaterial = TNULL;
        if (pMaterialProperties->GetOptionalPropertyValue(strTexture, lbl_80196DC4)) {
            pTexture = Unk7F21D2C8(&pMaterial, *(const TString8 *)strTexture);
            TPString8 strBlendMode;
            pMaterialProperties->GetRequiredPropertyValue(strBlendMode, lbl_80196BD0);
            pMaterial->SetBlendMode(Unk7F21C73C(strBlendMode));
            TBOOL bDoubleSided = TFALSE;
            pMaterialProperties->GetRequiredPropertyBool(bDoubleSided, lbl_80196C28);
            pMaterial->SetFlags(1, bDoubleSided);
            pMaterial->SetFlags(2, 1);
        } else {
            pMaterial = ASysShader::ms_pSingleton->CreateMaterial(TNULL);
            pMaterial->Create(0);
        }
        TUnkFxNodeD *pNode = new TUnkFxNodeD;
        pNode->m_pObj = (TUnkFxObjD *)pMaterial;
        pNode->m_strName.Copy(*(const TString8 *)strName);
        pNode->m_pRef = (TUnkFxRef *)pTexture;
        m_oListD68.InsertHead(pNode);
    }

    TUnk7F21C30C oTypes;
    for (; it != a_rProperties.m_llProperties.IteratorEnd(); ++it) {
        pProperty = it;
        TPString8 strType = pProperty->GetName().GetName();
        TUnk7F221854 *pType = oTypes.Find(strType.GetString8());
        if (!pType)
            continue;
        TUnkFxNodeB *pEntry = Unk7F21D160(strType.GetString8());
        if (!pEntry) {
            pEntry = new TUnkFxNodeB;
            pEntry->m_strName.Copy(strType.GetString8());
            pEntry->m_iObjects = pType->GetType();
            pEntry->m_ppObjects = new TUnkFxObjC *[pEntry->m_iObjects];
            for (TINT i = 0; i < pEntry->m_iObjects; i++)
                pEntry->m_ppObjects[i] = (TUnkFxObjC *)pType->Create();
            m_oListB24.InsertTail(pEntry);
        }
        TUnkFxNodeE *pSettings = (TUnkFxNodeE *)pType->Unk7F2220EC();
        if (pSettings) {
            PProperties *pEffectProperties = pProperty->GetValue().GetProperties();
            TPString8 strName;
            pEffectProperties->GetRequiredPropertyValue(strName, lbl_80196CFC);
            pSettings->m_strName.Copy(strName.GetString8());
            pSettings->V1(pEffectProperties);
            pEntry->m_oListE.InsertTail(pSettings);
        }
    }
    Unk7F21F6BC(2);
    Unk7F21D8F0();
    return 1;
}

AParticleSystemGeneric *TUnk7F21D4E8::Unk7F21D4E8(const TPString8 &a_rName, const TVector4 &a_rcPosition,
                                                  const TVector4 &a_rcDirection, TBOOL a_bUnk)
{
    const TCHAR *szType = "ParticleSystemType";
    TUnkFxObjC *pObj = Unk7F21D3C0(szType, (const TCHAR *)*(const TString8 *)a_rName);
    if (!pObj)
        return TNULL;
    AParticleSystemGeneric *pSystem = (AParticleSystemGeneric *)pObj;
    AParticleSystemCreateData oData(a_rcPosition, a_rcDirection, a_bUnk);
    pSystem = (AParticleSystemGeneric *)((TUINT8 *)pSystem + 0x30);
    pSystem->Restart(oData);
    return pSystem;
}

TINT TUnk7F21D4E8::Unk7F21F4C8(TFLOAT a_fDelta)
{
    m_fUnk150 += a_fDelta;
    return 1;
}

TUnkFxNodeE *TUnkFxNodeB::FindE(const TCHAR *a_szName)
{
    TNodeList<TUnkFxNodeE>::Iterator it;
    for (it = m_oListE.Begin(); it != m_oListE.End(); it++) {
        if (it->m_strName.CompareNoCase(a_szName, -1) == 0)
            return it;
    }
    return TNULL;
}

TUnkFxNodeB *TUnk7F21D4E8::Unk7F21D160(const TCHAR *a_szName)
{
    TNodeList<TUnkFxNodeB>::Iterator it;
    for (it = m_oListB24.Begin(); it != m_oListB24.End(); it++) {
        if (it->m_strName.CompareNoCase(a_szName, -1) == 0)
            return it;
    }
    return TNULL;
}

TINT TUnk7F21D4E8::Unk7F21D230(const TCHAR *a_szName)
{
    TNodeList<TUnkFxNodeD>::Iterator it;
    for (it = m_oListD68.Begin(); it != m_oListD68.End(); it++) {
        if (it->m_strName.CompareNoCase(a_szName, -1) == 0)
            return (TINT)it->m_pObj;
    }
    return 0;
}

TUnkFxObjD *TUnk7F21D4E8::Unk7F21D120(TINT a_iIndex)
{
    TNodeList<TUnkFxNodeD>::Iterator it = m_oListD68.Begin();
    for (TINT i = 0; i < a_iIndex; i++)
        it++;
    return it->m_pObj;
}

TUnkFxNodeB *TUnk7F21D4E8::Unk7F21D1F4(TINT a_iIndex)
{
    TNodeList<TUnkFxNodeB>::Iterator it = m_oListB24.Begin();
    for (TINT i = 0; i < a_iIndex; i++)
        it++;
    return it;
}

void TUnk7F21D4E8::Unk7F21D598(TUnkFxNodeC *a_pNode)
{
    a_pNode->m_pObj->V12();
    if (a_pNode->m_pHome)
        a_pNode->m_pHome->InsertHead(a_pNode);
}

TUnkFxObjC *TUnk7F21D4E8::Unk7F21D3C0(const TCHAR *a_szName, const TCHAR *a_szPart)
{
    TUnkFxNodeB *pB = Unk7F21D160(a_szName);
    if (pB && pB->m_oListC.Count() > 0) {
        TUnkFxNodeC *pC = pB->m_oListC.RemoveHead();
        if (!pC)
            return TNULL;
        pC->m_pObj->V11();
        if (a_szPart) {
            TUnkFxNodeE *pE = pB->FindE(a_szPart);
            if (pE)
                pC->m_pObj->V19(pE);
        }
        m_oListC34.InsertTail(pC);
        return pC->m_pObj;
    }
    return TNULL;
}

TUnkFxNodeD *TUnk7F21D4E8::Unk7F21EA54(TUnkFxObjD *a_pObj)
{
    TNodeList<TUnkFxNodeD>::Iterator it;
    for (it = m_oListD68.Begin(); it != m_oListD68.End(); it++) {
        if (it->m_pObj == a_pObj)
            return it;
    }
    return TNULL;
}

// Deletes the list of effects, the library and the list of definitions.
void TUnk7F21D4E8::Unk7F21E78C()
{
    m_oListD68.DeleteAll();
    Unk7F21DC90();
    m_oListB24.DeleteAll();
}

// Takes every running effect back, empties the lists of the library and
// the lists of the definitions.
void TUnk7F21D4E8::Unk7F21DC90()
{
    TNodeList<TUnkFxNodeC>::Iterator it;
    TNodeList<TUnkFxNodeC>::Iterator next;
    for (it = m_oListC34.Begin(); it != m_oListC34.End(); it = next) {
        next = it;
        next++;
        TUnkFxNodeC *pNode = it;
        m_oListC34.Remove(pNode);
        Unk7F21D598(pNode);
    }
    for (it = m_oListC44.Begin(); it != m_oListC44.End(); it = next) {
        next = it;
        next++;
        TUnkFxNodeC *pNode = it;
        m_oListC44.Remove(pNode);
        Unk7F21D598(pNode);
    }
    if (m_oUnk78.m_pValue) {
        for (TINT i = 0; i < m_oListB24.Count(); i++)
            Unk7F21D1F4(i)->m_oListC.RemoveAll();
        if (m_oUnk78.m_pValue)
            delete[] (TUnkFxNodeC *)m_oUnk78.m_pValue;
        m_oUnk78.m_pValue = TNULL;
    }
    m_oListA14.DeleteAll();
}

// Takes every running effect back into its home list.
void TUnk7F21D4E8::Unk7F21FB20()
{
    while (!m_oListC44.IsEmpty())
        Unk7F21D598(m_oListC44.RemoveHead());
    while (!m_oListC34.IsEmpty())
        Unk7F21D598(m_oListC34.RemoveHead());
}

// Steps every running effect by the time gathered since the last call and
// takes the finished ones back into their home lists.
TINT TUnk7F21D4E8::Unk7F21F4E0()
{
    if (m_fUnk150 == 0.0f)
        return 1;
    if (m_oListC34.Count() <= 0) {
        m_fUnk150 = 0.0f;
        return 1;
    }
    TNodeList<TUnkFxNodeC>::Iterator it = m_oListC34.Begin();
    TNodeList<TUnkFxNodeC>::Iterator next;
    for (; it != m_oListC34.End(); it = next) {
        next = it;
        next++;
        if (!it->m_pObj->V13(m_fUnk150)) {
            TUnkFxNodeC *pNode = it;
            m_oListC34.Remove(pNode);
            Unk7F21D598(pNode);
        }
    }
    for (it = m_oListC44.Begin(); it != m_oListC44.End(); it = next) {
        next = it;
        next++;
        if (!it->m_pObj->V13(m_fUnk150)) {
            TUnkFxNodeC *pNode = it;
            m_oListC44.Remove(pNode);
            Unk7F21D598(pNode);
        }
    }
    m_fUnk150 = 0.0f;
    return 1;
}

// A block of a paged particle array: 32 elements.
template <class T>
struct TUnkParticleBlock {
    T m_aData[32];
};

// The fifth kind: 16-byte elements with a constructor, used by no particle
// system in the game (its pages are never read).
struct TUnkParticlePage16 {
    TUnkParticlePage16() {}
    TFLOAT m_afData[4];
};

// The blocks the pools of the paged particle arrays start with: a count
// and one allocation per element type.
extern TINT s_iFloatBlocks __asm__("lbl_80195E04");
extern TUnkParticleBlock<TFLOAT> *s_pFloatBlocks __asm__("lbl_80195E08");
extern TINT s_iVec4Blocks __asm__("lbl_80195E14");
extern TUnkParticleBlock<TVector4> *s_pVec4Blocks __asm__("lbl_80195E18");
extern TINT s_iByteBlocks __asm__("lbl_80195E24");
extern TUnkParticleBlock<TUINT8> *s_pByteBlocks __asm__("lbl_80195E28");
extern TINT s_iColourBlocks __asm__("lbl_80195E34");
extern TUnkParticleBlock<TUINT32> *s_pColourBlocks __asm__("lbl_80195E38");
extern TINT s_iPage16Blocks __asm__("lbl_80195E44");
extern TUnkParticleBlock<TUnkParticlePage16> *s_pPage16Blocks __asm__("lbl_80195E48");
struct TUnkPage16PageSize {
    static TINT sm_iShift __asm__("lbl_80195E4C");
    static TINT sm_iMask __asm__("lbl_80195E50");
};


// The exponent of a_fValue: log2 of a power of two.
static inline TINT GetFloatExponent(TFLOAT a_fValue)
{
    return (*(TINT *)&a_fValue >> 23) - 127;
}

// Not matched (109 lines differ, all from one stack layout difference):
// the original gives each section's float its own stack slot, right after
// that section's Resize parameter; here the five share one (every way of
// writing the bit cast tried gives the shared slot).
TBOOL TUnk7F21D4E8::Unk7F21EAB0()
{
    TINT i;

    s_iFloatBlocks = 300;
    TUnkBlockTable<TFLOAT>::sm_oPool.SetNumElements(300);
    TINT iFloatPage = 32;
    s_pFloatBlocks = new TUnkParticleBlock<TFLOAT>[s_iFloatBlocks];
    for (i = 0; i < s_iFloatBlocks; i++)
        TUnkBlockTable<TFLOAT>::sm_oPool[i] = s_pFloatBlocks[i].m_aData;
    TUnkFloatPageSize::sm_iShift = GetFloatExponent((TFLOAT)iFloatPage);
    TUnkFloatPageSize::sm_iMask = (1 << TUnkFloatPageSize::sm_iShift) - 1;

    s_iVec4Blocks = 500;
    TUnkBlockTable<TVector4>::sm_oPool.SetNumElements(500);
    TINT iVec4Page = 32;
    s_pVec4Blocks = new TUnkParticleBlock<TVector4>[s_iVec4Blocks];
    for (i = 0; i < s_iVec4Blocks; i++)
        TUnkBlockTable<TVector4>::sm_oPool[i] = s_pVec4Blocks[i].m_aData;
    TUnkVec4PageSize::sm_iShift = GetFloatExponent((TFLOAT)iVec4Page);
    TUnkVec4PageSize::sm_iMask = (1 << TUnkVec4PageSize::sm_iShift) - 1;

    s_iByteBlocks = 128;
    TUnkBlockTable<TUINT8>::sm_oPool.SetNumElements(128);
    TINT iBytePage = 32;
    s_pByteBlocks = new TUnkParticleBlock<TUINT8>[s_iByteBlocks];
    for (i = 0; i < s_iByteBlocks; i++)
        TUnkBlockTable<TUINT8>::sm_oPool[i] = s_pByteBlocks[i].m_aData;
    TUnkBytePageSize::sm_iShift = GetFloatExponent((TFLOAT)iBytePage);
    TUnkBytePageSize::sm_iMask = (1 << TUnkBytePageSize::sm_iShift) - 1;

    s_iColourBlocks = 300;
    TUnkBlockTable<TUINT32>::sm_oPool.SetNumElements(300);
    TINT iColourPage = 32;
    s_pColourBlocks = new TUnkParticleBlock<TUINT32>[s_iColourBlocks];
    for (i = 0; i < s_iColourBlocks; i++)
        TUnkBlockTable<TUINT32>::sm_oPool[i] = s_pColourBlocks[i].m_aData;
    TUnkColourPageSize::sm_iShift = GetFloatExponent((TFLOAT)iColourPage);
    TUnkColourPageSize::sm_iMask = (1 << TUnkColourPageSize::sm_iShift) - 1;

    s_iPage16Blocks = 128;
    TUnkBlockTable<TUnkParticlePage16>::sm_oPool.SetNumElements(128);
    TINT iPage16Page = 32;
    s_pPage16Blocks = new TUnkParticleBlock<TUnkParticlePage16>[s_iPage16Blocks];
    for (i = 0; i < s_iPage16Blocks; i++)
        TUnkBlockTable<TUnkParticlePage16>::sm_oPool[i] = s_pPage16Blocks[i].m_aData;
    TUnkPage16PageSize::sm_iShift = GetFloatExponent((TFLOAT)iPage16Page);
    TUnkPage16PageSize::sm_iMask = (1 << TUnkPage16PageSize::sm_iShift) - 1;

    m_oUnk54.m_pValue = new AParticle[1024];
    for (i = 0; i < 1024; i++)
        m_oFreeParticles.InsertTail(&((AParticle *)m_oUnk54.m_pValue)[i]);
    return TTRUE;
}

// Gives everything back: the effects, the particles and the pools' blocks.
// Not matched (30 lines differ): in the particle loop the original keeps
// the head it read for the empty test and removes that one, where
// RemoveHead here reads it again.
void TUnk7F21D4E8::Shutdown()
{
    Unk7F21E78C();
    Unk7F21DC90();
    if (m_oUnk54.m_pValue) {
        while (!m_oFreeParticles.IsEmpty())
            m_oFreeParticles.RemoveHead();
        delete[] (AParticle *)m_oUnk54.m_pValue;
        m_oUnk54.m_pValue = TNULL;
    }
    TUnkBlockTable<TFLOAT>::sm_oPool.FreeData();
    delete[] s_pFloatBlocks;
    s_pFloatBlocks = TNULL;
    s_iFloatBlocks = 0;
    TUnkBlockTable<TVector4>::sm_oPool.FreeData();
    delete[] s_pVec4Blocks;
    s_pVec4Blocks = TNULL;
    s_iVec4Blocks = 0;
    TUnkBlockTable<TUINT8>::sm_oPool.FreeData();
    delete[] s_pByteBlocks;
    s_pByteBlocks = TNULL;
    s_iByteBlocks = 0;
    TUnkBlockTable<TUINT32>::sm_oPool.FreeData();
    delete[] s_pColourBlocks;
    s_pColourBlocks = TNULL;
    s_iColourBlocks = 0;
    TUnkBlockTable<TUnkParticlePage16>::sm_oPool.FreeData();
    delete[] s_pPage16Blocks;
    s_pPage16Blocks = TNULL;
    s_iPage16Blocks = 0;
}

// The batch of the effect drawn with a_pMaterial, with room for
// a_uiVertices more vertices: the effect's own batch while its mesh has
// room, else a fresh mesh (the first free one with at least
// a_uiMinVertices, or the last free one). TNULL when there is none.
TUnk7F221854Batch *TUnk7F21D4E8::Unk7F21E884(TUINT a_uiMinVertices, TUINT a_uiVertices, TUnkFxObjD *a_pMaterial)
{
    TUnk7F221854Batch *pBatch = &Unk7F21EA54(a_pMaterial)->m_oBatch;
    if (pBatch->HasMesh() == TTRUE) {
        if (pBatch->m_pMesh->m_uiMaxVertices - pBatch->m_uiNumVertices >= a_uiVertices)
            return pBatch;
        pBatch->Unk7F21C080();
    }
    if (!pBatch->HasMesh() && m_oListA14.Count() > 0) {
        TUnkFxNodeA *pNode;
        TNodeList<TUnkFxNodeA>::Iterator it = m_oListA14.Begin();
        for (; it != m_oListA14.End(); it++) {
            if (it->m_pMesh->m_uiMaxVertices >= a_uiMinVertices) {
                pNode = m_oListA14.Remove(it);
                m_oListA4.InsertTail(pNode);
                pBatch->Unk7F21BEE4(pNode->m_pMesh, (TMaterial *)a_pMaterial);
                return pBatch;
            }
        }
        pNode = m_oListA14.RemoveTail();
        m_oListA4.InsertTail(pNode);
        pBatch->Unk7F21BEE4(pNode->m_pMesh, (TMaterial *)a_pMaterial);
        return pBatch;
    }
    return TNULL;
}

// Makes the free list of meshes lbl_80195E00 long (one mesh for each
// definition, with its material), then, the first time, the nodes of the
// effects: one for each effect of each library entry, in the entry's list.
// Not matched (193 lines differ, the same code in other registers): the
// original keeps CreatePools' 64 and 96 in saved registers (hoisted out of
// the loop) and the new node in two registers.
void TUnk7F21D4E8::Unk7F21D8F0()
{
    ASysShader *pShader = ASysShader::ms_pSingleton;
    if (m_oListA14.Count() > lbl_80195E00) {
        while (m_oListA14.Count() > lbl_80195E00) {
            TUnkFxNodeA *pNode = m_oListA14.RemoveHead();
            if (pNode)
                delete pNode;
        }
    } else {
        for (TINT i = m_oListA14.Count(); i < lbl_80195E00; i++) {
            TUnkFxNodeA *pNode = new TUnkFxNodeA;
            pNode->m_pMesh = pShader->CreateMesh(TNULL);
            if (pNode->m_pMesh) {
                if (pNode->m_pMesh->CreatePools((ASysMesh::FLAGS)0x64, 64, 96) == TTRUE) {
                    if (i >= m_oListD68.Count())
                        pNode->m_pMesh->m_pMaterial = (TMaterial *)Unk7F21D120(0);
                    else
                        pNode->m_pMesh->m_pMaterial = (TMaterial *)Unk7F21D120(i);
                    m_oListA14.InsertHead(pNode);
                    continue;
                }
                ASysMesh *pMesh = pNode->m_pMesh;
                if (pMesh) {
                    pMesh->Invalidate();
                    pMesh->OnDestroy();
                    delete pMesh;
                }
                pNode->m_pMesh = TNULL;
            }
            delete pNode;
        }
    }
    if (m_oUnk78.m_pValue == TNULL) {
        TINT i;
        TINT iTotal = 0;
        for (i = 0; i < m_oListB24.Count(); i++)
            iTotal += Unk7F21D1F4(i)->m_iObjects;
        m_oUnk78.m_pValue = new TUnkFxNodeC[iTotal];
        TINT iNode = 0;
        for (i = 0; i < m_oListB24.Count(); i++) {
            TUnkFxNodeB *pEntry = Unk7F21D1F4(i);
            if (pEntry->m_iObjects != 0) {
                for (TINT j = 0; j < pEntry->m_iObjects; j++) {
                    TUnkFxNodeC *pNode = &((TUnkFxNodeC *)m_oUnk78.m_pValue)[iNode++];
                    pNode->m_pObj = pEntry->m_ppObjects[j];
                    pNode->m_pObj->V12();
                    pEntry->m_oListC.InsertHead(pNode);
                    pNode->m_pHome = &pEntry->m_oListC;
                }
            }
        }
    }
}

// Turns the quad's half width and half height to face the view and sets
// the four corner offsets of a flat particle from them.
void TUnk7F21D4E8::Unk7F21D60C()
{
    TUnk7F01FCE8::ms_pSingleton->GetUnk4();
    m_vUnk130.Set(0.5f, 0.0f, 0.0f, 1.0f);
    m_vUnk140.Set(0.0f, 0.5f, 0.0f, 1.0f);
    const TMatrix44 &rMatrix = TRenderInterface::ms_pSingleton->GetCurrentContext()->GetViewWorldMatrix();
    TMatrix44::RotateVector(m_vUnk130, rMatrix, m_vUnk130);
    TMatrix44::RotateVector(m_vUnk140, rMatrix, m_vUnk140);
    m_vUnk110 = m_vUnk140 - m_vUnk130;
    m_vUnk120 = m_vUnk140 + m_vUnk130;
    m_vUnkF0 = TVector4::VEC_ZERO - m_vUnk140 - m_vUnk130;
    m_vUnk100 = m_vUnk130 - m_vUnk140;
}

// The update: steps the effects, turns the view's planes around, sets each
// drawn effect's particle count, lets the definitions' effects add to their
// batches and draws those, then moves the new effects to the running list.
void TUnk7F21D4E8::Unk7F21F6E0()
{
    Unk7F21F4E0();
    Unk7F21D60C();
    TRenderContext *pContext = TRenderInterface::ms_pSingleton->GetCurrentContext();
    m_iPlaneCount = 6;
    pContext->GetWorldPlanes((TPlane *)m_avUnk80, 6);
    for (TINT i = 0; i < m_iPlaneCount; i++) {
        TVector4 &rPlane = m_avUnk80[i];
        rPlane.x = -rPlane.x;
        rPlane.y = -rPlane.y;
        rPlane.z = -rPlane.z;
        rPlane.w = -rPlane.w;
    }
    TVector4 vCamera = TUnk7F01FCE8::ms_pSingleton->GetUnk4()->GetMatrix().GetTranslation();
    TFLOAT fFull = lbl_80195DF8;
    TFLOAT fScale = 1.0f / fFull;
    TNodeList<TUnkFxNodeC>::Iterator it;
    for (it = m_oListC34.Begin(); it != m_oListC34.End(); it++) {
        TUnkFxObjC *pObj = it->m_pObj;
        if (!pObj->V8()) {
            pObj->V4(0);
            continue;
        }
        TFLOAT fNear = 1.0f - TVector4::DistanceSq(vCamera, pObj->m_vPosition) * pObj->V6();
        // The count by distance is worked out and then thrown away: every
        // effect gets its most particles (the original keeps the unused
        // conversion's range test).
        TUINT uiCount;
        if (!(fNear < 0.0f)) {
            TFLOAT fRange = pObj->V2() - pObj->V3();
            if (!(fNear < fFull))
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
    TNodeList<TUnkFxNodeD>::Iterator itD;
    TNodeList<TUnkFxNodeC>::Iterator itC;
    for (itD = m_oListD68.Begin(); itD != m_oListD68.End(); itD++) {
        for (itC = m_oListC34.Begin(); itC != m_oListC34.End(); itC++) {
            if (itD->m_pObj == itC->m_pObj->m_pOwner)
                itC->m_pObj->V14();
        }
        if (itD->m_oBatch.HasMesh() == TTRUE)
            itD->m_oBatch.Unk7F21C080();
    }
    m_oListA14.InsertListTail(m_oListA4);
}

AParticle *TUnk7F21D4E8::Unk7F21FC34()
{
    if (m_oFreeParticles.IsEmpty())
        return TNULL;
    return m_oFreeParticles.RemoveHead();
}

void TUnk7F21D4E8::Unk7F21FCEC(AParticle *a_pParticle)
{
    m_oFreeParticles.InsertTail(a_pParticle);
}
