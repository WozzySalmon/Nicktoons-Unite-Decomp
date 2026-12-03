#ifndef GAME_AAPPLICATION_H
#define GAME_AAPPLICATION_H

#include "toshi/TApplication.h"
#include "toshi/TEvent.h"
#include "toshi/TDList.h"
#include "toshi/TString8.h"
#include "toshi/TClass.h"
#include "toshi/TSingleton.h"
#include "game/ARandom.h"
#include "game/TUnk7F05EF50.h"
#include "game/ANickToonsWorldState.h"
#include "toshi/TInputInterface.h"
#include "toshi/T2DList.h"
#include "toshi/TTRB.h"

class AApplication;
class AGameState;

// Classes not identified yet are named after their constructor's address
// (TUnk7F03AE80), or after their instance pointer for singletons. A comment
// "vtable at 0xNN" means GCC 2.95 puts the vtable pointer there, after the data.


class TUnk7F2458BCBase { // vtable at 0x48
public:
    TINT m_unk00[11];
    TINT m_unk2C;
    TINT m_unk30;
    TINT m_unk34[3];
    TUINT m_uiFlags; // 0x40
    TINT m_unk44;
    virtual ~TUnk7F2458BCBase();

    void SetUnk2C30(TINT a_iUnk2C, TINT a_iUnk30)
    {
        m_unk2C = a_iUnk2C;
        m_unk30 = a_iUnk30;
    }
};
class TUnk7F2458BC : public TUnk7F2458BCBase { // 0x460 bytes, at AApplication+0xD0
public:
    TUnk7F2458BC() __asm__("fn_7F2458BC");
    TINT m_unk4C[(0x460 - 0x4C) / 4];
};

class TPString8;
class TUnk7F03AE80Base { // vtable at 0, so the data is in the derived class
public:
    virtual void Unk1();
    virtual void Unk2();
    virtual ~TUnk7F03AE80Base();
    virtual TBOOL Init();
    virtual void Unk5();
    virtual bool IsReady();
    virtual void Unk7();
    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void Unk9();
    virtual void Shutdown();
};
class TUnk7F03AE80 : public TUnk7F03AE80Base { // 0xAAF60 bytes, at AApplication+0x48
public:
    TUnk7F03AE80() __asm__("fn_7F03AE80");
    void Unk7F03D4A4(const TPString8 &a_rName, TFLOAT a_fUnk, TFLOAT a_fUnk2) __asm__("fn_7F03D4A4"); // fn_7F03D4A4
    void Unk7F03FD24(TINT a_iUnk) __asm__("fn_7F03FD24"); // fn_7F03FD24
    void Unk7F040F0C(TINT a_iUnk) __asm__("fn_7F040F0C"); // fn_7F040F0C
    TINT m_unk04[(0xAAF60 - 4) / 4];
};

// Returned by TUnk7F0115C4::GetUnk. A Toshi TObject (GetClass is its first virtual).
class TUnk7F011E50Object {
public:
    TBOOL IsA(TClass *a_pClass) { return GetClass()->IsA(a_pClass); }

    virtual TClass *GetClass();
    virtual void Unk2();
    virtual void Unk3();
    virtual void Unk4();
    virtual void Unk5();
    virtual void Unk6();
    virtual void Unk7();
    virtual void Unk8();
    virtual void Unk9();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual TBOOL Unk14();
};

