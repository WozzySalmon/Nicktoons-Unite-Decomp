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


// ---- The particle effect manager (TUnk7F21D4E8) ----

extern TPString8 lbl_80196D10 __asm__("lbl_80196D10");
extern TPString8 lbl_80196DD4 __asm__("lbl_80196DD4");
extern TPString8 lbl_80196CF8 __asm__("lbl_80196CF8");
extern TPString8 lbl_80196B94 __asm__("lbl_80196B94");
extern TPString8 lbl_80196D98 __asm__("lbl_80196D98");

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
class TUnkFxObjA {
public:
    virtual void V0();
    virtual void V1();
    virtual ~TUnkFxObjA();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
};
class TUnkFxNodeA : public TNodeList<TUnkFxNodeA>::TNode {
public:
    ~TUnkFxNodeA();
    TUnkFxObjA *m_pData; // 0xC
};
class TUnkFxNodeC;
// A node with a virtual destructor, 0x1C bytes (vtable pointer at 0x18).
class TUnkFxNodeE : public TNodeList<TUnkFxNodeE>::TNode {
public:
    virtual ~TUnkFxNodeE();
    virtual void V1() = 0;
    virtual void V2();
    TString8 m_strName; // 0xC
};
// An object with its vtable pointer at 0x2C.
class TUnkFxObjF {
public:
    TUINT8 m_aData[0x2C];
    virtual ~TUnkFxObjF();
};
class TUnkFxNodeB : public TNodeList<TUnkFxNodeB>::TNode {
public:
    ~TUnkFxNodeB();
    TUnkFxNodeE *FindE(const TCHAR *a_szName) __asm__("fn_7F21D08C");
    TString8 m_strName;           // 0xC
    TUnkFxObjF **m_ppObjects;     // 0x18
    TINT m_iObjects;              // 0x1C
    TNodeList<TUnkFxNodeC> m_oListC; // 0x20
    TNodeList<TUnkFxNodeE> m_oListE; // 0x30
};
class TUnkFxObjC {
public:
    TUINT8 m_aData[0x2C];
    virtual void V0();
    virtual void V1();
    virtual ~TUnkFxObjC();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19(TUnkFxNodeE *a_pNode);
};
class TUnkFxNodeC : public TNodeList<TUnkFxNodeC>::TNode {
public:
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
class TUnkFxNodeD : public TNodeList<TUnkFxNodeD>::TNode {
public:
    ~TUnkFxNodeD();
    TString8 m_strName;   // 0xC
    TUINT8 m_aData[0x70 - 0xC - sizeof(TString8)];
    TUnkFxObjD *m_pObj;   // 0x70
    TUnkFxRef *m_pRef;    // 0x74
};

TUnkFxNodeA::~TUnkFxNodeA()
{
    TUnkFxObjA *pData = m_pData;
    if (pData) {
        pData->V4();
        pData->V7();
        delete pData;
    }
}

TUnkFxNodeE::~TUnkFxNodeE() {}

void TUnkFxNodeE::V2() {}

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

// The record that sets an effect up (its class is in game/Unk7F22C4AC.cpp,
// 0x3C bytes).
class AParticleSystemCreateData : public TObject {
public:
    AParticleSystemCreateData(const TVector4 &a_rcPosition, const TVector4 &a_rcDirection, TINT a_iUnk)
        __asm__("fn_7F22C5B0");
    virtual ~AParticleSystemCreateData();

    TUINT8 m_aUnk[0x3C - sizeof(TObject)];
};

AParticleSystemGeneric *TUnk7F21D4E8::Unk7F21D4E8(const TPString8 &a_rName, const TVector4 &a_rcPosition,
                                                  const TVector4 &a_rcDirection, TBOOL a_bUnk)
{
    const TCHAR *szType = "ParticleSystemType";
    TUnkFxObjC *pObj = Unk7F21D3C0(szType, (const TCHAR *)*(const TString8 *)a_rName);
    if (pObj == TNULL)
        return TNULL;
    AParticleSystemCreateData oData(a_rcPosition, a_rcDirection, a_bUnk);
    AParticleSystemGeneric *pSystem = (AParticleSystemGeneric *)((TUINT8 *)pObj + 0x30);
    pSystem->Unk7F22CDBC(oData);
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
        if (pC) {
            pC->m_pObj->V11();
            if (a_szPart) {
                TUnkFxNodeE *pE = pB->FindE(a_szPart);
                if (pE)
                    pC->m_pObj->V19(pE);
            }
            m_oListC34.InsertTail(pC);
            return pC->m_pObj;
        }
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
