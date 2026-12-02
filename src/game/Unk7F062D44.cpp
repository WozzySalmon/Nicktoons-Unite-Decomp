// Unit 0x7F062D44-0x7F067CF8: the collision world (TUnk801958E8, the list of
// collision objects and its ray casts) and the collision material manager.
#include <new>
#include "game/TUnk801958E8.h"
#include "game/AEntityHash.h"
#include "game/ANTWorldEntity.h"
#include "toshi/TPString8Static.h"
#include "toshi/TUtil.h"
#include "toshi/TModel.h"
#include "toshi/TMath.h"
#include "toshi/TMatrix44.h"

// The collision material names (bit names of the collision flags).
TPString8Static s_strCollisionChar("collision_char");
TPString8Static s_strCollisionWater("collision_water");
TPString8Static s_strCollisionGoo("collision_goo");
TPString8Static s_strCollisionPhase("collision_phase");
TPString8Static s_strCollisionDamage("collision_damage");
TPString8Static s_strCollisionKback("collision_kback");
TPString8Static s_strCollisionKbackdam("collision_kbackdam");
TPString8Static s_strCollisionNopathfind("collision_nopathfind");
TPString8Static s_strCollisionPathonly("collision_pathonly");
TPString8Static s_strCollisionCameraonly("collision_cameraonly");
TPString8Static s_strCollisionNoocclude("collision_noocclude");

TUnk801958E8::TUnk801958E8()
    : m_oList()
{
    ms_pSingleton = this;
}

TUnk801958E8::~TUnk801958E8()
{
    ms_pSingleton = TNULL;
}

TUnk7F068444List::Iterator TUnk7F068444List::Begin() const
{
    Iterator oIterator;
    oIterator.m_pNode = m_oRoot.m_pNext;
    return oIterator;
}

TUnk7F068444List::Iterator TUnk7F068444List::End() const
{
    Iterator oIterator;
    oIterator.m_pNode = const_cast<T2GenericDList::Node *>(&m_oRoot);
    return oIterator;
}

void TUnk7F068444List::PushBack(TUnk7F068444 *a_pItem)
{
    a_pItem->m_oNode.InsertBefore(&m_oRoot);
}

void TUnk801958E8::Unk7F064710(TUnk7F068444 *a_pFilter)
{
    m_oList.PushBack(a_pFilter);
}

// The collision query object the game keeps in lbl_80195910 (0x24c bytes).
// Its members are classes of the collision library that are still the
// original's code, so they are raw storage here and their constructors and
// destructors are called by address.
void Unk7F2545B0(void *a_pThis) __asm__("fn_7F2545B0");
void Unk7F2465C0(void *a_pThis) __asm__("fn_7F2465C0");
void Unk7F2465FC(void *a_pThis, TINT a_iFlags) __asm__("fn_7F2465FC");
void Unk7F25A8CC(void *a_pThis) __asm__("fn_7F25A8CC");
void Unk7F25A924(void *a_pThis, TINT a_iFlags) __asm__("fn_7F25A924");
void Unk7F246828(void *a_pThis) __asm__("fn_7F246828");
void Unk7F246870(void *a_pThis, TINT a_iFlags) __asm__("fn_7F246870");
void Unk7F24F460(void *a_pThis) __asm__("fn_7F24F460");
void Unk7F24F49C(void *a_pThis, TINT a_iFlags) __asm__("fn_7F24F49C");
void Unk7F254618(void *a_pThis, TINT a_iFlags) __asm__("fn_7F254618");

struct TUnk80195910Vec3 {
    TUnk80195910Vec3() {}
    TUnk80195910Vec3(TFLOAT a_fX, TFLOAT a_fY, TFLOAT a_fZ) : m_fX(a_fX), m_fY(a_fY), m_fZ(a_fZ) {}
    TFLOAT m_fX, m_fY, m_fZ;
};

// The base of the three collision settings objects (fn_7F2465C0 builds it).
struct TUnk7F2465C0 {
    TUnk7F2465C0() __asm__("fn_7F2465C0");
    TUINT8 m_aUnk00[0x10];
};

struct TUnk80195910SetA : public TUnk7F2465C0 {
    TUnk80195910SetA() : m_vUnk14(0.0f, 0.0f, 0.0f)
    {
        m_iUnk10 = 0;
        m_fUnk20 = 0.0f;
        m_fUnk24 = 1.1f;
    }
    TINT m_iUnk10;
    TUnk80195910Vec3 m_vUnk14;
    TFLOAT m_fUnk20, m_fUnk24;
};

struct TUnk80195910SetB : public TUnk7F2465C0 {
    TUnk80195910SetB() : m_vUnk14(0.0f, 0.0f, 0.0f), m_vUnk20(0.0f, 0.0f, 0.0f)
    {
        m_fUnk2C = 1.1f;
        m_iUnk10 = 0;
    }
    TINT m_iUnk10;
    TUnk80195910Vec3 m_vUnk14;
    TUnk80195910Vec3 m_vUnk20;
    TFLOAT m_fUnk2C;
};

struct TUnk80195910SetC : public TUnk7F2465C0 {
    TUnk80195910SetC()
    {
        m_iUnk10 = 0;
        m_vUnk14 = TUnk80195910Vec3(0.0f, 0.0f, 0.0f);
        m_vUnk20 = TUnk80195910Vec3(0.0f, 0.0f, 0.0f);
        m_fUnk30 = 1.1f;
        m_fUnk2C = 0.0f;
    }
    TINT m_iUnk10;
    TUnk80195910Vec3 m_vUnk14;
    TUnk80195910Vec3 m_vUnk20;
    TFLOAT m_fUnk2C, m_fUnk30;
};

struct TUnk7F2545B0 {
    TUnk7F2545B0() __asm__("fn_7F2545B0");
    TUINT8 m_aUnk00[0x90];
};
struct TUnk7F25A8CC {
    TUnk7F25A8CC() __asm__("fn_7F25A8CC");
    TUINT8 m_aUnk00[0x44];
};
struct TUnk7F246828 {
    TUnk7F246828() __asm__("fn_7F246828");
    TUINT8 m_aUnk00[0x88];
};
struct TUnk7F24F460 {
    TUnk7F24F460() __asm__("fn_7F24F460");
    TUINT8 m_aUnk00[0x50];
};

class TUnk80195910 : public TUnk7F2545B0 {
public:
    static void *operator new(TUINT) { return TMalloc(0x24c, TNULL, TNULL, -1); }
    TUnk80195910();
    ~TUnk80195910();

    TUnk7F2465C0 m_oUnk90;     // 0x90
    TINT m_iUnkA0;             // 0xA0
    TUnk7F25A8CC m_oUnkA4;   // 0xA4
    TUnk80195910SetA m_oUnkE8; // 0xE8
    TUnk7F246828 m_oUnk110;   // 0x110
    TUnk80195910SetB m_oUnk198; // 0x198
    TUnk7F24F460 m_oUnk1C8;   // 0x1C8
    TUnk80195910SetC m_oUnk218; // 0x218
};

// A collision mesh section: its two members are classes of the collision
// library (still the original's code).
struct TUnk7F24C23C;
struct TUnk7F251EE0 {
    TUnk7F251EE0() __asm__("fn_7F251EE0");
    TBOOL Unk7F251F84(TUnk7F24C23C *a_pSettings) __asm__("fn_7F251F84");
    TUINT8 m_aUnk00[0x14];
};
struct TUnk7F251D94 {
    TUnk7F251D94() __asm__("fn_7F251D94");
    TBOOL Unk7F251EB4(TINT a_iUnk, TINT a_iUnk2) __asm__("fn_7F251EB4");
    TINT m_iUnk0;
    TINT m_iUnk4;
    TINT m_iUnk8;
    TINT m_iUnkC;
};
void Unk7F251F1C(void *a_pThis, TINT a_iFlags) __asm__("fn_7F251F1C");
void Unk7F251DB0(void *a_pThis, TINT a_iFlags) __asm__("fn_7F251DB0");

// The settings object the collision library's build takes (0x1C bytes).
struct TUnk7F24C23C {
    TUnk7F24C23C() __asm__("fn_7F24C23C");
    void *m_pUnk0;
    TINT m_iUnk4;
    TINT m_iUnk8;
    TINT m_iUnkC;
    TINT m_iUnk10;
    TINT m_iUnk14;
    TINT m_iUnk18;
};

class TUnk7F064C68 {
public:
    static void *operator new(TUINT) { return TMalloc(0x50, TNULL, TNULL, -1); }
    TUnk7F064C68();
    virtual ~TUnk7F064C68();
    void Unk7F0650C4() __asm__("fn_7F0650C4");
    TBOOL Unk7F064D8C(TINT a_iIndex, TModel *a_pSource) __asm__("fn_7F064D8C");
    TUnk7F251EE0 *Unk7F067414() __asm__("fn_7F067414");
    void Unk7F065CCC(class TUnk7F067DE0 *a_pList, TVector4 *a_pCentre, TVector4 *a_pExtents, void *a_pPool,
                     TINT a_iMask) __asm__("fn_7F065CCC");
    TBOOL Unk7F065F5C(class TUnk7F067DE0 *a_pList, TVector4 *a_pCentre, TVector4 *a_pExtents, TINT a_iMask,
                      void *a_pFilter) __asm__("fn_7F065F5C");
    TBOOL Unk7F065414(class TUnk7F067DE0 *a_pList, TVector4 *a_pStart, TVector4 *a_pDirection, TFLOAT *a_pfDistance,
                      TINT a_iMask) __asm__("fn_7F065414");
    TBOOL Unk7F0650D0(class TUnk7F067DE0 *a_pList, TVector4 *a_pStart, TVector4 *a_pDirection, TFLOAT *a_pfDistance,
                      struct TUnk7F063540Hits *a_pHits, TINT a_iMask) __asm__("fn_7F0650D0");
    TModelCollisionData *Unk7F06741C() __asm__("fn_7F06741C");