class TUnk7F0115C4 { // 0x64 bytes, at AApplication+0x58; vtable at 0x60
public:
    TUnk7F0115C4() __asm__("fn_7F0115C4");
    TUnk7F011E50Object *GetUnk() __asm__("fn_7F011E50");      // fn_7F011E50
    // The object at +4 is the current game state: callers of
    // fn_7F011E50 use it with AGameState's fn_7F011158 (ASSeqFade).
    AGameState *GetCurrentState() __asm__("fn_7F011E50");
    TBOOL Init() __asm__("fn_7F0116BC");                     // fn_7F0116BC
    void Update(TFLOAT a_fDeltaTime) __asm__("fn_7F01170C"); // fn_7F01170C
    void Unk7F011918(void *a_pUnk) __asm__("fn_7F011918");   // fn_7F011918
    void Unk7F012120() __asm__("fn_7F012120");               // fn_7F012120
    void Unk7F0117E8() __asm__("fn_7F0117E8");               // fn_7F0117E8
    void Unk7F011E78(const TInputInterface::InputEvent *a_pEvent) __asm__("fn_7F011E78");
    TBOOL Unk7F011F7C(const TInputInterface::InputEvent *a_pEvent) __asm__("fn_7F011F7C");
    void Shutdown() __asm__("fn_7F011FD0");                  // fn_7F011FD0
    static TBOOL IsSingletonCreated() { return ms_pSingleton != TNULL; }
    static TUnk7F0115C4 *ms_pSingleton __asm__("lbl_80195650"); // lbl_80195650

    TINT m_unk00[0x5C / 4];
    AGameState *m_pCurrentState; // 0x5C
    virtual ~TUnk7F0115C4();
};

#include "game/TUnk7F0154C0.h"
#include "game/TUnk7F02FA7C.h"  // at AApplication+0x28
#include "game/TUnk801956B8.h"  // at AApplication+0x2C
class TUnk7F21C7A0 { // 0x160 bytes, at AApplication+0x30
public:
    TUnk7F21C7A0() __asm__("fn_7F21C7A0");
    ~TUnk7F21C7A0();                  // fn_7F21CD4C
    void Unk7F21EAB0() __asm__("fn_7F21EAB0");               // fn_7F21EAB0
    void Shutdown() __asm__("fn_7F21F254");                  // fn_7F21F254
    void Update(TFLOAT a_fDeltaTime) __asm__("fn_7F21F4C8"); // fn_7F21F4C8
    TINT m_unk00[0x160 / 4];
};
class AFreeCamera;
class ACameraHelper;
class TUnk7F01FCE8 : public TSingleton<TUnk7F01FCE8> { // 0x38 bytes, at AApplication+0x34
public:
    TUnk7F01FCE8();
    ~TUnk7F01FCE8();
    TBOOL Init();
    void Shutdown();
    void Update(TFLOAT a_fDeltaTime);
    AFreeCamera *GetUnk4();
    AFreeCamera *GetCamera(TINT a_iIndex);

    AFreeCamera *m_pUnk4;         // 0x4
    AFreeCamera *m_apCameras[4];  // 0x8
    ACameraHelper *m_pUnk18;      // 0x18
    ACameraHelper *m_apUnk1C[4];  // 0x1C
    TString8 m_strUnk2C;          // 0x2C
};
class TUnk7F028A38Base { // vtable at 0, so the data is in the derived class
public:
    virtual void Unk1();
    virtual void Unk2();
    virtual ~TUnk7F028A38Base();
};
class TUnk7F028A38 : public TUnk7F028A38Base { // 0xFC bytes, at AApplication+0x3C
public:
    TUnk7F028A38() __asm__("__16AInputMapManager");
    TINT m_unk04[(0xFC - 4) / 4];
};
class AEntityHash; // 0x16030 bytes, at AApplication+0x44 (game/AEntityHash.h)
class TUnk7F039648 { // 0x38 bytes, at AApplication+0x4C; vtable at 0x34
public:
    TUnk7F039648() __asm__("fn_7F039648");
    // AWeaponGhostFist reads the first eight words as floats.
    TFLOAT m_fUnk00, m_fUnk04, m_fUnk08, m_fUnk0C;
    TFLOAT m_fUnk10, m_fUnk14, m_fUnk18, m_fUnk1C;
    TINT m_unk20[(0x34 - 0x20) / 4];
    virtual ~TUnk7F039648();
};
class AAnimatableObject;
class TUnk7F021D50;

// The 0x10-byte model entries in the "Main" TRB symbol.
class TFile;

