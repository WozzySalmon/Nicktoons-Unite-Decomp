#ifndef GAME_TUNK7F018898_H
#define GAME_TUNK7F018898_H

#include "game/AHudElement.h"
#include "game/TUnk24.h"
#include "game/TUnkGUIElement.h"

class ANTCharEntity;

#include "toshi/TArray.h"

class T2GUIFont;
class TUnk7F20E260;
class TUnk7F038DD8;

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
    void Unk7F019610(const TWCHAR *a_wszText, T2GUIFont *a_pFont, TINT a_iX, TINT a_iY,
                     TINT a_iShadowX, TINT a_iShadowY);
    void Unk7F0199BC(TINT a_iIndex);
    void Unk7F0192B0(const TCHAR *a_szName, TINT a_iX, TINT a_iY);

    TINT m_iUnk18;                    // 0x18
    ANTCharEntity *m_pUnk1C;          // 0x1C
    TUnk7F20E260 *m_pUnk20;           // 0x20: the picture shown (m_oVector24[m_iUnk74])
    TArray<TUnk7F20E260 *> m_oVector24; // 0x24: the pictures (Unk7F0192B0), grows by 10
    // A text and its shadow (Unk7F019610), both hidden until shown.
    struct TextPair {
        TUnk7F038DD8 *m_pText;   // 0x0
        TUnk7F038DD8 *m_pShadow; // 0x4: colour 0xFF, offset by the record's m_iUnk14/m_iUnk18
    };

    TextPair *m_pPair34;              // 0x34: the text shown (&m_oVector38[m_iUnk78])
    TArray<TextPair> m_oVector38;     // 0x38: the texts (Unk7F019610), grows by 10
    TINT m_iUnk48;                    // 0x48
    // 0x4C: what Unk7F018998 copies in (a TUnk24 record).
    struct Record {
        const TWCHAR *m_wszText;  // 0x0 (0x4C)
        const TCHAR *m_szPicture; // 0x4 (0x50): a texture section name
        T2GUIFont *m_pFont;       // 0x8 (0x54)
        TINT m_iTextX;            // 0xC (0x58): the text's right edge
        TINT m_iTextY;            // 0x10 (0x5C)
        TINT m_iShadowX;          // 0x14 (0x60): the shadow's offset
        TINT m_iShadowY;          // 0x18 (0x64)
        TINT m_iPictureX;         // 0x1C (0x68)
        TINT m_iPictureY;         // 0x20 (0x6C)
    } m_oRecord;
    TINT m_iUnk70;                    // 0x70
    TINT m_iUnk74;                    // 0x74: the picture's index (-1: none)
    TINT m_iUnk78;                    // 0x78: the text pair's index (-1: none)
};

#endif