    TVector4 m_vUnk00;       // the bounding sphere's centre
    TFLOAT m_fUnk10;         // and its radius
    TModel *m_pUnk14; // 0x14
    TINT m_iUnk18;
    TUnk7F251EE0 m_oUnk1C;   // 0x1C
    TUnk7F251D94 m_oUnk30;   // 0x30
};

TUnk7F064C68::TUnk7F064C68() : m_pUnk14(TNULL)
{
}

TUnk7F064C68::~TUnk7F064C68()
{
    Unk7F0650C4();
    Unk7F251DB0(&m_oUnk30, 2);
    Unk7F251F1C(&m_oUnk1C, 2);
}

void TUnk7F064C68::Unk7F0650C4()
{
    m_pUnk14 = TNULL;
}

// A fixed array of 0x20 collision mesh sections (vtable lbl_8004FC60).
class TUnk7F067434 {
public:
    TUnk7F067434() __asm__("fn_7F067434");
    virtual ~TUnk7F067434();
    TINT Unk7F067898() __asm__("fn_7F067898");
    TINT Unk7F00FCC8() __asm__("fn_7F00FCC8");
    TUnk7F064C68 **Unk7F067888(TINT a_iIndex) __asm__("fn_7F067888");
    void Unk7F067A7C() __asm__("fn_7F067A7C");
    void Unk7F067AB8(TUnk7F064C68 **a_ppItem) __asm__("fn_7F067AB8");
    TBOOL Unk7F0674F8(TModel *a_pSource) __asm__("fn_7F0674F8");

    TINT m_iCount;                  // 0x0
    TUnk7F064C68 *m_apUnk04[0x20];  // 0x4
    TModel *m_pUnk84;   // 0x84
    TINT m_iUnk88;                  // 0x88
    TINT m_iUnk8C;                  // 0x8C
};

TUnk7F067434::TUnk7F067434()
{
    m_iCount = 0;
    m_pUnk84 = TNULL;
    m_iUnk88 = 0;
    m_iUnk8C = 0;
}

TUnk7F067434::~TUnk7F067434()
{
    TINT iCount = Unk7F00FCC8();
    for (TINT i = 0; i < iCount; i++) {
        TUnk7F064C68 *pItem = m_apUnk04[i];
        if (pItem)
            delete pItem;
    }
    Unk7F067A7C();
}

TINT TUnk7F067434::Unk7F067898()
{
    return m_iCount;
}

TUnk7F064C68 **TUnk7F067434::Unk7F067888(TINT a_iIndex)
{
    return &m_apUnk04[a_iIndex];
}

void TUnk7F067434::Unk7F067A7C()
{
    for (TINT i = 0; i < m_iCount; i++)
        m_apUnk04[i] = TNULL;
    m_iCount = 0;
}

void TUnk7F067434::Unk7F067AB8(TUnk7F064C68 **a_ppItem)
{
    m_apUnk04[m_iCount] = *a_ppItem;
    m_iCount++;
}

extern TUnk80195910 *lbl_80195910 __asm__("lbl_80195910");

TUnk80195910::TUnk80195910()
{
    m_iUnkA0 = -1;
}

TUnk80195910::~TUnk80195910()
{
    Unk7F2465FC(&m_oUnk218, 2);
    Unk7F24F49C(&m_oUnk1C8, 2);
    Unk7F2465FC(&m_oUnk198, 2);
    Unk7F246870(&m_oUnk110, 2);
    Unk7F2465FC(&m_oUnkE8, 2);
    Unk7F25A924(&m_oUnkA4, 2);
    Unk7F2465FC(&m_oUnk90, 2);
    Unk7F254618(this, 2);
}

void Unk7F064D1C()
{
    lbl_80195910 = new TUnk80195910();
}

void Unk7F064D54()
{
    if (lbl_80195910 != TNULL)
        delete lbl_80195910;
    lbl_80195910 = TNULL;
}

TBOOL TUnk7F067434::Unk7F0674F8(TModel *a_pSource)
{
    m_pUnk84 = a_pSource;
    TBOOL bResult = TTRUE;
    TINT iCount = a_pSource->m_iNumCollisionMeshes;
    for (TINT i = 0; i < iCount; i++) {
        TUnk7F064C68 *pSection = new TUnk7F064C68();
        TBOOL bLoaded = pSection->Unk7F064D8C(i, a_pSource);
        bResult = (bResult != 0) & (bLoaded != 0);
        Unk7F067AB8(&pSection);
    }
    if (iCount > 1) {
        m_iUnk88 = iCount;
        m_iUnk8C = 0;
    } else {
        m_iUnk88 = 1;
        m_iUnk8C = 0;
    }
    return bResult;
}

TBOOL TUnk7F064C68::Unk7F064D8C(TINT a_iIndex, TModel *a_pModel)
{
    m_pUnk14 = a_pModel;
    TBOOL bValid = TFALSE;
    m_iUnk18 = a_iIndex;
    TModelCollisionData *pCollision = &a_pModel->m_pCollisionMeshes[a_iIndex];
    if (pCollision->m_uiNumVertices > 0 && pCollision->m_uiNumIndices > 0)
        bValid = TTRUE;
    if (!bValid)
        return TFALSE;

    m_vUnk00.z = 0.0f;
    m_vUnk00.w = 1.0f;
    m_fUnk10 = 3.4028235e38f;
    m_vUnk00.x = 0.0f;
    m_vUnk00.y = 0.0f;
    m_oUnk30.m_iUnk0 = pCollision->m_uiNumIndices / 3;
    m_oUnk30.m_iUnk4 = pCollision->m_uiNumVertices;
    m_oUnk30.Unk7F251EB4((TINT)pCollision->m_pIndices, (TINT)pCollision->m_pVertices);
    TUnk7F24C23C oSettings;
    oSettings.m_pUnk0 = &m_oUnk30;
    oSettings.m_iUnk10 = 0x22;
    TBOOL bBuilt = m_oUnk1C.Unk7F251F84(&oSettings);
    if (!bBuilt)
        return bBuilt;

    TModelCollisionData::CollGroupVector *pGroups = &pCollision->m_vecCollGroups;
    for (TINT i = 0; i < pGroups->Size(); i++) {
        TModelCollisionData::CollGroup *pGroup = &(*pGroups)[i];
        pGroup->uiUnk3 |= 0x27;
        if ((*pGroups)[i].strName == s_strCollisionChar.m_oString) {
            (*pGroups)[i].uiUnk3 &= ~2;
        } else if ((*pGroups)[i].strName == s_strCollisionWater.m_oString
                   || (*pGroups)[i].strName == s_strCollisionGoo.m_oString) {
            (*pGroups)[i].uiUnk3 &= ~1;
            (*pGroups)[i].uiUnk3 &= ~4;
        } else if ((*pGroups)[i].strName == s_strCollisionPhase.m_oString) {
            (*pGroups)[i].uiUnk3 &= ~1;
            (*pGroups)[i].uiUnk3 &= ~2;
            (*pGroups)[i].uiUnk3 &= ~4;
        } else if ((*pGroups)[i].strName == s_strCollisionDamage.m_oString
                   || (*pGroups)[i].strName == s_strCollisionKback.m_oString
                   || (*pGroups)[i].strName == s_strCollisionKbackdam.m_oString) {
            (*pGroups)[i].uiUnk3 &= ~1;
            (*pGroups)[i].uiUnk3 &= ~4;
        } else if ((*pGroups)[i].strName == s_strCollisionNopathfind.m_oString) {
            (*pGroups)[i].uiUnk3 &= ~1;
        } else if ((*pGroups)[i].strName == s_strCollisionPathonly.m_oString) {
            (*pGroups)[i].uiUnk3 &= ~1;
            (*pGroups)[i].uiUnk3 |= 8;
            (*pGroups)[i].uiUnk3 &= ~4;
            (*pGroups)[i].uiUnk3 &= ~2;
        } else if ((*pGroups)[i].strName == s_strCollisionCameraonly.m_oString) {
            (*pGroups)[i].uiUnk3 &= ~4;
            (*pGroups)[i].uiUnk3 &= ~1;
            (*pGroups)[i].uiUnk3 &= ~2;
            (*pGroups)[i].uiUnk3 |= 0x10;
        } else if (pGroup->strName == s_strCollisionNoocclude.m_oString) {
            (*pGroups)[i].uiUnk3 &= ~0x20;
        }
    }
    return bBuilt;
}

TUnk7F251EE0 *TUnk7F064C68::Unk7F067414()
{
    return &m_oUnk1C;
}

TModelCollisionData *TUnk7F064C68::Unk7F06741C()
{
    return &m_pUnk14->m_pCollisionMeshes[m_iUnk18];
}

// A reference count whose reader adds one (called by the section loops).
struct TUnk7F064A34 {
    TINT Unk7F064A34() __asm__("fn_7F064A34");
    TINT m_iUnk0;
};

TINT TUnk7F064A34::Unk7F064A34()
{
    return m_iUnk0 + 1;
}