class TUnk7F02132C { // 0x20 bytes, at AApplication+0x50
public:
    struct Entry {
        const TCHAR *m_szModel;    // 0x0
        const TCHAR *m_szAnimation; // 0x4
        TFLOAT m_fTime;            // 0x8
        TINT m_iSound;             // 0xC
    };
    struct Data {
        TINT m_iCount;             // 0x0
        Entry m_aEntries[1];       // 0x4, stride 0x10
    };
    static TUnk7F02132C *ms_pSingleton __asm__("lbl_80195678");
    TUnk7F02132C();
    ~TUnk7F02132C();                  // fn_7F021360
    TBOOL Init(const TCHAR *a_szFile); // fn_7F0213B4
    void Shutdown();                  // fn_7F021430
    void Update(TFLOAT a_fDeltaTime); // fn_7F021A80

    void Unk7F021478();
    AAnimatableObject *Unk7F02149C(void *a_pFound, TINT a_iUnk1, TINT a_iUnk2);
    AAnimatableObject *Unk7F021524(const TCHAR *a_szName, TINT a_iUnk1, TINT a_iUnk2);
    void Unk7F0215AC(AAnimatableObject *a_pObject);
    void Unk7F0218E8(void *a_pObject);
    void *Unk7F021938(const TPString8 *a_pName);
    void Unk7F0219C4(TFile *a_pFile, const TCHAR *a_szName);
    void Unk7F021A2C();

    TINT m_iUnk00;                          // 0x0, never read or written
    T2DList<AAnimatableObject> m_oList04; // 0x4: the object's node is at +4
    T2DList<TUnk7F021D50> m_oList0C;      // 0xC
    TINT m_iUnk14;            // 0x14, set from AApplication::SetUnk78
    TTRB *m_pTrb18;           // 0x18
    Data *m_pMain1C; // 0x1C, the TRB symbol "Main"
};
class TUnk7F051598 { // base of TUnk7F0516D4 (constructor fn_7F051598); vtable at 0x20
public:
    TINT m_unk00[8];
    virtual ~TUnk7F051598();
    virtual void Unk2();
    virtual void Unk3();
    virtual void Unk4();
    virtual void Unk5();
    virtual void Unk6();
    virtual void Unk7();
    virtual void Unk8();
    virtual void Unk9();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Update(TFLOAT a_fDeltaTime);
    virtual TBOOL Init();
    virtual void Shutdown();
};
class TUnk7F0516D4 : public TUnk7F051598 { // 0x180 bytes, at AApplication+0x64
public:
    static TUnk7F0516D4 *Create() __asm__("fn_7F0516D4"); // fn_7F0516D4: new TUnk7F0516D4 (constructor fn_7F051708)
    TINT m_unk24[(0x180 - 0x24) / 4];
};
struct TUnk7F240314_C0 {
    TFLOAT m_fUnk0;  // 0x00
    TFLOAT m_fUnk4;  // 0x04
    TUINT8 m_iUnk8;  // 0x08
    TUINT8 m_bUnk9;  // 0x09

    void Unk7F2405E8();
    void Unk7F2408E0(TFLOAT a_fValue);
    void Unk7F2408E8(TFLOAT a_fValue);
    void Unk7F2408F0(TUINT8 a_iValue);
    void Unk7F2408F8(TBOOL a_bValue);
    TUINT8 Unk7F240914();
    TBOOL Unk7F240878();
};
class TUnk7F2402AC { // 0x38 bytes, at AApplication+0x6C; freed without a destructor
public:
    TUnk7F2402AC() { Init(); }
    void Init();
    void Unk7F24091C(TINT16 a_iValue);

    // 0x00..0x07; in a save slot, [1] is shown with text 0x5D, [2] is the
    // level (bit 15 set: none) and bit 0 of [3] hides the percentage.
    // The last level reached: word 2, cleared (and stored back) when bit 15
    // is set.
    TINT16 GetLevel()
    {
        TUINT16 uiLevel = m_aUnk00[2];
        if (uiLevel & 0x8000)
            uiLevel = 0;
        m_aUnk00[2] = uiLevel;
        return uiLevel;
    }

