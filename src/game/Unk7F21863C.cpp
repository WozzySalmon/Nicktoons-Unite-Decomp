// Unit 0x7F21863C-0x7F21FFD0: GUI elements of the front end and sequences
// (the chapter title, the HUD icons) followed by the particle system
// manager.

#include <new>
#include "toshi/TMemory.h"
#include "game/ALoadingScreenState.h"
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

void *Unk7F2ADD64(const TCHAR *a_szName) __asm__("FindFont__16T2GUIFontManagerPCc");
void Unk7F2ADDA4(void *a_pFont) __asm__("ReleaseFont__16T2GUIFontManagerP9T2GUIFont");

// ---- TUnk7F218C84: the chapter title of ASSeqState ----

TUnk7F218C84::TUnk7F218C84()
{
    m_fUnk4C = 0.0f;
    m_pFont = TNULL;
    m_fUnk50 = 0.0f;
    m_pText = TNULL;
}

TUnk7F218C84::~TUnk7F218C84()
{
    if (m_pFont)
        Unk7F2ADDA4(m_pFont);
    if (m_pText) {
        m_pText->RemoveFromParent();
        delete m_pText;
    }
}

void TUnk7F218C84::Render() {}

void TUnk7F218C84::Unk7F218D74(TFLOAT a_fScale)
{
    m_pFont = Unk7F2ADD64("Rekord_16");
    TFLOAT fWidth, fHeight;
    GetDimensions(fWidth, fHeight);
    m_pText = new TUnk7F2AE940();
    Unk7F2AE9D0(m_pText, m_pFont, a_fScale);
    m_pText->m_iUnk3C = -1;
    m_pText->m_iUnk30 = m_pText->m_iUnk2C = 4;
    AddChildTail(m_pText);
}

void TUnk7F218C84::Unk7F218E2C(TINT, TFLOAT a_fUnk, const TWCHAR *a_wszText)
{
    TUnk7F2AE940 *pText = m_pText;
    pText->m_pUnk4C = (void *)a_wszText;
    pText->m_iUnk5C = 1;
    m_fUnk50 = a_fUnk;
}

void TUnk7F218C84::Unk7F218E44(TFLOAT a_fDeltaTime)
{
    if (!(m_fUnk50 <= 0.0f)) {
        m_fUnk4C += a_fDeltaTime;
        if (!(m_fUnk4C <= m_fUnk50))
            Unk7F218E98();
    }
}

void TUnk7F218C84::Unk7F218E98()
{
    m_fUnk50 = 0.0f;
    m_fUnk4C = 0.0f;
}

// ---- TUnk7F21A4EC: the glowing picture with eight icons ----

void Unk7F209E5C(TUnkGUIElement *a_pElement) __asm__("fn_7F209E5C");