// A logging stub: it does nothing, but a function with `...` still saves the
// argument registers.
void Unk7F064A40(const TCHAR *a_szFormat, ...) __asm__("fn_7F064A40");

void Unk7F064A40(const TCHAR *a_szFormat, ...)
{
}

TUnk7F063540HitsIterator::TUnk7F063540HitsIterator(TUnk7F063540Hits *a_pHits, TINT a_iIndex)
    : m_iIndex(a_iIndex), m_pHits(a_pHits)
{
}

// An empty record, as the list leaves behind the one it removed.
struct TUnk7F0649HitEmpty : public TUnk7F0649Hit {
    TUnk7F0649HitEmpty()
    {
        m_iUnk0 = 0;
        m_iUnk4 = -1;
        m_iUnk8 = -1;
        m_fUnkC = -1.0f;
        m_iUnk10 = 0;
    }
};

TUnk7F063540HitsIterator TUnk7F063540Hits::Unk7F0675DC(const TUnk7F063540HitsIterator &a_rIterator)
{
    for (TINT i = a_rIterator.m_iIndex; i < m_iCount - 1; i++)
        m_aHits[i] = m_aHits[i + 1];
    TUnk7F0649HitEmpty oEmpty;
    m_aHits[m_iCount - 1] = oEmpty;
    m_iCount--;
    return TUnk7F063540HitsIterator(a_rIterator.m_iIndex, this);
}

// Iterators and counters of the other arrays the unit uses (template copies
// for other element types; each keeps an index and the array).
struct TUnk7F0676D4Iterator {
    TUnk7F0676D4Iterator(void *a_pArray, TINT a_iIndex) __asm__("fn_7F0676D4");
    TINT m_iIndex;
    void *m_pArray;
};

TUnk7F0676D4Iterator::TUnk7F0676D4Iterator(void *a_pArray, TINT a_iIndex)
    : m_iIndex(a_iIndex), m_pArray(a_pArray)
{
}

struct TUnk7F0678A0Iterator {
    TUnk7F0678A0Iterator(void *a_pArray, TINT a_iIndex) __asm__("fn_7F0678A0");
    TINT m_iIndex;
    void *m_pArray;
};

TUnk7F0678A0Iterator::TUnk7F0678A0Iterator(void *a_pArray, TINT a_iIndex)
    : m_iIndex(a_iIndex), m_pArray(a_pArray)
{
}

struct TUnk7F0676CC {
    TINT Unk7F0676CC() __asm__("fn_7F0676CC");
    TINT m_iCount;
};

TINT TUnk7F0676CC::Unk7F0676CC()
{
    return m_iCount;
}

// The iterators over the hit list the ray casts return (see
// TUnk7F0649Iterator in TUnk801958E8.h).
struct TUnk7F0649E0Iterator {
    TUnk7F0649E0Iterator(TUnk7F0649Node *a_pList) __asm__("fn_7F0649E0");
    TINT m_iUnk0;
    TUnk7F0649Node *m_pUnk4;
};

TUnk7F0649E0Iterator::TUnk7F0649E0Iterator(TUnk7F0649Node *a_pList)
    : m_iUnk0(0), m_pUnk4(a_pList)
{
}

struct TUnk7F0649F4Iterator {
    TUnk7F0649F4Iterator(TUnk7F0649Node *a_pList) __asm__("fn_7F0649F4");
    TINT m_iUnk0;
    TUnk7F0649Node *m_pUnk4;
};

TUnk7F0649F4Iterator::TUnk7F0649F4Iterator(TUnk7F0649Node *a_pList)
    : m_iUnk0(a_pList->m_iUnk0), m_pUnk4(a_pList)
{
}

// Two fixed arrays with 0x30-byte elements from 0x10 (template copies; the
// first element type is copied as a block, the second member by member).
struct TUnk7F0676E4Element {
    TUINT8 m_aUnk00[0x30];
};

struct TUnk7F0676E4Array;
struct TUnk7F0676E4Iterator {
    TUnk7F0676E4Iterator(const TUnk7F0676E4Iterator &a_rOther)
        : m_iIndex(a_rOther.m_iIndex), m_pArray(a_rOther.m_pArray)
    {
    }
    TINT m_iIndex;
    TUnk7F0676E4Array *m_pArray;
};

struct TUnk7F0676E4Array {
    void Unk7F0676E4(TINT a_iIndex, TINT a_iCount, TBOOL a_bMove) __asm__("fn_7F0676E4");
    TUnk7F0676E4Iterator Unk7F0677D8(const TUnk7F0676E4Iterator &a_rIterator, const TUnk7F0676E4Element &a_rElement,
                                     TBOOL a_bMove) __asm__("fn_7F0677D8");
    TINT m_iCount;
    TINT m_aUnk04[3];
    TUnk7F0676E4Element m_aElements[1]; // 0x10
};

void TUnk7F0676E4Array::Unk7F0676E4(TINT a_iIndex, TINT a_iCount, TBOOL a_bMove)
{
    if (a_iIndex < m_iCount) {
        if (a_bMove) {
            TUtil::MemMove(&m_aElements[a_iIndex + a_iCount], &m_aElements[a_iIndex], (m_iCount - a_iIndex) * sizeof(TUnk7F0676E4Element));
        } else {
            for (TINT i = m_iCount - 1; i >= a_iIndex; i--)
                m_aElements[i + a_iCount] = m_aElements[i];
        }
    }
    m_iCount += a_iCount;
}

TUnk7F0676E4Iterator TUnk7F0676E4Array::Unk7F0677D8(const TUnk7F0676E4Iterator &a_rIterator, const TUnk7F0676E4Element &a_rElement,
                                                   TBOOL a_bMove)
{
    Unk7F0676E4(a_rIterator.m_iIndex, 1, a_bMove);
    m_aElements[a_rIterator.m_iIndex] = a_rElement;
    return a_rIterator;
}

struct TUnk7F0678B0Element {
    TUnk7F0678B0Element &operator=(const TUnk7F0678B0Element &a_rOther)
    {
        m_iUnk0 = a_rOther.m_iUnk0;
        m_vUnk10 = a_rOther.m_vUnk10;
        m_fUnk20 = a_rOther.m_fUnk20;
        for (TINT i = 0; i < 3; i++)
            m_aUnk24[i] = a_rOther.m_aUnk24[i];
        return *this;
    }
    TINT m_iUnk0;
    TINT m_aUnk04[3];
    TVector4 m_vUnk10;
    TFLOAT m_fUnk20;
    TINT m_aUnk24[3];
};

struct TUnk7F0678B0Array;
struct TUnk7F0678B0Iterator {
    TUnk7F0678B0Iterator(const TUnk7F0678B0Iterator &a_rOther)
        : m_iIndex(a_rOther.m_iIndex), m_pArray(a_rOther.m_pArray)
    {
    }
    TINT m_iIndex;
    TUnk7F0678B0Array *m_pArray;
};

struct TUnk7F0678B0Array {
    void Unk7F0678B0(TINT a_iIndex, TINT a_iCount, TBOOL a_bMove) __asm__("fn_7F0678B0");
    TUnk7F0678B0Iterator Unk7F0679B8(const TUnk7F0678B0Iterator &a_rIterator, const TUnk7F0678B0Element &a_rElement,
                                     TBOOL a_bMove) __asm__("fn_7F0679B8");
    TINT m_iCount;
    TINT m_aUnk04[3];
    TUnk7F0678B0Element m_aElements[1]; // 0x10
};

void TUnk7F0678B0Array::Unk7F0678B0(TINT a_iIndex, TINT a_iCount, TBOOL a_bMove)
{
    if (a_iIndex < m_iCount) {
        if (a_bMove) {
            TUtil::MemMove(&m_aElements[a_iIndex + a_iCount], &m_aElements[a_iIndex], (m_iCount - a_iIndex) * sizeof(TUnk7F0678B0Element));
        } else {
            for (TINT i = m_iCount - 1; i >= a_iIndex; i--)
                m_aElements[i + a_iCount] = m_aElements[i];
        }
    }
    m_iCount += a_iCount;
}

TUnk7F0678B0Iterator TUnk7F0678B0Array::Unk7F0679B8(const TUnk7F0678B0Iterator &a_rIterator, const TUnk7F0678B0Element &a_rElement,
                                                   TBOOL a_bMove)
{
    Unk7F0678B0(a_rIterator.m_iIndex, 1, a_bMove);
    m_aElements[a_rIterator.m_iIndex] = a_rElement;
    return a_rIterator;
}

// The object that tells a collision query which collision objects to skip
// (slot 7 returning 1) and which to accept without the flag test (slot 5).
class TUnk7F062DA0Filter {
public:
    virtual ~TUnk7F062DA0Filter();
    virtual void Unk2();
    virtual void Unk3();
    virtual TBOOL Unk4(void *a_pUnk);
    virtual TBOOL Unk5(TUnk7F068444 *a_pObject);
    virtual void Unk6();
    virtual TBOOL Unk7(TUnk7F068444 *a_pObject);
};

class TUnk7F067DE0;
TBOOL Unk7F068318(TUnk7F067DE0 *a_pList, const TVector4 &a_rStart, TVector4 *a_pBox, TINT a_iType,
                  TUnk7F062DA0Filter *a_pFilter) __asm__("fn_7F068318");
TBOOL Unk7F2913C4(const TVector4 &a_rStart, TVector4 *a_pBox, TVector4 *a_pMin, TVector4 *a_pMax,
                  TINT a_iUnk) __asm__("fn_7F2913C4");