    TUINT16 m_aUnk00[4];
    TUINT8 m_aUnk8[0x10];    // 0x08..0x17: weapon state bytes
    TUINT16 m_aiUnk18[0x10]; // 0x18..0x37: weapon timers
};

// One save-slot record, 0x3C bytes. The state word is at 0x0 (0xC in
// TUnk7F240314_C) and the slot's save data follows it.
class TUnk7F240314_CSlot {
public:
    TINT m_iState;        // 0x0: 0 when empty
    TUnk7F2402AC m_oData; // 0x4..0x3B
};

class TUnk7F240314_C {
public:
    void Unk7F240400();
    // The main menu's save screens reach the slots through this (an inline
    // accessor: indexing m_aSlots directly folds the 0xC offset into the
    // base, not the index).
    TUnk7F240314_CSlot *GetSlot(TINT a_iIndex) { return &m_aSlots[a_iIndex]; }

    TINT m_iUnk0;                   // 0x0
    TUINT m_uiUnk4;                 // 0x4
    TUINT m_uiUnk8;                 // 0x8
    TUnk7F240314_CSlot m_aSlots[3]; // 0xC..0xBF
    TUnk7F240314_C0 m_oUnkC0;        // 0xC0 (0xC bytes: AFB8's screen copies it)
    TUINT8 m_uiUnkCC;                // 0xCC: bits 0 to 2 (the main menu's TUnk7F00A9AC counts them)
};
class TUnk7F240314 { // 0x10 bytes, at AApplication+0x68
public:
    TUnk7F240314(TUINT a_uiAlignment, TUINT a_uiSize, TUINT a_uiDataOffset, TUINT a_uiHeaderSize);
    ~TUnk7F240314();
    void Unk7F240424();
    void Unk7F240448();
    void Unk7F2404AC();
    TBOOL Unk7F2404E0();
    TUINT32 Unk7F240570();
    void Unk7F2405BC(TUnk7F240314 *a_pOther);

    TUINT m_uiSize;             // 0x00
    TUINT m_uiAllocSize;        // 0x04
    TUINT8 *m_pData;            // 0x08
    TUnk7F240314_C *m_pUnkC;    // 0x0C
};

class TUnk7F055728;
class TUnk7F057970;
class TViewport;
class TCameraObject;
class ACamera;
class TMatrix44;
class TVector3;
class TVector2;
class TQuaternion;

// An empty base like TSingleton, whose static is lbl_80195858 (this unit's
// singleton keeps its address name).
class TUnk7F055728Singleton {
public:
    inline TUnk7F055728Singleton();
    inline ~TUnk7F055728Singleton();
};

