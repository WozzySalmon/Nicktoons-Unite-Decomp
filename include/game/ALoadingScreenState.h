#ifndef GAME_ALOADINGSCREENSTATE_H
#define GAME_ALOADINGSCREENSTATE_H

#include "toshi/TDList.h"
#include "game/ANTGameState.h"
#include "game/ALetterBoxHudElement.h"
#include "game/TUnk801956B4.h"
#include "game/TUnk7F06A114.h"
#include "toshi/T2Locale.h"
#include "game/TUnkGUIElement.h"
#include "toshi/TString8.h"
#include "toshi/TVector2.h"
#include "toshi/TFileStream.h"
#include "game/TLevelEntry.h"

// Placeholders for the objects the loading screen uses. They are named
// after their instance pointers or the functions that build them.

// The 0x50 bytes copied from the source state into the loading screen.
struct TUnk5C {
    TUINT32 m_aWords[0x14];
};

// The 0x568-byte world built by fn_7F06A114 is game/TUnk7F06A114.h's.

// The state created from the class at ALoadingScreenState+0xB0: its
// constructor leaves +0x58 clear, and OnUpdate puts the old world there.
class TUnk7F009CF8 : public TObject {
public:
    TUINT8 m_aUnk04[0x54];
    TUnk7F06A114 *m_pUnk58; // 0x58
};

// The GUI system is ALetterBoxHudElement.h's TUnk801956D8.

// The string manager (AApplication.cpp's TUnk7F05A498).
class TUnk7F05A510;
class TUnk7F05A498 {
public:
    TUnk7F05A498() __asm__("fn_7F05A498");
    ~TUnk7F05A498();
    void Init() __asm__("fn_7F05A864");
    void Unk7F05A8E0() __asm__("fn_7F05A8E0");
    TINT Unk7F05A5E4(const TCHAR *a_szName) __asm__("fn_7F05A5E4");
    void Unk7F05A778(TINT a_iUnk) __asm__("fn_7F05A778");
    // Looks a name up in its tables (fn_7F05A510), used by AGUITextureFactory.
    TUnk7F05A510 *Unk7F05A510(const TCHAR *a_szName) __asm__("fn_7F05A510");
    void *Unk7F05A644(TTRB *a_pTRB) __asm__("fn_7F05A644");

    static TUnk7F05A498 *ms_pSingleton __asm__("lbl_80195874");

    // The base is an empty singleton (like TSingleton) at 0x0; the three
    // lists are circular two-pointer lists of 0x20-byte nodes.
    TINT m_iUnk00;
    TGenericDList m_oActive;    // 0x4: the texture records in use
    TGenericDList m_oFree;      // 0xC: unused records (0x400 are made by Init)
    TGenericDList m_oLibraries; // 0x14: the loaded texture libraries
};

// The font used for the loading messages.
class TUnk801956CC {
public:
    TFLOAT GetWidth(const void *a_pString, TFLOAT a_fScale) __asm__("fn_7F2AD250");
    void Unk7F20E544(const void *a_pUnk, TFLOAT a_fUnk) __asm__("fn_7F20E544");

    static TUnk801956CC *ms_pSingleton __asm__("lbl_801956CC");
};

// The text table is T2Locale.h's T2Locale.

class AMainThreadJob;

// The object in lbl_80195F10 (AApplication.cpp's TUnk80195F10).
class TUnk80195F10 {
public:
    TUnk80195F10();
    ~TUnk80195F10();
    void Unk7F23F04C();
    TBOOL Unk7F23F120();
    void Unk7F23F170(T2GenericDList::Node *a_pNode);
    void Unk7F23F19C(T2GenericDList::Node *a_pNode);
    static TBOOL Unk7F23F7A4(T2GenericDList *a_pList);
    static T2GenericDList::Node *Unk7F23F7B8(T2GenericDList *a_pList);
    static void Unk7F23F7EC(T2GenericDList *a_pList, T2GenericDList::Node *a_pNode);
    static void Unk7F23F818(T2GenericDList *a_pList, T2GenericDList::Node *a_pNode);

    TUINT8 m_aUnk00[4]; // 0x00
    T2DList<AMainThreadJob> m_ActiveJobs; // 0x04
    T2DList<AMainThreadJob> m_PendingJobs; // 0x0C
    AMainThreadJob *m_pCurrentJob; // 0x14
    TFileStream m_FileStream; // 0x18
    void *m_pUnk410;
    TINT m_iUnk414;

    static TUnk80195F10 *ms_pSingleton __asm__("lbl_80195F10");
};

// TUnk801956B4 is declared in include/game/TUnk801956B4.h.

// The state controller is AApplication.h's TUnk7F0115C4.

// The objects returned by fn_7F2AECAC (a record of the string table).
class TUnk7F2AECAC {
public:
    TUINT8 m_aUnk00[0x8];
    TINT m_iUnk08;
    TINT m_iUnk0C;
    TINT m_iUnk10;
    TINT m_iUnk14;
    TUnkGUIElement *m_pUnk18; // 0x18: GUI element with its vtable at 0
    TFLOAT m_fUnk1C;
    TFLOAT m_fUnk20;
    TFLOAT m_fUnk24;
    TFLOAT m_fUnk28;
    TFLOAT m_fUnk2C;
    TFLOAT m_fUnk30;
    TFLOAT m_fUnk34;
    TFLOAT m_fUnk38;
};