TUnk7F068444 *TUnk801958E8::Unk7F062DA0(const TVector4 &a_rcUnk, void *a_pUnk, void *a_pUnk2,
                                        void *a_pUnk3, TINT a_iUnk, TINT a_iUnk2, TINT a_iUnk3)
{
    TVector4 *pBox = (TVector4 *)a_pUnk;
    TUnk7F068444 *pIgnore = (TUnk7F068444 *)a_pUnk2;
    TUnk7F062DA0Filter *pFilter = (TUnk7F062DA0Filter *)a_pUnk3;
    if (!(a_iUnk & 2)) {
        TUnk7F068444List::Iterator itNode = m_oList.Begin();
        TUnk7F068444List::Iterator itEnd = m_oList.End();
        while (itNode.m_pNode != itEnd.m_pNode) {
            TUnk7F068444 *pNode = (TUnk7F068444 *)itNode.m_pNode;
            if (pIgnore != pNode && !(pFilter && pFilter->Unk7(pNode) == 1)) {
                TBOOL bHit;
                if (pNode->m_pList)
                    bHit = Unk7F068318((TUnk7F067DE0 *)pNode->m_pList, a_rcUnk, pBox, a_iUnk3, pFilter);
                else
                    bHit = Unk7F2913C4(a_rcUnk, pBox, &pNode->m_vUnk10, &pNode->m_vUnk20, 0);
                if (bHit) {
                    TBOOL bMatch = (pNode->m_iUnk38 & a_iUnk2) != 0;
                    if (bMatch || (pFilter && pFilter->Unk5(pNode)))
                        return pNode;
                }
            }
            itNode.m_pNode = itNode.m_pNode->m_pNext;
        }
    }
    if ((a_iUnk & 1) == 0) {
        TFLOAT *pfMax = &pBox->y;
        if (!(pBox->y >= pBox->z))
            pfMax = &pBox->z;
        TFLOAT *pfRadius = &pBox->x;
        if (!(pBox->x >= *pfMax))
            pfRadius = pfMax;
        TUINT32 uiCount;
        AEntityHashResult *pResults = AEntityHash::ms_pSingleton->Unk7F075B94(&a_rcUnk, &uiCount, TNULL, 0, 0x1F4, 0, *pfRadius);
        for (TUINT32 i = 0; i < uiCount; i++) {
            if (a_iUnk & 8) {
                if (pResults[i].m_pEntity->Unk7F084680())
                    continue;
            }
            if (a_iUnk & 0x20) {
                if (pResults[i].m_pEntity->Unk7F0846AC())
                    continue;
            }
            TUnk7F068444 *pObject = pResults[i].m_pEntity->m_pUnk20;
            if (pIgnore == pObject || pObject == TNULL)
                continue;
            TBOOL bSkip = TFALSE;
            if (pFilter)
                bSkip = pFilter->Unk7(pObject) == 1;
            if (bSkip)
                continue;
            TBOOL bHit;
            if (pObject->m_pList)
                bHit = Unk7F068318((TUnk7F067DE0 *)pObject->m_pList, a_rcUnk, pBox, a_iUnk3, pFilter);
            else
                bHit = Unk7F2913C4(a_rcUnk, pBox, &pObject->m_vUnk10, &pObject->m_vUnk20, 0);
            if (bHit) {
                TBOOL bMatch = (pObject->m_iUnk38 & a_iUnk2) != 0;
                if (bMatch || (pFilter && pFilter->Unk5(pObject)))
                    return pObject;
            }
        }
    }
    return TNULL;
}

// The record fn_7F064734 reads: a box (centre at 0x10, extents at 0x20), the
// query flags, the mask and the collision object to ignore.
struct TUnk7F064734Query {
    TUINT8 m_aUnk00[0x10];
    TVector4 m_vUnk10;
    TVector4 m_vUnk20;
    TINT m_iUnk30;           // flags: 1 skips the entity search, 2 the list
    TINT m_iUnk34;           // mask
    TINT m_iUnk38;
    TUnk7F068444 *m_pUnk3C;  // ignored
    AEntityHashCallback *m_pUnk40;
};

// The cache of per-object results (fn_7F0629E0 finds or makes an entry).
struct TUnk7F064734Entry {
    TINT m_iUnk0;
    TUnk7F064A34 m_oUnk4;
};

class TUnk7F064734Cache {
public:
    TUnk7F064734Entry *Unk7F0629E0(TUnk7F068444 *a_pObject) __asm__("fn_7F0629E0");
    void Unk7F062A68(TUnk7F064734Entry *a_pEntry) __asm__("fn_7F062A68");
};

void Unk7F069648(TUnk7F068444 *a_pObject, TVector4 *a_pCentre, TVector4 *a_pExtents, TUnk7F064734Entry *a_pEntry,
                 TINT a_iUnk) __asm__("fn_7F069648");

void TUnk801958E8::Unk7F064734(void *a_pCache, void *a_pQuery, TINT a_iUnk)
{
    TUnk7F064734Cache *pCache = (TUnk7F064734Cache *)a_pCache;
    TUnk7F064734Query *pQuery = (TUnk7F064734Query *)a_pQuery;
    TVector4 *pCentre = &pQuery->m_vUnk10;
    TVector4 *pExtents = &pQuery->m_vUnk20;
    if (!(pQuery->m_iUnk30 & 2)) {
        TUnk7F068444List::Iterator itNode = m_oList.Begin();
        TUnk7F068444List::Iterator itEnd = m_oList.End();
        for (; itNode != itEnd; itNode++) {
            TUnk7F068444 *pNode = (TUnk7F068444 *)itNode.m_pNode;
            if (pQuery->m_pUnk3C != pNode) {
                TBOOL bMask = (pNode->m_iUnk38 & pQuery->m_iUnk34) != 0;
                if (bMask) {
                    TUnk7F064734Entry *pEntry = pCache->Unk7F0629E0(pNode);
                    if (!pEntry)
                        break;
                    Unk7F069648(pNode, pCentre, pExtents, pEntry, a_iUnk);
                    if (pEntry->m_oUnk4.Unk7F064A34() <= 0)
                        pCache->Unk7F062A68(pEntry);
                }
            }
        }
    }
    if ((pQuery->m_iUnk30 & 1) == 0) {
        TFLOAT *pfMax = &pExtents->y;
        if (!(pExtents->y >= pExtents->z))
            pfMax = &pExtents->z;
        TFLOAT *pfRadius = &pExtents->x;
        if (!(pExtents->x >= *pfMax))
            pfRadius = pfMax;
        TUINT32 uiCount;
        AEntityHashResult *pResults = AEntityHash::ms_pSingleton->Unk7F075B94(pCentre, &uiCount, pQuery->m_pUnk40, 0, 0x1F4, 0, *pfRadius * 1.414f);
        for (TUINT32 i = 0; i < uiCount; i++) {
            if (pQuery->m_iUnk30 & 8) {
                if (pResults[i].m_pEntity->Unk7F084680())
                    continue;
            }
            if (pQuery->m_iUnk30 & 0x20) {
                if (pResults[i].m_pEntity->Unk7F0846AC())
                    continue;
            }
            TUnk7F068444 *pObject = pResults[i].m_pEntity->m_pUnk20;
            if (pQuery->m_pUnk3C == pObject || pObject == TNULL)
                continue;
            TBOOL bMask = (pObject->m_iUnk38 & pQuery->m_iUnk34) != 0;
            if (bMask) {
                TUnk7F064734Entry *pEntry = pCache->Unk7F0629E0(pObject);
                if (!pEntry)
                    break;
                Unk7F069648(pObject, pCentre, pExtents, pEntry, a_iUnk);
                if (pEntry->m_oUnk4.Unk7F064A34() <= 0)
                    pCache->Unk7F062A68(pEntry);
            }
        }
    }
}

