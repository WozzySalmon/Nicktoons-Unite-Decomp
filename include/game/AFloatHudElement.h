#ifndef GAME_AFLOATHUDELEMENT_H
#define GAME_AFLOATHUDELEMENT_H

#include "game/AHudElement.h"
#include "game/AApplication.h"
#include "toshi/TKernelInterface.h"
#include "game/AFriendEntity.h"
#include "game/ANTWorldEntity.h"
#include "game/ANTCharEntity.h"
#include "game/AEnemy.h"
#include "game/ALetterBoxHudElement.h"
#include "game/TUnk7F016E88.h"
#include "game/TUnk7F01B398.h"
#include "game/TUnk801959B8.h"
#include "game/TUnkGUIElement.h"
#include "game/TUnk80195DE0.h"
#include "toshi/PPropertyReader.h"
#include "toshi/TEvent.h"
#include "toshi/TGUIColour.h"
#include "toshi/TGUIDisplayContext.h"
#include "toshi/TGUIRectangle.h"
#include "toshi/TNodeList.h"

// A floating score record (0x38 bytes). The first 0x18 bytes are screen-space
// data, then an intrusive list node and the world position.
class TUnk7F01B880Float {
public:
    TFLOAT m_fUnk00;          // 0x0
    TFLOAT m_fUnk04;          // 0x4
    TUINT32 m_uiColour08;     // 0x8: alpha, red, green, blue
    const TWCHAR *m_pwzUnk0C; // 0xC
    struct Screen {
        TINT16 m_iScreenX; // 0x0
        TINT16 m_iScreenY; // 0x2
    };
    Screen m_oScreen;         // 0x10
    TFLOAT m_fUnk14;          // 0x14
    TUnk7F01B880Float *m_pUnk18; // 0x18: owning list
    TUnk7F01B880Float *m_pNext;  // 0x1C
    TUnk7F01B880Float *m_pPrev;  // 0x20
    TFLOAT m_fUnk24;         // 0x24
    TFLOAT m_fUnk28;         // 0x28
    TFLOAT m_fUnk2C;         // 0x2C
    TFLOAT m_fUnk30;         // 0x30
    TFLOAT m_fUnk34;         // 0x34

    // The node's owner is 0x18 bytes before it; the list owns nodes embedded
    // in a larger record.
    TUnk7F01B880Float *GetOwner()
    {
        return (TUnk7F01B880Float *)((TUINT32)this - 0x18);
    }
};

// The display context is TGUIDisplayContext (toshi/TGUIDisplayContext.h).

void Unk7F0568A8(void *a_pUnk, TFLOAT *a_pfValue) __asm__("fn_7F0568A8");

// A growable array of pointers, as in OpenBarnyard's T2Vector: the grow
// size, the number of elements, the capacity and the pointer. These copies
// are written by the HUD elements' own functions (fn_7F0192B0 etc.).
class TUnk7F018898Vector {
public:
    TINT m_iGrowSize;  // 0x0
    TINT m_iNum;       // 0x4
    TINT m_iCapacity;  // 0x8
    void **m_apItems;  // 0xC
};

// The HUD element showing floating scores and health bars over the four
// playable characters (fn_7F018898, vtable lbl_80046700). The base is
// TUnk7F017890; the derived class's data begins at 0x18.
class TUnk7F018898 : public AHudElement {
public:
    TUnk7F018898(TUINT32 a_uiUnk);
    virtual ~TUnk7F018898();

    virtual TBOOL OnAttach();
    virtual void OnDetach();
    virtual TBOOL Show();
    virtual void Hide();
    virtual void Update(TFLOAT a_fDeltaTime);

    virtual void Unk7F0181B0(TINT a_iUnk);
    // Shared with TUnk7F017890 and TUnk7F016E88, which call it by label.
    virtual void *Unk7F019BCC() __asm__("fn_7F019BCC");

    void Unk7F018998(TUnk24 a_oRecord) __asm__("fn_7F018998");
    void Unk7F019540(TINT a_iIndex);
    void Unk7F019610(const TWCHAR *a_wszText, const TCHAR *a_szFont, TINT a_iX, TINT a_iY,
                     TINT a_iZ, TINT a_iW);
    void Unk7F0199BC(TINT a_iIndex);
    void Unk7F0192B0(const TCHAR *a_szName, TINT a_iX, TINT a_iY);

