// Unit 0x7F062D44-0x7F067CF8: the collision world (TUnk801958E8, the list of
// collision objects and its ray casts) and the collision material manager.
#include <new>
#include "game/TUnk801958E8.h"
#include "toshi/TPString8Static.h"

TUnk801958E8::TUnk801958E8()
    : m_oList()
{
    ms_pSingleton = this;
}

TUnk801958E8::~TUnk801958E8()
{
    ms_pSingleton = TNULL;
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
struct TUnk7F251EE0 {
    TUnk7F251EE0() __asm__("fn_7F251EE0");
    TUINT8 m_aUnk00[0x14];
};
struct TUnk7F251D94 {
    TUnk7F251D94() __asm__("fn_7F251D94");
    TUINT8 m_aUnk00[0x10];
};
void Unk7F251F1C(void *a_pThis, TINT a_iFlags) __asm__("fn_7F251F1C");
void Unk7F251DB0(void *a_pThis, TINT a_iFlags) __asm__("fn_7F251DB0");

class TUnk7F064C68 {
public:
    static void *operator new(TUINT) { return TMalloc(0x50, TNULL, TNULL, -1); }
    TUnk7F064C68();
    virtual ~TUnk7F064C68();
    void Unk7F0650C4() __asm__("fn_7F0650C4");

    TUINT8 m_aUnk00[0x14];
    TINT m_iUnk14;           // 0x14
    TUINT8 m_aUnk18[0x4];
    TUnk7F251EE0 m_oUnk1C;   // 0x1C
    TUnk7F251D94 m_oUnk30;   // 0x30
};

TUnk7F064C68::TUnk7F064C68() : m_iUnk14(0)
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
    m_iUnk14 = 0;
}

// A fixed array of 0x20 collision mesh sections (vtable lbl_8004FC60).
class TUnk7F067434 {
public:
    TUnk7F067434();
    virtual ~TUnk7F067434();
    TINT Unk7F067898() __asm__("fn_7F067898");
    TINT Unk7F00FCC8() __asm__("fn_7F00FCC8");
    TUnk7F064C68 **Unk7F067888(TINT a_iIndex) __asm__("fn_7F067888");
    void Unk7F067A7C() __asm__("fn_7F067A7C");
    void Unk7F067AB8(TUnk7F064C68 **a_ppItem) __asm__("fn_7F067AB8");

    TINT m_iCount;                  // 0x0
    TUnk7F064C68 *m_apUnk04[0x20];  // 0x4
    void *m_pUnk84;                 // 0x84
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