void *TUnk801958E8::Unk7F063110(const TVector4 &a_rStart, const TVector4 &a_rvFilter,
                                const TVector4 &a_rvDirection, TFLOAT *a_pfDelta,
                                TVector4 *a_pvOut, TFLOAT a_fDistance, TINT *a_piOut,
                                void *a_pIgnored, void *a_pOwner, TINT a_iFlags,
                                TINT a_iMask, TINT a_iUnk)
{
    TUnk7F062DA0Filter *pFilter = (TUnk7F062DA0Filter *)a_pOwner;
    TUnk7F068444 *pIgnored = (TUnk7F068444 *)a_pIgnored;
    TUnk7F068444 *pResult = TNULL;
    TUINT32 uiCount;
    TFLOAT fBest = *a_pfDelta;
    if ((a_iFlags & 1) == 0) {
        TVector4 vBox = a_rvFilter;
        vBox.Add(vBox * fBest);
        TFLOAT *pfMax = &vBox.y;
        if (!(vBox.y >= vBox.z))
            pfMax = &vBox.z;
        TFLOAT *pfRadius = &vBox.x;
        if (!(vBox.x >= *pfMax))
            pfRadius = pfMax;
        AEntityHashResult *pResults = AEntityHash::ms_pSingleton->Unk7F075B94(&a_rStart, &uiCount, TNULL, 0, 0x1F4, 0, *pfRadius);
        for (TUINT32 i = 0; i < uiCount; i++) {
            if (a_iFlags & 8) {
                if (pResults[i].m_pEntity->Unk7F084680())
                    continue;
            }
            if (a_iFlags & 0x20) {
                if (pResults[i].m_pEntity->Unk7F0846AC())
                    continue;
            }
            TUnk7F068444 *pObject = pResults[i].m_pEntity->m_pUnk20;
            if (pIgnored == pObject || pObject == TNULL)
                continue;
            TBOOL bSkip = TFALSE;
            if (pFilter)
                bSkip = pFilter->Unk7(pObject) == 1;
            if (bSkip)
                continue;
            *a_pfDelta = fBest;
            if (pObject->Unk7F068608(a_rStart, (void *)&a_rvFilter, a_rvDirection, a_pfDelta, *a_pvOut,
                                     a_fDistance, (TVector4 *)a_piOut, a_iUnk, (TINT)pFilter)) {
                TBOOL bMask = (pObject->m_iUnk38 & a_iMask) != 0;
                if (bMask) {
                    if (*a_pfDelta >= fBest)
                        continue;
                    fBest = *a_pfDelta;
                    pResult = pObject;
                    if (fBest > 0.0f)
                        continue;
                    *a_pfDelta = 0.0f;
                    return pResult;
                } else if (pFilter) {
                    pFilter->Unk5(pObject);
                }
            }
        }
    }
    if (!(a_iFlags & 2)) {
        TUnk7F068444List::Iterator itNode = m_oList.Begin();
        TUnk7F068444List::Iterator itEnd = m_oList.End();
        for (; itNode != itEnd; itNode++) {
            TUnk7F068444 *pObject = (TUnk7F068444 *)itNode.m_pNode;
            if (pIgnored == pObject)
                continue;
            TBOOL bSkip = TFALSE;
            if (pFilter)
                bSkip = pFilter->Unk7(pObject) == 1;
            if (bSkip)
                continue;
            *a_pfDelta = fBest;
            if (pObject->Unk7F068608(a_rStart, (void *)&a_rvFilter, a_rvDirection, a_pfDelta, *a_pvOut,
                                     a_fDistance, (TVector4 *)a_piOut, a_iUnk, (TINT)pFilter)) {
                TBOOL bMask = (pObject->m_iUnk38 & a_iMask) != 0;
                if (bMask) {
                    if (*a_pfDelta >= fBest)
                        continue;
                    fBest = *a_pfDelta;
                    pResult = pObject;
                    if (fBest > 0.0f)
                        continue;
                    *a_pfDelta = 0.0f;
                    return pResult;
                } else if (pFilter) {
                    pFilter->Unk5(pObject);
                }
            }
        }
    }
    return pResult;
}

TBOOL Unk7F068684(TUnk7F068444 *a_pObject, const TVector4 &a_rStart, const TVector4 &a_rDirection,
                  TFLOAT *a_pfDistance, TINT a_iUnk) __asm__("fn_7F068684");

TUnk7F068444 *TUnk801958E8::Unk7F063D0C(const TVector4 &a_rStart, const TVector4 &a_rDirection,
                                        TFLOAT &a_rDistance, void *a_pFilter, void *a_pCallback,
                                        TINT a_iFlags, TINT a_iMask, TINT a_iUnk)
{
    TUnk7F062DA0Filter *pFilter = (TUnk7F062DA0Filter *)a_pCallback;
    TUnk7F068444 *pIgnored = (TUnk7F068444 *)a_pFilter;
    if (!(a_rDistance > 0.0f))
        return TNULL;
    TFLOAT fBest = a_rDistance;
    TUnk7F068444 *pResult = TNULL;
    TUINT32 uiCount;
    if ((a_iFlags & 1) == 0) {
        TFLOAT fHalf = fBest * 0.5f;
        TVector4 vCentre = a_rStart + a_rDirection * fHalf;
        AEntityHashResult *pResults = AEntityHash::ms_pSingleton->Unk7F075B94(&vCentre, &uiCount, TNULL, 0, 0x1F4, 0, fHalf);
        for (TUINT32 i = 0; i < uiCount; i++) {
            if (a_iFlags & 8) {
                if (pResults[i].m_pEntity->Unk7F084680())
                    continue;
            }
            if (a_iFlags & 0x20) {
                if (pResults[i].m_pEntity->Unk7F0846AC())
                    continue;
            }
            TUnk7F068444 *pObject = pResults[i].m_pEntity->m_pUnk20;
            if (pIgnored == pObject || pObject == TNULL)
                continue;
            TBOOL bSkip = TFALSE;
            if (pFilter)
                bSkip = pFilter->Unk7(pObject) == 1;
            if (bSkip)
                continue;
            a_rDistance = fBest;
            if (Unk7F068684(pObject, a_rStart, a_rDirection, &a_rDistance, a_iUnk)) {
                TBOOL bMask = (pObject->m_iUnk38 & a_iMask) != 0;
                if (bMask) {
                    if (a_rDistance >= fBest)
                        continue;
                    fBest = a_rDistance;
                    pResult = pResults[i].m_pEntity->m_pUnk20;
                    if (fBest > 0.0f)
                        continue;
                    a_rDistance = 0.0f;
                    return pResult;
                } else if (pFilter) {
                    pFilter->Unk5(pObject);
                }
            }
        }
    }
    if (!(a_iFlags & 2)) {
        TUnk7F068444List::Iterator itNode = m_oList.Begin();
        TUnk7F068444List::Iterator itEnd = m_oList.End();
        for (; itNode != itEnd; itNode++) {
            TUnk7F068444 *pObject = (TUnk7F068444 *)itNode.m_pNode;
            a_rDistance = fBest;
            if (pIgnored == pObject)
                continue;
            if (Unk7F068684(pObject, a_rStart, a_rDirection, &a_rDistance, a_iUnk)) {
                TBOOL bMask = (pObject->m_iUnk38 & a_iMask) != 0;
                if (bMask) {
                    if (a_rDistance >= fBest)
                        continue;
                    fBest = a_rDistance;
                    pResult = pObject;
                    if (fBest > 0.0f)
                        continue;
                    a_rDistance = 0.0f;
                    return pResult;
                } else if (pFilter) {
                    pFilter->Unk5(pObject);
                }
            }
        }
    }
    return pResult;
}

TBOOL Unk7F069604(TUnk7F068444 *a_pObject, TVector4 *a_pQuery, TFLOAT *a_pfValue, void *a_pUnk, TINT a_iUnk3,
                  TUnk7F062DA0Filter *a_pFilter) __asm__("fn_7F069604");

TUnk7F068444 *TUnk801958E8::Unk7F064424(TVector4 *a_pQuery, TFLOAT *a_pfValue, void *a_pUnk,
                                        void *a_pIgnored, void *a_pUnk2, TINT a_iUnk1, TINT a_iUnk2,
                                        TINT a_iUnk3)
{
    TUnk7F062DA0Filter *pFilter = (TUnk7F062DA0Filter *)a_pUnk2;
    TUnk7F068444 *pIgnored = (TUnk7F068444 *)a_pIgnored;
    TFLOAT fValue = *a_pfValue;
    if ((a_iUnk1 & 1) == 0) {
        TUINT32 uiCount;
        AEntityHashResult *pResults = AEntityHash::ms_pSingleton->Unk7F075B94(a_pQuery, &uiCount, TNULL, 0, 0x1F4, 0, a_pQuery->w);
        for (TUINT32 i = 0; i < uiCount; i++) {
            if (a_iUnk1 & 8) {
                if (pResults[i].m_pEntity->Unk7F084680())
                    continue;
            }
            if (a_iUnk1 & 0x20) {
                if (pResults[i].m_pEntity->Unk7F0846AC())
                    continue;
            }
            TUnk7F068444 *pObject = pResults[i].m_pEntity->m_pUnk20;
            if (pIgnored == pObject || pObject == TNULL)
                continue;
            TBOOL bSkip = TFALSE;
            if (pFilter)
                bSkip = pFilter->Unk7(pObject) == 1;
            if (bSkip)
                continue;
            *a_pfValue = fValue;
            if (Unk7F069604(pObject, a_pQuery, a_pfValue, a_pUnk, a_iUnk3, pFilter)) {
                TBOOL bMask = (pObject->m_iUnk38 & a_iUnk2) != 0;
                if (bMask)
                    return pObject;
                if (pFilter) {
                    if (pFilter->Unk5(pObject))
                        return pObject;
                }
            }
        }
    }
    if (!(a_iUnk1 & 2)) {
        TUnk7F068444List::Iterator itNode = m_oList.Begin();
        TUnk7F068444List::Iterator itEnd = m_oList.End();
        for (; itNode != itEnd; itNode++) {
            TUnk7F068444 *pObject = (TUnk7F068444 *)itNode.m_pNode;
            if (pIgnored == pObject)
                continue;
            TBOOL bSkip = TFALSE;
            if (pFilter)
                bSkip = pFilter->Unk7(pObject) == 1;
            if (bSkip)
                continue;
            *a_pfValue = fValue;
            if (Unk7F069604(pObject, a_pQuery, a_pfValue, a_pUnk, a_iUnk3, pFilter)) {
                TBOOL bMask = (pObject->m_iUnk38 & a_iUnk2) != 0;
                if (bMask)
                    return pObject;
                if (pFilter) {
                    if (pFilter->Unk5(pObject))
                        return pObject;
                }
            }
        }
    }
    return TNULL;
}

TBOOL Unk7F069444(TUnk7F068444 *a_pObject, const TVector4 &a_rStart, TFLOAT a_fRadius, void *a_pUnk,
                  TFLOAT *a_pfDistance, void *a_pUnk2, TFLOAT a_fExtra, void *a_pUnk3,
                  TUnk7F062DA0Filter *a_pFilter, TINT a_iType) __asm__("fn_7F069444");