    TINT m_iUnk18;                    // 0x18
    ANTCharEntity *m_pUnk1C;          // 0x1C
    TUnkGUIElement *m_pUnk20;         // 0x20
    TUnk7F018898Vector m_oVector24;   // 0x24
    TUnkGUIElement **m_apPair34;      // 0x34
    TUnk7F018898Vector m_oVector38;   // 0x38
    TINT m_iUnk48;                    // 0x48
    TUINT8 m_aUnk4C[0x24];            // 0x4C
    TINT m_iUnk70;                    // 0x70
    TINT m_iUnk74;                    // 0x74
    TINT m_iUnk78;                    // 0x78
};

// The Vlad/Calamitous/Crocker/Plankton score popup element
// (fn_7F019BD4, vtable lbl_80046810).
class TUnk7F019BD4 : public TUnk7F017890 {
public:
    TUnk7F019BD4(void *a_pUnk);
    virtual ~TUnk7F019BD4();

    virtual void Update(TFLOAT a_fDeltaTime);

    void Unk7F019ED0(TINT a_iIndex);
    void Unk7F01A118();
    void Unk7F01A130();
    void Unk7F01A148(TFLOAT a_fDeltaTime);

    TFLOAT m_fUnkC4;                  // 0xC4
    TFLOAT m_fUnkC8;                  // 0xC8
    TFLOAT m_fUnkCC;                  // 0xCC
    TINT m_iUnkD0;                    // 0xD0
    TINT m_iUnkD4;                    // 0xD4
    TINT m_iUnkD8;                    // 0xD8
};

void *Unk7F264360(void *a_pManager, const TPString8 &a_rString) __asm__("fn_7F264360");
void Unk7F2AC944(void *a_pElement, TFLOAT a_fX, TFLOAT a_fY, TFLOAT a_fZ) __asm__("Unk7F2AC944__14TUnkGUIElementfff");
void Unk7F0124B0(void *a_pDst, TINT a_i0, TINT a_i1, PPropertyValue *a_pValue) __asm__("fn_7F0124B0");
void Unk7F209E5C(void *a_pElement, TFLOAT a_fValue) __asm__("fn_7F209E5C");
TINT Unk7F1C5084() __asm__("fn_7F1C5084");
void *Unk7F1C5104(void *a_pUnk) __asm__("fn_7F1C5104");
TINT Unk7F1C5268(void *a_pUnk) __asm__("fn_7F1C5268");
void Unk7F2AF1E8(TFLOAT *a_pf) __asm__("__14T2GUITransform");
void Unk7F2AF228(void *a_pDst, TFLOAT *a_pf) __asm__("PreMultiply__14T2GUITransformRC14T2GUITransform");

// Crocker's and FleeBot's walk bars (fn_7F01B184 and fn_7F01B398). They
// only override the destructor of TUnk7F016E88.
class TUnk7F01B184 : public TUnk7F016E88 {
public:
    TUnk7F01B184(ANTWorldEntity *a_pOwner);
    virtual ~TUnk7F01B184();
};

// The floating numbers HUD element (0x678 bytes, vtable lbl_80046C20).
class AFloatHudElement : public AHudElement {
    TDECLARE_CLASS();

public:
    AFloatHudElement();
    virtual ~AFloatHudElement();

    virtual TBOOL OnAttach();
    virtual void OnDetach();
    virtual TBOOL Show();
    virtual void Hide();
    virtual void Reset();

    static TBOOL Unk7F01BC78(void *a_pCaller, void *a_pOwner, void *a_pData);
    TBOOL Unk7F01BC98(void *a_pOwner, void *a_pData);
    void Unk7F01BB5C();
    void Unk7F01BE10();

    TINT m_iUnk18;                        // 0x18
    TUINT8 m_aUnk1C[0x8];                 // 0x1C
    TUINT8 m_aFloats[0x5F4];               // 0x24: 64 floats of 0x18
    TUINT8 m_aUnk618[0x4];                 // 0x618
    TUnk7F018898Vector m_oVector61C;      // 0x61C
    TINT m_iUnk62C;                       // 0x62C
    TUINT8 m_aUnk630[0x20];               // 0x630
    TUnk7F018898Vector m_oVector650;      // 0x650
    TINT m_iUnk660;                       // 0x660
    TGenericListener m_oListener;         // 0x664
};

extern void *lbl_801956C4;
extern void *lbl_80046700[];
extern void *lbl_80046810[];
extern void *lbl_80046928[];
extern void *lbl_800469E8[];
extern void *lbl_80046AD8[];
extern void *lbl_80046C20[];

typedef TINT TUnk48Offset;

#endif