TUnk7F21A4EC::TUnk7F21A4EC(TINT a_iIconColour, TINT a_iGlowColour, TINT a_iUnk98, TINT a_iUnkA0,
                           const TCHAR **a_ppNames)
{
    TINT iZero = 0;
    m_iUnk98 = a_iUnk98;
    m_iUnkA0 = a_iUnkA0;
    m_ppUnkA4 = a_ppNames;
    m_fUnkA8 = 1.0f;
    m_iUnkB0 = iZero;
    m_iUnkAC = 1;

    m_pUnk94 = new TUnk7F2AE338();
    m_pUnk94->Unk7F2AE3F0(4);
    m_pUnk94->m_iUnk30 = m_pUnk94->m_iUnk2C = iZero;
    m_pUnk94->m_iUnk3C = -0x81;
    TUnk7F2AECAC *pEntry = Unk7F2AECAC("GreenGlow");
    m_pUnk94->m_pUnk4C = pEntry->m_pUnk18;
    TFLOAT *pUV = m_pUnk94->m_pFloats58;
    pUV[7] = 1.0f;
    pUV[4] = 0.0f;
    pUV[0] = 0.0f;
    pUV[1] = 0.0f;
    pUV[2] = 1.0f;
    pUV[3] = 0.0f;
    pUV[5] = 1.0f;
    pUV[6] = 1.0f;
    AddChildHead(m_pUnk94);

    m_pUnk90 = new TUnk7F2AE338();
    m_pUnk90->Unk7F2AE3F0(8);
    m_pUnk90->m_iUnk3C = a_iGlowColour;
    m_pUnk90->m_iUnk30 = m_pUnk90->m_iUnk2C = iZero;
    AddChildHead(m_pUnk90);

    TINT iOffset = 0;
    TUnk7F2AE338 **ppIcon = m_apIcon;
    for (TINT n = 8; n != 0; n--) {
        ppIcon[8] = (TUnk7F2AE338 *)Unk7F2AECAC(*(const TCHAR **)((TUINT8 *)m_ppUnkA4 + iOffset));
        *ppIcon = new TUnk7F2AE338();
        (*ppIcon)->Unk7F2AE3F0(4);
        (*ppIcon)->m_pUnk4C = ((TUnk7F2AECAC *)ppIcon[8])->m_pUnk18;
        TINT *pValues = (TINT *)(m_ppUnkA4 + 8);
        (*ppIcon)->m_iUnk2C = *(TINT *)((TUINT8 *)pValues + iOffset);
        (*ppIcon)->m_iUnk30 = 4;
        iOffset += 4;
        (*ppIcon)->m_iUnk3C = a_iIconColour;
        AddChildTail(*ppIcon);
        ppIcon++;
    }

    m_pUnk9C = new TUnkGUIElement();
    AddChildTail(m_pUnk9C);
}

void TUnk7F21A4EC::SetColourA(TUINT32 a_uiColour)
{
    for (TINT i = 0; i < 8; i++)
        if (m_apIcon[i])
            m_apIcon[i]->m_iUnk3C = a_uiColour;
}

void TUnk7F21A4EC::SetColourB(TUINT32 a_uiColour)
{
    if (m_pUnk90)
        m_pUnk90->m_iUnk3C = a_uiColour;
}

void TUnk7F21A4EC::Unk7F21B3A4()
{
    if (m_pUnk90)
        Unk7F209E5C(m_pUnk90);
}

void TUnk7F21A4EC::Unk7F21B3D0()
{
    if (m_pUnk94)
        Unk7F209E5C(m_pUnk94);
}

void TUnk7F21A4EC::Unk7F21B3FC()
{
    m_pUnk94->m_uiFlags &= ~1u;
}

TUnk7F21A4EC::~TUnk7F21A4EC()
{
    m_pUnk90->RemoveFromParent();
    delete m_pUnk90;
    m_pUnk94->RemoveFromParent();
    delete m_pUnk94;
    m_pUnk9C->RemoveFromParent();
    delete m_pUnk9C;
    for (TINT i = 0; i < 8; i++) {
        m_apIcon[i]->RemoveFromParent();
        delete m_apIcon[i];
    }
}

void TUnk7F21A4EC::SetShown(TINT a_iShown)
{
    m_iUnkAC = a_iShown;
    if (m_pUnk90)
        m_pUnk90->SetFlag(1, a_iShown);
    if (m_pUnk94)
        m_pUnk94->SetFlag(1, a_iShown);
    if (m_pUnk9C)
        m_pUnk9C->SetFlag(1, a_iShown);
    for (TINT i = 0; i < 8; i++)
        if (m_apIcon[i])
            m_apIcon[i]->SetFlag(1, a_iShown);
}

// ---- TUnk7F21B410: the location icon ----