TUnk7F068444 *TUnk801958E8::Unk7F0640D8(const TVector4 &a_rStart, TFLOAT a_fRadius, TFLOAT a_fExtra, void *a_pUnk,
                                        TFLOAT *a_pfDistance, void *a_pUnk2, void *a_pUnk3, void *a_pFilter,
                                        void *a_pIgnored, TINT a_iMask, TINT a_iFlags, TINT a_iType)
{
    TUnk7F062DA0Filter *pFilter = (TUnk7F062DA0Filter *)a_pFilter;
    TUnk7F068444 *pIgnored = (TUnk7F068444 *)a_pIgnored;
    TUnk7F068444 *pResult = TNULL;
    TFLOAT fBest = *a_pfDistance;
    TUINT32 uiCount;
    AEntityHashResult *pResults = AEntityHash::ms_pSingleton->Unk7F075B94(&a_rStart, &uiCount, TNULL, 0, 0x1F4, 0, fBest + (a_fRadius + a_fRadius));
    if ((a_iFlags & 1) == 0) {
        for (TUINT32 i = 0; i < uiCount; i++) {
            if (a_iFlags & 0x20) {
                if (pResults[i].m_pEntity->Unk7F0846AC())
                    continue;
            }
            TUnk7F068444 *pObject = pResults[i].m_pEntity->m_pUnk20;
            if (pIgnored == pObject || pObject == TNULL)
                continue;
            TBOOL bSkip = TFALSE;
            if (pFilter)
                bSkip = pFilter->Unk7(pObject) == 1;
            if (bSkip)
                continue;
            *a_pfDistance = fBest;
            if (Unk7F069444(pObject, a_rStart, a_fRadius, a_pUnk, a_pfDistance, a_pUnk2, a_fExtra, a_pUnk3, pFilter, a_iType)) {
                TBOOL bMask = (pObject->m_iUnk38 & a_iMask) != 0;
                if (bMask) {
                    if (*a_pfDistance >= fBest)
                        continue;
                    fBest = *a_pfDistance;
                    pResult = pObject;
                    if (fBest > 0.0f)
                        continue;
                    *a_pfDistance = 0.0f;
                    return pResult;
                } else if (pFilter) {
                    pFilter->Unk5(pObject);
                }
            }
        }
    }
    if (!(a_iFlags & 2)) {
        TUnk7F068444List::Iterator itNode = m_oList.Begin();
        TUnk7F068444List::Iterator itEnd = m_oList.End();
        for (; itNode != itEnd; itNode++) {
            TUnk7F068444 *pObject = (TUnk7F068444 *)itNode.m_pNode;
            if (pIgnored == pObject)
                continue;
            TBOOL bSkip = TFALSE;
            if (pFilter)
                bSkip = pFilter->Unk7(pObject) == 1;
            if (bSkip)
                continue;
            *a_pfDistance = fBest;
            if (Unk7F069444(pObject, a_rStart, a_fRadius, a_pUnk, a_pfDistance, a_pUnk2, a_fExtra, a_pUnk3, pFilter, a_iType)) {
                TBOOL bMask = (pObject->m_iUnk38 & a_iMask) != 0;
                if (bMask) {
                    if (*a_pfDistance >= fBest)
                        continue;
                    fBest = *a_pfDistance;
                    pResult = pObject;
                    if (fBest > 0.0f)
                        continue;
                    *a_pfDistance = 0.0f;
                    return pResult;
                } else if (pFilter) {
                    pFilter->Unk5(pObject);
                }
            }
        }
    }
    return pResult;
}

TBOOL Unk7F0686D8(TUnk7F068444 *a_pObject, const TVector4 &a_rStart, const TVector4 &a_rDirection,
                  TFLOAT *a_pfDistance, void *a_pHits, TINT a_iType) __asm__("fn_7F0686D8");

TUnk7F068444 *TUnk801958E8::Unk7F063540(const TVector4 &a_rStart, const TVector4 &a_rDirection,
                                        const TFLOAT &a_rDistance, void *a_pHits, void *a_pFilter,
                                        void *a_pCallback, TINT a_iUnk3, TINT a_iUnk4, TINT a_iUnk5)
{
    TUnk7F062DA0Filter *pFilter = (TUnk7F062DA0Filter *)a_pCallback;
    TUnk7F068444 *pIgnored = (TUnk7F068444 *)a_pFilter;
    TFLOAT *pfDistance = (TFLOAT *)&a_rDistance;
    TFLOAT fInitial = *pfDistance;
    TFLOAT fBest = fInitial;
    TUnk7F068444 *pResult = TNULL;
    TUINT32 uiCount;
    if ((a_iUnk3 & 1) == 0) {
        TFLOAT fHalf = fInitial * 0.5f;
        TVector4 vCentre = a_rStart + a_rDirection * fHalf;
        AEntityHashResult *pResults = AEntityHash::ms_pSingleton->Unk7F075B94(&vCentre, &uiCount, TNULL, 0, 0x1F4, 0, fHalf);
        for (TUINT32 i = 0; i < uiCount; i++) {
            if (a_iUnk3 & 8) {
                if (pResults[i].m_pEntity->Unk7F084680())
                    continue;
            }
            if (a_iUnk3 & 0x20) {
                if (pResults[i].m_pEntity->Unk7F0846AC())
                    continue;
            }
            TUnk7F068444 *pObject = pResults[i].m_pEntity->m_pUnk20;
            if (pIgnored == pObject || pObject == TNULL)
                continue;
            TBOOL bSkip = TFALSE;
            if (pFilter)
                bSkip = pFilter->Unk7(pObject) == 1;
            if (bSkip)
                continue;
            *pfDistance = fInitial;
            if (Unk7F0686D8(pObject, a_rStart, a_rDirection, pfDistance, a_pHits, a_iUnk5)) {
                TBOOL bMask = (pObject->m_iUnk38 & a_iUnk4) != 0;
                if (bMask || (pFilter && pFilter->Unk5(pObject))) {
                    if (a_pHits == TNULL)
                        return pResults[i].m_pEntity->m_pUnk20;
                    if (*pfDistance >= fBest)
                        continue;
                    fBest = *pfDistance;
                    pResult = pResults[i].m_pEntity->m_pUnk20;
                    if (fBest > 0.0f)
                        continue;
                    *pfDistance = 0.0f;
                    return pResult;
                }
            }
        }
    }
    if (!(a_iUnk3 & 2)) {
        TUnk7F068444List::Iterator itNode = m_oList.Begin();
        TUnk7F068444List::Iterator itEnd = m_oList.End();
        for (; itNode != itEnd; itNode++) {
            TUnk7F068444 *pObject = (TUnk7F068444 *)itNode.m_pNode;
            *pfDistance = fInitial;
            if (pIgnored == pObject)
                continue;
            if (Unk7F0686D8(pObject, a_rStart, a_rDirection, pfDistance, a_pHits, a_iUnk5)) {
                TBOOL bMask = (pObject->m_iUnk38 & a_iUnk4) != 0;
                if (bMask || (pFilter && pFilter->Unk5(pObject))) {
                    if (a_pHits == TNULL)
                        return pObject;
                    if (*pfDistance >= fBest)
                        continue;
                    fBest = *pfDistance;
                    pResult = pObject;
                    if (fBest <= 0.0f) {
                        *pfDistance = 0.0f;
                        return pResult;
                    }
                }
            }
        }
    }
    if (pResult)
        *pfDistance = fBest;
    return pResult;
}

// The hit list the ground tests build on the stack: a count followed by
// 0x100 empty records (each built by the record's constructor).
struct TUnk7F063950Hits {
    TUnk7F063950Hits() : m_iCount(0) {}
    TINT m_iCount;
    TUnk7F0649HitEmpty m_aHits[0x100];
};

TBOOL TUnk801958E8::Unk7F063950(const TFLOAT &a_rDistance, void *a_pFilter, TVector4 *a_pStart,
                                TVector4 *a_pHit, TVector4 *a_pScaled)
{
    TFLOAT *pfDistance = (TFLOAT *)&a_rDistance;
    TFLOAT fInitial = *pfDistance;
    if (fInitial <= 0.0f)
        return TFALSE;
    {
        TUnk7F063950Hits oHits;
        TUnk7F068444 *pHit = ms_pSingleton->Unk7F063540(*a_pStart, TVector4::VEC_POSY, a_rDistance, &oHits, a_pFilter, TNULL,
                                         10, -0xB1, 0x27);
        if (pHit && (TUINT32)(pHit->m_iUnk3C - 1) <= 1U && *pfDistance >= 0.0f) {
            ANTWorldEntity *pEntity = Unk7F069704(pHit);
            TBOOL bGround = pEntity->m_ucUnkB8 & 0x80;
            if (bGround) {
                *a_pHit = *a_pStart + TVector4::VEC_POSY * *pfDistance;
                *a_pScaled = TVector4::VEC_NEGY;
                return TTRUE;
            }
        }
    }
    *pfDistance = fInitial;
    {
        TUnk7F063950Hits oHits;
        TUnk7F068444 *pHit = ms_pSingleton->Unk7F063540(*a_pStart, TVector4::VEC_POSY, a_rDistance, &oHits, a_pFilter, TNULL,
                                         1, -0xB1, 0x27);
        if (pHit) {
            TUnk7F0649Iterator itBegin;
            TUnk7F0649Iterator itEnd;
            Unk7F0649E0(&itBegin, &oHits);
            Unk7F0649F4(&itEnd, &oHits);
            if (itBegin.m_iUnk0 != itEnd.m_iUnk0 || itBegin.m_pUnk4 != itEnd.m_pUnk4) {
                *a_pHit = *a_pStart + TVector4::VEC_POSY * *pfDistance;
                TVector4 vNormal;
                Unk7F067D3C(&vNormal, &((TUnk7F063540Hits *)itBegin.m_pUnk4)->m_aHits[itBegin.m_iUnk0]);
                *a_pScaled = vNormal;
                return TTRUE;
            }
        }
    }
    *pfDistance = fInitial;
    return TFALSE;
}