// The text/icon elements made by the GUI functions (the picture is
// TUnkGUIElement.h's TUnk7F03800C).
class TUnk7F2AE5C0 : public TUnkGUIElement {
public:
    TUnk7F2AE5C0() __asm__("fn_7F2AE5C0");
    // The constructor returns the object it initialises (fn_7F2AE5C0).
    TUnk7F2AE5C0 *Init() __asm__("fn_7F2AE5C0");
    void Unk7F2AE64C(TINT a_iValue) __asm__("fn_7F2AE64C");
    // Gets and sets the picture's four corners' texture coordinates.
    void Unk7F2AE748(TVector2 *a_pUV0, TVector2 *a_pUV1, TVector2 *a_pUV2, TVector2 *a_pUV3) __asm__("fn_7F2AE748");
    void Unk7F2AE6CC(const TVector2 *a_pUV0, const TVector2 *a_pUV1, const TVector2 *a_pUV2,
                     const TVector2 *a_pUV3) __asm__("fn_7F2AE6CC");

    TUINT8 m_aUnk4C[0x24]; // to 0x70 (the vtable pointer is at 0x48)
};

class TUnk7F2AE940 : public TUnkGUIElement {
public:
    TUnk7F2AE940() __asm__("fn_7F2AE940");

    void *m_pUnk4C;  // 0x4C (the vtable pointer is at 0x48)
    TINT m_iUnk50;   // 0x50
    TFLOAT m_fUnk54; // 0x54
    TINT m_iUnk58;   // 0x58
    TINT m_iUnk5C;   // 0x5C
    TUINT8 m_aUnk60[0x4];
};

void *Unk7F06A114(void *a_pWorld, void *a_pSource, TINT a_iUnk) __asm__("fn_7F06A114");
TBOOL Unk7F06BFA4(void *a_pWorld, TFLOAT a_fUnk) __asm__("fn_7F06BFA4");
void Unk7F06C644(void *a_pWorld) __asm__("fn_7F06C644");
void Unk7F28FC74(TFLOAT &a_rfValue, TFLOAT a_fMin, TFLOAT a_fMax) __asm__("fn_7F28FC74");
void Unk7F2AE640(void *a_pElement, TFLOAT a_f0, TFLOAT a_f1) __asm__("fn_7F2AE640");
void Unk7F2AE710(void *a_pElement, void *a_pEntry) __asm__("fn_7F2AE710");
void Unk7F2AE6CC(void *a_pElement, void *a_p0, void *a_p1, void *a_p2, void *a_p3) __asm__("fn_7F2AE6CC");
void Unk7F2AE9D0(void *a_pElement, void *a_pFont, TFLOAT a_fScale) __asm__("fn_7F2AE9D0");
TFLOAT Unk7F2AD250(void *a_pFont, const void *a_pString, TFLOAT a_fScale) __asm__("fn_7F2AD250");
TUnk7F2AECAC *Unk7F2AECAC(const TCHAR *a_szName) __asm__("fn_7F2AECAC");
void Unk7F2AEFB4() __asm__("fn_7F2AEFB4");
TFLOAT Unk7F2AD1B8(void *a_pFont) __asm__("fn_7F2AD1B8");

// The loading screen (0xE0 bytes). The new functions keep their addresses'
// names except for the overrides, which take their names from AGameState.
// The code is in src/game/ALoadingScreenState.cpp.
class ALoadingScreenState : public ANTGameState {
    TDECLARE_CLASS();

public:
    ALoadingScreenState();
    ALoadingScreenState(void *a_pUnk, TINT a_iUnkAC, TClass *a_pClass) __asm__("fn_7F009258");
    virtual ~ALoadingScreenState();

    virtual TBOOL Unk5(const TInputInterface::InputEvent *a_pEvent) __asm__("fn_7F009368");
    virtual void OnInsertion() __asm__("fn_7F009388");
    virtual void OnRemoval() __asm__("fn_7F009910");
    void Unk7F009B24(TFLOAT a_fDeltaTime) __asm__("fn_7F009B24");
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime) __asm__("fn_7F009CF8");
    virtual void OnActivate() __asm__("fn_7F009DF4");
    virtual void OnDeactivate() __asm__("fn_7F009E14");

    TUnk7F06A114 *m_pUnk58;         // 0x58
    TUnk5C m_oUnk5C;           // 0x5C
    TINT m_iUnkAC;                      // 0xAC
    TClass *m_pClassB0;                 // 0xB0
    TUnk7F03800C *m_pPictureB4;         // 0xB4
    TUnk7F2AE5C0 *m_pIconB8;         // 0xB8
    TUnk7F2AE5C0 *m_pIconBC;         // 0xBC
    TUnk7F2AE5C0 *m_pIconC0;         // 0xC0
    TINT m_iUnkC4;                      // 0xC4
    TUnk7F2AECAC *m_pEntryC8;   // 0xC8
    TUnkGUIElement *m_pParentCC;        // 0xCC
    TUnk7F2AE940 *m_pTextD0;         // 0xD0
    TUnk7F2AE940 *m_pTextD4;         // 0xD4
    TINT m_iUnkD8;                      // 0xD8
    TINT m_iUnkDC;                      // 0xDC
};

inline ALoadingScreenState::ALoadingScreenState()
{
    m_pClassB0 = TNULL;
}

#endif
