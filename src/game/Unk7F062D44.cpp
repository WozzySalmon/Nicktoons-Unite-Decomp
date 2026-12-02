// Unit 0x7F062D44-0x7F067CF8: the collision world (TUnk801958E8, the list of
// collision objects and its ray casts) and the collision material manager.
#include <new>
#include "game/TUnk801958E8.h"
#include "game/AEntityHash.h"
#include "game/ANTWorldEntity.h"
#include "toshi/TPString8Static.h"
#include "toshi/TUtil.h"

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

// One material of a collision group: the name is a pooled string and the
// flags at 0x20 say how the group's triangles collide.
struct TUnk7F064D8CMaterial {
    TPString8 m_oName;          // 0x0
    TUINT8 m_aUnk04[0x1C];
    TUINT32 m_uiFlags;          // 0x20
};

// The materials of a group: a dynamic array (0x14 bytes, no vtable).
struct TUnk7F064D8CMaterials {
    TINT Unk7F0061FC() __asm__("fn_7F0061FC");
    TINT m_iUnk0;
    TINT m_iUnk4;
    TINT m_iCount;                     // 0x8
    TINT m_iUnkC;
    TUnk7F064D8CMaterial *m_pElements; // 0x10
};

// A group of triangles (0x28 bytes).
struct TUnk7F064D8CGroup {
    TINT m_iUnk0;
    TINT m_iUnk4;
    TINT m_iUnk8;
    TINT m_iUnkC;
    TINT m_iUnk10;
    TUnk7F064D8CMaterials m_oMaterials; // 0x14
};

// The collision data a section is built from: the count of groups at 0xD0
// and their array at 0xD4.
struct TUnk7F064D8CSource {
    TUINT8 m_aUnk00[0xD0];
    TINT m_iUnkD0;                   // 0xD0
    TUnk7F064D8CGroup *m_pUnkD4;     // 0xD4
};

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
    TBOOL Unk7F064D8C(TINT a_iIndex, TUnk7F064D8CSource *a_pSource) __asm__("fn_7F064D8C");
    TUnk7F251EE0 *Unk7F067414() __asm__("fn_7F067414");
    TUnk7F064D8CGroup *Unk7F06741C() __asm__("fn_7F06741C");

    TFLOAT m_fUnk00;
    TFLOAT m_fUnk04;
    TFLOAT m_fUnk08;
    TFLOAT m_fUnk0C;
    TFLOAT m_fUnk10;
    TUnk7F064D8CSource *m_pUnk14; // 0x14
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
    TBOOL Unk7F0674F8(TUnk7F064D8CSource *a_pSource) __asm__("fn_7F0674F8");

    TINT m_iCount;                  // 0x0
    TUnk7F064C68 *m_apUnk04[0x20];  // 0x4
    TUnk7F064D8CSource *m_pUnk84;   // 0x84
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