// How fn_7F0650D0 sees the collision query object in lbl_80195910: the ray
// it fills in, the result flags and the list of triangle hits.
struct TUnk80195910Hit {
    TINT m_iUnk0;       // the triangle
    TFLOAT m_fUnk4;     // where along the ray
    TINT m_aUnk8[2];
};

struct TUnk80195910Query {
    TINT m_iUnk0;            // bit 2: something was hit
    TUINT8 m_aUnk04[0x58];
    void *m_pUnk5C;          // 0x5C
    TUINT8 m_aUnk60[0x24];
    TFLOAT m_fUnk84;         // 0x84: the longest distance
    TINT m_iUnk88;
    TINT m_iUnk8C;
    TUINT8 m_aUnk90[4];
    TINT m_iUnk94;           // 0x94: bytes of hits
    TUnk80195910Hit *m_pUnk98;
};

void Unk7F067DE0Bone(class TUnk7F067DE0 *a_pList, TINT a_iBone, TMatrix44 *a_pOut) __asm__("fn_7F068230");
void Unk7F2546E8(void *a_pQuery, TFLOAT *a_pRay, TUnk7F251EE0 *a_pMesh, TMatrix44 *a_pMatrix, TINT *a_pOut) __asm__("fn_7F2546E8");

TBOOL TUnk7F064C68::Unk7F0650D0(TUnk7F067DE0 *a_pList, TVector4 *a_pStart, TVector4 *a_pDirection,
                                TFLOAT *a_pfDistance, TUnk7F063540Hits *a_pHits, TINT a_iMask)
{
    TMatrix44 oMatrix;
    TModelCollisionData *pCollision = &m_pUnk14->m_pCollisionMeshes[m_iUnk18];
    Unk7F067DE0Bone(a_pList, pCollision->m_iBoneID, &oMatrix);
    TVector4 vCentre = m_vUnk00;
    TMatrix44::TransformVector(vCentre, oMatrix, vCentre);
    TFLOAT fNear;
    TFLOAT fFar;
    if (!TMath::RayVsCircle3D(*(TVector3 *)a_pStart, *(TVector3 *)a_pDirection, *(TVector3 *)&vCentre, m_fUnk10, fNear, fFar))
        return TFALSE;
    if (!(fNear <= *a_pfDistance))
        return TFALSE;

    TBOOL bFound = TTRUE;
    TFLOAT aRay[6] = {a_pStart->x, a_pStart->y, a_pStart->z, a_pDirection->x, a_pDirection->y, a_pDirection->z};
    TUnk80195910Query *pQuery = (TUnk80195910Query *)lbl_80195910;
    pQuery->m_iUnk8C = 0;
    pQuery->m_iUnk88 = 0;
    pQuery->m_pUnk5C = (TUINT8 *)pQuery + 0x90;
    pQuery->m_fUnk84 = *a_pfDistance;
    Unk7F2546E8(lbl_80195910, aRay, Unk7F067414(), &oMatrix, (TINT *)((TUINT8 *)lbl_80195910 + 0xA0));
    if (!(pQuery->m_iUnk0 & 4))
        bFound = TFALSE;
    if (bFound) {
        TModelCollisionData *pGroupData = &m_pUnk14->m_pCollisionMeshes[m_iUnk18];
        TINT iHits = pQuery->m_iUnk94 >> 2;
        TFLOAT fBest = *a_pfDistance;
        TINT iBest = -1;
        TBOOL bHasHits = a_pHits != TNULL;
        for (TINT k = 0; k < iHits; k++) {
            TFLOAT fHit = pQuery->m_pUnk98[k].m_fUnk4;
            TINT iFace = pQuery->m_pUnk98[k].m_iUnk0;
            if (!(fHit >= fBest)) {
                TINT iGroup = pGroupData->Unk7F2A4EE0(iFace);
                TBOOL bMatch = (pGroupData->m_vecCollGroups[iGroup].uiUnk3 & a_iMask) != 0;
                if (bMatch) {
                    fBest = fHit;
                    iBest = iFace;
                }
            }
        }
        if (iBest != -1) {
            if (bHasHits) {
                for (TINT i = 0; i < a_pHits->Unk7F00FCA4(); i++) {
                    if (!(a_pHits->m_aHits[i].m_fUnkC <= fBest)) {
                        TUnk7F063540HitsIterator itHit(a_pHits, i);
                        a_pHits->Unk7F0675DC(itHit);
                    }
                }
            }
        } else {
            bFound = TFALSE;
        }
        if (bHasHits) {
            for (TINT k = 0; k < iHits; k++) {
                TFLOAT fHit = pQuery->m_pUnk98[k].m_fUnk4;
                TINT iGroup = pGroupData->Unk7F2A4EE0(pQuery->m_pUnk98[k].m_iUnk0);
                if (pGroupData->m_vecCollGroups[iGroup].uiUnk3 & a_iMask) {
                    TUnk7F0649Hit *pRecord = a_pHits->Unk7F00FCAC();
                    pRecord->m_iUnk0 = (TINT)a_pList;
                    pRecord->m_iUnk4 = m_iUnk18;
                    pRecord->m_fUnkC = fHit;
                    pRecord->m_iUnk8 = pQuery->m_pUnk98[k].m_iUnk0;
                }
            }
            if (bFound) {
                TUnk7F0649Hit *pRecord = a_pHits->Unk7F00FCAC();
                pRecord->m_iUnk0 = (TINT)a_pList;
                pRecord->m_iUnk8 = iBest;
                pRecord->m_iUnk4 = m_iUnk18;
                pRecord->m_fUnkC = fBest;
            }
        }
        if (bFound)
            *a_pfDistance = fBest;
    }
    return bFound;
}

TBOOL TUnk7F064C68::Unk7F065414(TUnk7F067DE0 *a_pList, TVector4 *a_pStart, TVector4 *a_pDirection,
                                TFLOAT *a_pfDistance, TINT a_iMask)
{
    TMatrix44 oMatrix;
    Unk7F067DE0Bone(a_pList, m_pUnk14->m_pCollisionMeshes[m_iUnk18].m_iBoneID, &oMatrix);
    TVector4 vCentre = m_vUnk00;
    TMatrix44::TransformVector(vCentre, oMatrix, vCentre);
    TFLOAT fNear;
    TFLOAT fFar;
    if (!TMath::RayVsCircle3D(*(TVector3 *)a_pStart, *(TVector3 *)a_pDirection, *(TVector3 *)&vCentre, m_fUnk10, fNear, fFar))
        return TFALSE;
    if (!(fNear <= *a_pfDistance))
        return TFALSE;

    TBOOL bFound = TTRUE;
    TFLOAT aRay[6] = {a_pStart->x, a_pStart->y, a_pStart->z, a_pDirection->x, a_pDirection->y, a_pDirection->z};
    TUnk80195910Query *pQuery = (TUnk80195910Query *)lbl_80195910;
    pQuery->m_iUnk88 = 1;
    pQuery->m_iUnk8C = 0;
    pQuery->m_pUnk5C = (TUINT8 *)pQuery + 0x90;
    pQuery->m_fUnk84 = *a_pfDistance;
    Unk7F2546E8(lbl_80195910, aRay, Unk7F067414(), &oMatrix, (TINT *)((TUINT8 *)lbl_80195910 + 0xA0));
    if (!(((TUnk80195910Query *)lbl_80195910)->m_iUnk0 & 4))
        bFound = TFALSE;
    if (bFound) {
        TModelCollisionData *pGroupData = &m_pUnk14->m_pCollisionMeshes[m_iUnk18];
        TINT iHits = ((TUnk80195910Query *)lbl_80195910)->m_iUnk94 >> 2;
        TFLOAT fBest = *a_pfDistance;
        TINT iBest = -1;
        for (TINT k = 0; k < iHits; k++) {
            TFLOAT fHit = ((TUnk80195910Query *)lbl_80195910)->m_pUnk98[k].m_fUnk4;
            if (!(fHit >= fBest)) {
                TINT iFace = ((TUnk80195910Query *)lbl_80195910)->m_pUnk98[k].m_iUnk0;
                TINT iGroup = pGroupData->Unk7F2A4EE0(iFace);
                TBOOL bMatch = (pGroupData->m_vecCollGroups[iGroup].uiUnk3 & a_iMask) != 0;
                if (bMatch) {
                    fBest = fHit;
                    iBest = iFace;
                }
            }
        }
        if (iBest == -1)
            bFound = TFALSE;
        if (bFound)
            *a_pfDistance = fBest;
    }
    return bFound;
}

// A triangle of a collision mesh as the ray test sees it: three vertices
// at 0x10, 0x1C and 0x28 and an object with a vtable at 0x40.
struct TUnk7F0672DCTriangle {
    TINT m_iUnk0;
    TUINT8 m_aUnk04[0xC];
    TFLOAT m_aVertices[3][3];   // 0x10
    TUINT8 m_aUnk34[0xC];
    TVector4 m_vUnk40;          // the triangle's normal
};