TUnk7F21B410::TUnk7F21B410(ANTWorldEntity *a_pOwner, const TCHAR *a_szName)
{
    TINT iZero = 0;
    m_pOwner = a_pOwner;
    m_iUnk6C = iZero;
    m_fUnk64 = 1.0f;
    m_fUnk68 = 0.1f;
    m_uiUnk44 = 1;

    m_pFrame = new TUnk7F2AE338();
    m_pFrame->Unk7F2AE3F0(4);
    TUnk7F2AECAC *pFrameEntry = Unk7F2AECAC("LocationIcon");
    m_pFrame->m_pUnk4C = pFrameEntry->m_pUnk18;
    m_pFrame->m_uiFlags &= ~1u;
    AddChildTail(m_pFrame);
    TFLOAT *pUV = m_pFrame->m_pFloats58;
    pUV[0] = pFrameEntry->m_fUnk1C;
    pUV[1] = pFrameEntry->m_fUnk20;
    pUV[2] = pFrameEntry->m_fUnk24;
    pUV[3] = pFrameEntry->m_fUnk28;
    pUV[4] = pFrameEntry->m_fUnk34;
    pUV[5] = pFrameEntry->m_fUnk38;
    pUV[7] = pFrameEntry->m_fUnk30;
    pUV[6] = pFrameEntry->m_fUnk2C;

    TUnk7F2AECAC *pEntry = Unk7F2AECAC(a_szName);
    m_fUnk54 = (TFLOAT)(pEntry->m_iUnk10 - pEntry->m_iUnk08) * 0.6f;
    m_fUnk58 = (TFLOAT)(pEntry->m_iUnk14 - pEntry->m_iUnk0C) * 0.6f;
    m_pIcon = new TUnk7F2AE5C0();
    m_pIcon->Unk7F2AE640(m_fUnk54, m_fUnk58);
    Unk7F2AE710(m_pIcon, pEntry);
    AddChildTail(m_pIcon);

    TVector2 vSize(30.0f, 50.0f);
    m_fUnk60 = vSize.y;
    Unk7F2AC9D8(vSize.y, vSize.y);
    m_iUnk2C = iZero;
    m_iUnk30 = 4;
    Unk7F21B710(0.0f);
    TUnk801956D8::ms_pSingleton->GetRootElement()->AddChildTail(this);
    m_uiFlags &= ~1u;
}

TUnk7F21B410::~TUnk7F21B410()
{
    m_pFrame->RemoveFromParent();
    delete m_pFrame;
    m_pIcon->RemoveFromParent();
    delete m_pIcon;
    RemoveFromParent();
}

void TUnk7F21B410::Render()
{
    TUnkGUIElement::Render();
}

void TUnk7F21B410::Unk7F21BED8(TINT a_iUnk)
{
    m_pFrame->m_iUnk3C = a_iUnk;
}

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

// ---- TUnk7F21863C: the button prompt ----

TUnk7F21863C::~TUnk7F21863C()
{
    if (m_pText) {
        m_pText->RemoveFromParent();
        delete m_pText;
    }
    if (m_pUnkB8) {
        m_pUnkB8->RemoveFromParent();
        delete m_pUnkB8;
    }
}

void TUnk7F21863C::Unk7F218BB4(TINT a_iEnabled)
{
    m_iEnabled = a_iEnabled;
    m_pText->SetFlag(1, a_iEnabled);
    m_fTime = 0.0f;
}

void TUnk7F21863C::Tick(TFLOAT a_fDeltaTime)
{
    if (m_iUnkBC == 0)
        return;
    if (m_iEnabled == 0)
        return;
    m_fTime += a_fDeltaTime;
    if (!(m_fTime <= 0.25f)) {
        m_fTime = 0.0f;
        TFLOAT *pPos = (TFLOAT *)((TUINT8 *)m_pText + 0xC);
        TFLOAT fX = pPos[4];
        TFLOAT fY = pPos[5];
        if (m_iUnkD8 == 0) {
            m_iUnkD8 = 1;
            pPos[4] = fX;
            pPos[5] = fY + 2.0f;
        } else {
            m_iUnkD8 = 0;
            pPos[4] = fX;
            pPos[5] = fY - 2.0f;
        }
    }
}