TBOOL TUnk7F067434::Unk7F0674F8(TUnk7F064D8CSource *a_pSource)
{
    m_pUnk84 = a_pSource;
    TBOOL bResult = TTRUE;
    TINT iCount = a_pSource->m_iUnkD0;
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

TBOOL TUnk7F064C68::Unk7F064D8C(TINT a_iIndex, TUnk7F064D8CSource *a_pSource)
{
    m_pUnk14 = a_pSource;
    TBOOL bValid = TFALSE;
    m_iUnk18 = a_iIndex;
    TUnk7F064D8CGroup *pGroup = &a_pSource->m_pUnkD4[a_iIndex];
    if (pGroup->m_iUnk8 > 0 && pGroup->m_iUnk10 > 0)
        bValid = TTRUE;
    if (!bValid)
        return TFALSE;

    m_fUnk08 = 0.0f;
    m_fUnk0C = 1.0f;
    m_fUnk10 = 3.4028235e38f;
    m_fUnk00 = 0.0f;
    m_fUnk04 = 0.0f;
    m_oUnk30.m_iUnk0 = pGroup->m_iUnk10 / 3;
    m_oUnk30.m_iUnk4 = pGroup->m_iUnk8;
    m_oUnk30.Unk7F251EB4(pGroup->m_iUnkC, pGroup->m_iUnk4);
    TUnk7F24C23C oSettings;
    oSettings.m_pUnk0 = &m_oUnk30;
    oSettings.m_iUnk10 = 0x22;
    TBOOL bBuilt = m_oUnk1C.Unk7F251F84(&oSettings);
    if (!bBuilt)
        return bBuilt;

    TUnk7F064D8CMaterials *pMaterials = &pGroup->m_oMaterials;
    for (TINT i = 0; i < pMaterials->Unk7F0061FC(); i++) {
        TUnk7F064D8CMaterial *pMaterial = &pMaterials->m_pElements[i];
        pMaterial->m_uiFlags |= 0x27;
        if (pMaterials->m_pElements[i].m_oName == s_strCollisionChar.m_oString) {
            pMaterials->m_pElements[i].m_uiFlags &= ~2;
        } else if (pMaterials->m_pElements[i].m_oName == s_strCollisionWater.m_oString
                   || pMaterials->m_pElements[i].m_oName == s_strCollisionGoo.m_oString) {
            pMaterials->m_pElements[i].m_uiFlags &= ~1;
            pMaterials->m_pElements[i].m_uiFlags &= ~4;
        } else if (pMaterials->m_pElements[i].m_oName == s_strCollisionPhase.m_oString) {
            pMaterials->m_pElements[i].m_uiFlags &= ~1;
            pMaterials->m_pElements[i].m_uiFlags &= ~2;
            pMaterials->m_pElements[i].m_uiFlags &= ~4;
        } else if (pMaterials->m_pElements[i].m_oName == s_strCollisionDamage.m_oString
                   || pMaterials->m_pElements[i].m_oName == s_strCollisionKback.m_oString
                   || pMaterials->m_pElements[i].m_oName == s_strCollisionKbackdam.m_oString) {
            pMaterials->m_pElements[i].m_uiFlags &= ~1;
            pMaterials->m_pElements[i].m_uiFlags &= ~4;
        } else if (pMaterials->m_pElements[i].m_oName == s_strCollisionNopathfind.m_oString) {
            pMaterials->m_pElements[i].m_uiFlags &= ~1;
        } else if (pMaterials->m_pElements[i].m_oName == s_strCollisionPathonly.m_oString) {
            pMaterials->m_pElements[i].m_uiFlags &= ~1;
            pMaterials->m_pElements[i].m_uiFlags |= 8;
            pMaterials->m_pElements[i].m_uiFlags &= ~4;
            pMaterials->m_pElements[i].m_uiFlags &= ~2;
        } else if (pMaterials->m_pElements[i].m_oName == s_strCollisionCameraonly.m_oString) {
            pMaterials->m_pElements[i].m_uiFlags &= ~4;
            pMaterials->m_pElements[i].m_uiFlags &= ~1;
            pMaterials->m_pElements[i].m_uiFlags &= ~2;
            pMaterials->m_pElements[i].m_uiFlags |= 0x10;
        } else if (pMaterial->m_oName == s_strCollisionNoocclude.m_oString) {
            pMaterials->m_pElements[i].m_uiFlags &= ~0x20;
        }
    }
    return bBuilt;
}

TUnk7F251EE0 *TUnk7F064C68::Unk7F067414()
{
    return &m_oUnk1C;
}

TUnk7F064D8CGroup *TUnk7F064C68::Unk7F06741C()
{
    return &m_pUnk14->m_pUnkD4[m_iUnk18];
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
    virtual void Unk4();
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
        for (TUINT32 i = 0; i < uiCount; i++, pResults++) {
            if (a_iUnk & 8) {
                if (pResults->m_pEntity->Unk7F084680())
                    continue;
            }
            if (a_iUnk & 0x20) {
                if (pResults->m_pEntity->Unk7F0846AC())
                    continue;
            }
            TUnk7F068444 *pObject = pResults->m_pEntity->m_pUnk20;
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
        for (TUINT32 i = 0; i < uiCount; i++, pResults++) {
            if (pQuery->m_iUnk30 & 8) {
                if (pResults->m_pEntity->Unk7F084680())
                    continue;
            }
            if (pQuery->m_iUnk30 & 0x20) {
                if (pResults->m_pEntity->Unk7F0846AC())
                    continue;
            }
            TUnk7F068444 *pObject = pResults->m_pEntity->m_pUnk20;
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
                                TVector4 *a_pvOut, TINT *a_piOut, void *a_pIgnored,
                                TFLOAT a_fDistance, void *a_pOwner, TINT a_iFlags,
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
        for (TUINT32 i = 0; i < uiCount; i++, pResults++) {
            if (a_iFlags & 8) {
                if (pResults->m_pEntity->Unk7F084680())
                    continue;
            }
            if (a_iFlags & 0x20) {
                if (pResults->m_pEntity->Unk7F0846AC())
                    continue;
            }
            TUnk7F068444 *pObject = pResults->m_pEntity->m_pUnk20;
            if (pIgnored == pObject || pObject == TNULL)
                continue;
            TBOOL bSkip = TFALSE;
            if (pFilter)
                bSkip = pFilter->Unk7(pObject) == 1;
            if (bSkip)
                continue;
            *a_pfDelta = fBest;
            if (pObject->Unk7F068608(a_rStart, (void *)&a_rvFilter, a_rvDirection, a_pfDelta, *a_pvOut,
                                     (TVector4 *)a_piOut, a_iUnk, (TINT)pFilter, a_fDistance)) {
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
                                     (TVector4 *)a_piOut, a_iUnk, (TINT)pFilter, a_fDistance)) {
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
    TFLOAT fBest = a_rDistance;
    if (!(fBest > 0.0f))
        return TNULL;
    TUnk7F068444 *pResult = TNULL;
    TUINT32 uiCount;
    if ((a_iFlags & 1) == 0) {
        TFLOAT fHalf = fBest * 0.5f;
        TVector4 vCentre = a_rStart + a_rDirection * fHalf;
        AEntityHashResult *pResults = AEntityHash::ms_pSingleton->Unk7F075B94(&vCentre, &uiCount, TNULL, 0, 0x1F4, 0, fHalf);
        for (TUINT32 i = 0; i < uiCount; i++, pResults++) {
            if (a_iFlags & 8) {
                if (pResults->m_pEntity->Unk7F084680())
                    continue;
            }
            if (a_iFlags & 0x20) {
                if (pResults->m_pEntity->Unk7F0846AC())
                    continue;
            }
            TUnk7F068444 *pObject = pResults->m_pEntity->m_pUnk20;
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
                    pResult = pResults->m_pEntity->m_pUnk20;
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
        for (TUINT32 i = 0; i < uiCount; i++, pResults++) {
            if (a_iUnk1 & 8) {
                if (pResults->m_pEntity->Unk7F084680())
                    continue;
            }
            if (a_iUnk1 & 0x20) {
                if (pResults->m_pEntity->Unk7F0846AC())
                    continue;
            }
            TUnk7F068444 *pObject = pResults->m_pEntity->m_pUnk20;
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
        for (TUINT32 i = 0; i < uiCount; i++, pResults++) {
            if (a_iFlags & 0x20) {
                if (pResults->m_pEntity->Unk7F0846AC())
                    continue;
            }
            TUnk7F068444 *pObject = pResults->m_pEntity->m_pUnk20;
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