// The array the triangles are kept in (count first, then the pointers).
struct TUnk7F0672DCArray {
    TINT Unk7F064A34() __asm__("fn_7F064A34");
    TUnk7F0672DCTriangle **Unk7F067888(TINT a_iIndex) __asm__("fn_7F067888");
};

struct TUnk7F0672DCSet {
    TINT m_iUnk0;
    TUnk7F0672DCArray m_oArray; // 0x4
};

TBOOL Unk7F2903A0(const TVector4 &a_rOrigin, const TVector4 &a_rDirection, TFLOAT **a_ppVertices,
                  TFLOAT *a_pfOut) __asm__("fn_7F2903A0");

// The ray against a set of triangles: the nearest hit distance is stored.
TBOOL Unk7F0672DC(const TVector4 &a_rOrigin, const TVector4 &a_rDirection, TFLOAT *a_pfDistance,
                  TUnk7F0672DCSet *a_pSet, TUnk7F062DA0Filter *a_pFilter) __asm__("fn_7F0672DC");

TBOOL Unk7F0672DC(const TVector4 &a_rOrigin, const TVector4 &a_rDirection, TFLOAT *a_pfDistance,
                  TUnk7F0672DCSet *a_pSet, TUnk7F062DA0Filter *a_pFilter)
{
    TINT iHits = 0;
    for (TINT i = 0; i < a_pSet->m_oArray.Unk7F064A34(); i++) {
        if ((*a_pSet->m_oArray.Unk7F067888(i))->m_iUnk0 == 0) {
            TUnk7F0672DCTriangle *pTriangle = *a_pSet->m_oArray.Unk7F067888(i);
            TFLOAT *apVertices[3];
            apVertices[0] = pTriangle->m_aVertices[0];
            apVertices[1] = pTriangle->m_aVertices[1];
            apVertices[2] = pTriangle->m_aVertices[2];
            if (a_pFilter && a_pFilter->Unk4(&pTriangle->m_vUnk40))
                continue;
            TFLOAT fHit;
            if (Unk7F2903A0(a_rOrigin, a_rDirection, apVertices, &fHit)) {
                if (!(fHit < 0.0f) && !(fHit >= *a_pfDistance)) {
                    *a_pfDistance = fHit;
                    iHits++;
                }
            }
        }
    }
    return iHits > 0;
}

// The box tests build the box in the 0x110 member of the query object: its
// flags at 0x110, and the faces it found behind a pointer at 0x120.
struct TUnk80195910Faces {
    TINT m_iUnk0;
    TINT m_iCount;
    TINT *m_pItems;
};

struct TUnk80195910Box {
    TUINT8 m_aUnk00[0x110];
    TINT m_iUnk110;
    TUINT8 m_aUnk114[0xC];
    TUnk80195910Faces *m_pUnk120;
};

struct TUnk80195910BoxData {
    TFLOAT m_aCentre[3];
    TFLOAT m_aExtents[3];
};

void Unk7F2468BC(void *a_pBox, void *a_pUnk, TUnk80195910BoxData *a_pData, TUnk7F251EE0 *a_pMesh) __asm__("fn_7F2468BC");
void Unk7F291824(TVector4 *a_pOut, void **a_ppVertices) __asm__("fn_7F291824");

TBOOL TUnk7F064C68::Unk7F065F5C(TUnk7F067DE0 *a_pList, TVector4 *a_pCentre, TVector4 *a_pExtents, TINT a_iMask,
                                void *a_pFilter)
{
    TUnk7F062DA0Filter *pFilter = (TUnk7F062DA0Filter *)a_pFilter;
    TVector4 vCentre;
    TVector4 vExtents;
    TVector4 vNormal;
    TVector4 vWorld;
    TMatrix44 oMatrix;
    Unk7F067DE0Bone(a_pList, m_pUnk14->m_pCollisionMeshes[m_iUnk18].m_iBoneID, &oMatrix);
    TMatrix44 oInverse = oMatrix;
    oInverse.InvertOrthogonal();
    TMatrix44::TransformVector(vCentre, oInverse, *a_pCentre);
    TMatrix44::RotateVector(vExtents, oInverse, *a_pExtents);
    vExtents.Abs4();
    ((TUnk80195910Box *)((TUINT8 *)lbl_80195910 + 0))->m_iUnk110 &= ~3;
    TModelCollisionData *pCollision = &m_pUnk14->m_pCollisionMeshes[m_iUnk18];
    TUnk80195910BoxData oData;
    oData.m_aCentre[0] = vCentre.x;
    oData.m_aCentre[1] = vCentre.y;
    oData.m_aCentre[2] = vCentre.z;
    oData.m_aExtents[0] = vExtents.x;
    oData.m_aExtents[1] = vExtents.y;
    oData.m_aExtents[2] = vExtents.z;
    Unk7F2468BC((TUINT8 *)lbl_80195910 + 0x110, (TUINT8 *)lbl_80195910 + 0x198, &oData, Unk7F067414());
    TUnk80195910Box *pBox = (TUnk80195910Box *)lbl_80195910;
    if (!(pBox->m_iUnk110 & 4))
        return TFALSE;
    TINT iHits = 0;
    TINT iCount = 0;
    if (pBox->m_pUnk120)
        iCount = pBox->m_pUnk120->m_iCount;
    TINT *pFaces = TNULL;
    if (((TUnk80195910Box *)lbl_80195910)->m_pUnk120)
        pFaces = ((TUnk80195910Box *)lbl_80195910)->m_pUnk120->m_pItems;
    for (TINT i = 0; i < iCount; i++) {
        TINT iFace = *pFaces++;
        void *apVertices[3];
        pCollision->Unk7F2A4F5C(iFace, apVertices);
        Unk7F291824(&vNormal, apVertices);
        if (pFilter) {
            TMatrix44::RotateVector(vWorld, oMatrix, vNormal);
            vWorld.Normalise();
            if (pFilter->Unk4(&vWorld))
                continue;
        }
        TINT iGroup = pCollision->Unk7F2A4EE0(iFace);
        if (pCollision->m_vecCollGroups[iGroup].uiUnk3 & a_iMask)
            iHits++;
    }
    return iHits > 0;
}

TUnk7F0672DCTriangle *Unk7F0627AC(void *a_pPool, TINT a_iUnk) __asm__("fn_7F0627AC");

void TUnk7F064C68::Unk7F065CCC(TUnk7F067DE0 *a_pList, TVector4 *a_pCentre, TVector4 *a_pExtents, void *a_pPool,
                               TINT a_iMask)
{
    TVector4 vCentre;
    TVector4 vExtents;
    TMatrix44 oMatrix;
    Unk7F067DE0Bone(a_pList, m_pUnk14->m_pCollisionMeshes[m_iUnk18].m_iBoneID, &oMatrix);
    TMatrix44 oInverse = oMatrix;
    oInverse.InvertOrthogonal();
    TMatrix44::TransformVector(vCentre, oInverse, *a_pCentre);
    TMatrix44::RotateVector(vExtents, oInverse, *a_pExtents);
    vExtents.Abs4();
    ((TUnk80195910Box *)lbl_80195910)->m_iUnk110 &= ~3;
    TModelCollisionData *pCollision = &m_pUnk14->m_pCollisionMeshes[m_iUnk18];
    TUnk80195910BoxData oData;
    oData.m_aCentre[0] = vCentre.x;
    oData.m_aCentre[1] = vCentre.y;
    oData.m_aCentre[2] = vCentre.z;
    oData.m_aExtents[0] = vExtents.x;
    oData.m_aExtents[1] = vExtents.y;
    oData.m_aExtents[2] = vExtents.z;
    Unk7F2468BC((TUINT8 *)lbl_80195910 + 0x110, (TUINT8 *)lbl_80195910 + 0x198, &oData, Unk7F067414());
    TUnk80195910Box *pBox = (TUnk80195910Box *)lbl_80195910;
    if (!(pBox->m_iUnk110 & 4))
        return;
    TINT iCount = 0;
    if (pBox->m_pUnk120)
        iCount = pBox->m_pUnk120->m_iCount;
    TINT *pFaces = TNULL;
    if (((TUnk80195910Box *)lbl_80195910)->m_pUnk120)
        pFaces = ((TUnk80195910Box *)lbl_80195910)->m_pUnk120->m_pItems;
    for (TINT i = 0; i < iCount; i++) {
        TINT iFace = *pFaces++;
        TINT iGroup = pCollision->Unk7F2A4EE0(iFace);
        if (pCollision->m_vecCollGroups[iGroup].uiUnk3 & a_iMask) {
            TUnk7F0672DCTriangle *pTriangle = Unk7F0627AC(a_pPool, 0);
            if (!pTriangle)
                return;
            void *apVertices[3];
            pCollision->Unk7F2A4F5C(iFace, apVertices);
            TVector4 vNormal;
            Unk7F291824(&vNormal, apVertices);
            TMatrix44::TransformVector(*(TVector3 *)pTriangle->m_aVertices[0], oMatrix, *(TVector3 *)apVertices[0]);
            TMatrix44::TransformVector(*(TVector3 *)pTriangle->m_aVertices[1], oMatrix, *(TVector3 *)apVertices[1]);
            TMatrix44::TransformVector(*(TVector3 *)pTriangle->m_aVertices[2], oMatrix, *(TVector3 *)apVertices[2]);
            TMatrix44::TransformVector(pTriangle->m_vUnk40, oMatrix, vNormal);
            pTriangle->m_vUnk40.Normalise();
        }
    }
}