class TUnk7F055728 : public TUnk7F055728Singleton { // 0x60 bytes, at AApplication+0x24; vtable at 0x5C
public:
    TUnk7F055728() __asm__("fn_7F055728");
    void Update(TFLOAT a_fDeltaTime) __asm__("fn_7F055958"); // fn_7F055958
    TBOOL Init() __asm__("fn_7F055C88");                     // fn_7F055C88
    TBOOL Unk55CD0() __asm__("fn_7F055CD0");                 // fn_7F055CD0
    void Shutdown() __asm__("fn_7F055FC8");                  // fn_7F055FC8
    void Unk7F057484() __asm__("fn_7F057484");
    // Projects a world point from the given camera object to a screen point.
    TBOOL Unk7F056984(void *a_pCamera, TVector4 *a_pPoint, TVector4 *a_pDir) __asm__("fn_7F056984");
    static void Unk7F057580() __asm__("fn_7F057580");
    static void Unk7F057650() __asm__("fn_7F057650");
    void Unk7F05724C() __asm__("fn_7F05724C");
    void Unk7F05633C(TFLOAT a_fDeltaTime) __asm__("fn_7F05633C");
    void Unk7F0566D0(TINT a_iUnk, TFLOAT a_fDeltaTime) __asm__("fn_7F0566D0");
    static void Unk7F0574E4(const TCHAR *a_szPath) __asm__("fn_7F0574E4");
    static void Unk7F0578B0() __asm__("fn_7F0578B0");
    void Unk7F055888() __asm__("fn_7F055888");
    void Unk7F055F20(const TCHAR *a_szUnk) __asm__("fn_7F055F20");
    void Unk7F055F70() __asm__("fn_7F055F70");
    void Unk7F056314() __asm__("fn_7F056314");
    void Unk7F0567A8(TFLOAT a_fDeltaTime) __asm__("fn_7F0567A8");
    void Unk7F05680C(const TMatrix44 *a_pMatrix, ACamera *a_pCamera) __asm__("fn_7F05680C");
    void Unk7F0568A8(TVector3 *a_pPoint) __asm__("fn_7F0568A8");
    void Unk7F05708C(ACamera *a_pCamera, const TVector2 *a_pScreen, TVector3 *a_pOrigin, TVector3 *a_pDir)
        __asm__("fn_7F05708C");
    void Unk7F0570F4(const TVector3 *a_pPos, const TQuaternion *a_pRot, const TVector2 *a_pScreen,
                     TVector3 *a_pOrigin, TVector3 *a_pDir) __asm__("fn_7F0570F4");
    void Unk7F056808(TFLOAT a_fDeltaTime) __asm__("fn_7F056808");
    void Unk7F056888(TFLOAT *a_pOut) __asm__("fn_7F056888");
    TBOOL Unk7F056AE4(TVector4 *a_pUnk1, TVector4 *a_pUnk2) __asm__("fn_7F056AE4");
    TBOOL Unk7F056B20(TVector4 *a_pUnk1, TVector4 *a_pUnk2, TFLOAT a_fUnk1, TFLOAT a_fUnk2, TFLOAT a_fUnk3,
                      TFLOAT a_fUnk4) __asm__("fn_7F056B20");
    static TUnk7F055728 *ms_pSingleton __asm__("lbl_80195858");
    TINT m_iUnk04;
    TViewport *m_pUnk8;     // 0x08
    TCameraObject *m_pUnkC; // 0x0C
    TViewport *m_pUnk10; // 0x10
    TFLOAT m_fUnk14; // 0x14: the far fog distance (game/ASysShaderHAL.cpp)
    TINT m_iUnk18;
    TINT m_iUnk1C;
    TINT m_iUnk20;
    TINT m_iUnk24;
    TINT m_unk28[2];
    TINT m_iUnk30;
    TGenericEmitter m_oEmitter; // 0x34
    TGenericDList m_oList;      // 0x40
    void *m_pUnk48; // 0x48: a block freed at shutdown
    TUnk7F057970 *m_pUnk4C; // 0x4C: the 0x1B0-byte object
    TBOOL m_bUnk50; // 0x50: TFALSE while a movie plays (the front end's movie states)
    TINT m_iUnk54;
    TINT m_iUnk58; // 0x58: the front end's question dialog sets it to 1 when answered
    virtual ~TUnk7F055728();
};

inline TUnk7F055728Singleton::TUnk7F055728Singleton() { TUnk7F055728::ms_pSingleton = static_cast<TUnk7F055728 *>(this); }
inline TUnk7F055728Singleton::~TUnk7F055728Singleton() { TUnk7F055728::ms_pSingleton = TNULL; }

class TUnk7F035CA8 { // 0xDC bytes, at AApplication+0x5C; vtable at 0xD8
public:
    TUnk7F035CA8() __asm__("fn_7F035CA8");
    TBOOL Init() __asm__("fn_7F035F98");                     // fn_7F035F98
    void Update(TFLOAT a_fDeltaTime) __asm__("fn_7F03658C"); // fn_7F03658C
    void Unk7F0363EC() __asm__("fn_7F0363EC");               // fn_7F0363EC
    void Shutdown() __asm__("fn_7F0366D4");                  // fn_7F0366D4
    TINT m_unk00[13];
    TINT m_unk34;
    TINT m_unk38[(0xD8 - 0x38) / 4];
    virtual ~TUnk7F035CA8();
};