// Puts the text of the first key bound to command 1 into the prompt.
void TUnk7F21863C::Unk7F218A1C()
{
    m_pText->RemoveFromParent();
    TUnk7F2AE940 *pText = m_pText;
    pText->m_oTransform.m_aVectors[2].y = 0.0f;
    pText->m_oTransform.m_aVectors[1].y = 1.0f;
    pText->m_oTransform.m_aVectors[0].x = 1.0f;
    pText->m_oTransform.m_aVectors[0].y = 0.0f;
    pText->m_oTransform.m_aVectors[1].x = 0.0f;
    pText->m_oTransform.m_aVectors[2].x = 0.0f;
    m_pUnkB8->AddChildTail(m_pText);

    AInputMap *pMap = AInputMapManager::ms_pSingleton->FindMap(
        TPString8::Create(TUnk80196050::GetTPString8Pool(), "FrontEndInputMap"));
    AInputMapManager::ms_pSingleton->PushInputMap(pMap);
    TINT iDoodad = AInputMapManager::ms_pSingleton->Unk7F02D18C(1);
    AInputMapManager::ms_pSingleton->PopInputMap();
    TINT iAction;
    TString16 *pString;
    if (!AInputMapManager::ms_pSingleton->Unk7F02CD4C((AInputMapManager::Doodad)iDoodad, iAction)) {
        pString = &(m_strUnkC8 = "[*not found*]");
    } else {
        pString = &(m_strUnkC8 = (const TWCHAR *)L"");
        *pString += (const TWCHAR *)iAction;
    }
    TUnk801956C0 *pFont = TUnk801956C0::ms_pUnk801956C4;
    pFont->GetWidth(pString->GetString(0), 1.0f);
    Unk7F2AE9D0(m_pText, TUnk801956C0::ms_pUnk801956C4, 1.0f);
    const TWCHAR *pChars = pString->GetString(0);
    m_pText->m_iUnk5C = 1;
    m_pText->m_pUnk4C = (void *)pChars;
}

// ---- TUnk7F219FDC ----

TUnk7F219FDC::~TUnk7F219FDC()
{
    if (m_pUnkD0) {
        m_pUnkD0->RemoveFromParent();
        delete m_pUnkD0;
        m_pUnkD0 = TNULL;
    }
    if (m_pUnkD4) {
        m_pUnkD4->RemoveFromParent();
        delete m_pUnkD4;
        m_pUnkD4 = TNULL;
    }
    if (m_pUnkC8) {
        m_pUnkC8->RemoveFromParent();
        delete m_pUnkC8;
        m_pUnkC8 = TNULL;
    }
    if (m_pUnkCC) {
        m_pUnkCC->RemoveFromParent();
        delete m_pUnkCC;
        m_pUnkCC = TNULL;
    }
    if (m_pUnkC4) {
        m_pUnkC4->RemoveFromParent();
        delete m_pUnkC4;
        m_pUnkC4 = TNULL;
    }
    if (m_pUnkBC) {
        m_pUnkBC->RemoveFromParent();
        delete m_pUnkBC;
        m_pUnkBC = TNULL;
    }
    if (m_pUnkC0) {
        m_pUnkC0->RemoveFromParent();
        delete m_pUnkC0;
        m_pUnkC0 = TNULL;
    }
    if (m_pUnkB4) {
        m_pUnkB4->RemoveFromParent();
        delete m_pUnkB4;
        m_pUnkB4 = TNULL;
    }
    if (m_pUnkB8) {
        m_pUnkB8->RemoveFromParent();
        delete m_pUnkB8;
        m_pUnkB8 = TNULL;
    }
}

void TUnk7F219FDC::Render()
{
    TUnkGUIElement::Render();
}

void TUnk7F219FDC::SetSound(TINT a_iOn)
{
    if (a_iOn == 1) {
        if (m_iSound == -1)
            m_iSound = ASoundManager::ms_pSingleton->Unk7F03CBE8(0xC);
    } else if (m_iSound != -1) {
        ASoundManager::ms_pSingleton->Unk7F03D078(m_iSound);
        m_iSound = -1;
    }
}