// The loading icon (code in game/Unk7F013380.cpp): a black picture over the
// whole screen and a spinning "LoadIcon.tga" picture in the corner.
class TUnk7F2AE5C0;
class TUnk7F013380 { // 0x18 bytes, at AApplication+0x20 until InitApp has run; vtable at 0x14
public:
    TUnk7F013380() __asm__("fn_7F013380");
    TBOOL Update(TFLOAT a_fDeltaTime) __asm__("fn_7F01361C"); // fn_7F01361C
    TUnk7F2AE5C0 *m_pBackground; // 0x0
    TUnk7F2AE5C0 *m_pIcon;       // 0x4
    TINT m_iFrame;               // 0x8: Update's frame count
    TINT m_iUnk0C;               // 0xC: the "LoadIcon.ttl" texture library
    void *m_pMaterial;           // 0x10: the "LoadIcon.tga" material
    virtual ~TUnk7F013380();
};

// The game's application class. The one instance is g_oTheApp (0x800E85B8).
class AApplication : public TApplication {
public:
    AApplication();
    virtual ~AApplication();
    virtual TBOOL OnCreate(TINT argc, TCHAR **argv);
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual TBOOL OnDestroy();

    void InitApp();                                 // fn_7F004424
    void ParseCommandLine(TINT argc, TCHAR **argv); // fn_7F005B50
    TBOOL CreateUnk59C4();                          // fn_7F0059C4
    TBOOL CreateUnk5A60();                          // fn_7F005A60

    void Shutdown(TBOOL a_bUnk);
    void SetUnk74(TINT a_iUnk);
    void SetUnk78(TINT a_iUnk);
    void SetUnk7C(TINT a_iUnk);
    TBOOL IsUnkReady();
    void SetUnkD0Flag(TINT a_iEnable);
    TBOOL GetUnkD0Flag();

    TBOOL CallbackAB4();
    TBOOL CallbackABC();
    void CallbackAF8();
    static TBOOL OnUnk7CEvent(AApplication *a_pApp, void *a_pUnk, bool *a_pData);
    static TBOOL InitialiseClassCallback(TClass *a_pClass, void *a_pData);

    TINT m_unk1C;
    TUnk7F013380 *m_pUnk20;
    TUnk7F055728 *m_pUnk24;
    TUnk7F02FA7C *m_pUnk28;
    TUnk801956B8 *m_pUnk2C;
    TUnk7F21C7A0 *m_pUnk30;
    TUnk7F01FCE8 *m_pUnk34;
    ARandom *m_pRandom;
    TUnk7F028A38 *m_pUnk3C;
    TUnk7F05EF50 *m_pUnk40;
    AEntityHash *m_pUnk44;
    TUnk7F03AE80 *m_pUnk48;
    TUnk7F039648 *m_pUnk4C;
    TUnk7F02132C *m_pUnk50;
    TUnk7F0154C0 *m_pUnk54;
    TUnk7F0115C4 *m_pUnk58;
    TUnk7F035CA8 *m_pUnk5C;
    TUnk801956A0 *m_pUnk60;
    TUnk7F0516D4 *m_pUnk64;
    TUnk7F240314 *m_pUnk68;
    TUnk7F2402AC *m_pUnk6C;
    TINT m_unk70;
    TINT m_unk74, m_unk78, m_unk7C;
    TFLOAT m_unk80;  // the longest frame time OnUpdate passes on
    TFLOAT m_fUnk84; // not set by the constructor
    TINT m_unk88, m_unk8C, m_unk90, m_unk94, m_unk98, m_unk9C, m_unkA0;
    TString8 m_strUnkA4; // set by -script: the script path without its first character
    TString8 m_strUnkB0; // set by -script: the script's file name without folder and extension
    TINT m_unkBC, m_unkC0, m_unkC4, m_unkC8, m_unkCC;
    TUnk7F2458BC *m_pUnkD0;
    TGenericListener m_unkD4;
};

extern AApplication g_oTheApp;

#endif
