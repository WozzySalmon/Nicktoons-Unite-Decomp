#ifndef GAME_ACAMERA_H
#define GAME_ACAMERA_H

#include "game/AHudElement.h"
#include "game/TUnk7F01D9B8.h"
#include "game/TUnk7F01F154.h"
#include "game/ALetterBoxHudElement.h"
#include "game/TUnk8019565C.h"
#include "toshi/T2Locale.h"
#include "game/TUnkGUIElement.h"
#include "game/TUnk8019599C.h"
#include "toshi/TEvent.h"
#include "toshi/TMatrix44.h"
#include "toshi/TQuaternion.h"
#include "toshi/TVector4.h"
#include "toshi/TMath.h"
#include "game/TUnk7F311134.h"
#include "game/TUnk7F2AF1E8.h"
#include "game/TUnk7F20A7EC.h"
#include "game/TUnk7F2AE9EC.h"
#include "game/TUnk7F056B20.h"
#include "game/ACameraCollisionEdge.h"
#include "game/AApplication.h"

// The camera's own matrix (0x10) and a second matrix (0x50), followed by
// the projection settings. The inline functions below are emitted after the
// static initialiser in this unit, as in the original.
class ACamera : public TObject {
    TDECLARE_CLASS();

public:
    ACamera();
    virtual ~ACamera();

    inline void Unk7F01F518(const TVector4 &a_rcPosition, const TVector4 &a_rcTarget);
    inline void Unk7F01F5D4(const TVector4 &a_rcVec);
    inline void Unk7F01F600(TFLOAT a_fValue);
    inline void Unk7F01F628(TFLOAT a_f0, TFLOAT a_f1);
    inline void Unk7F01F7BC(const TVector4 &a_rcVec);
    inline void Unk7F01F848(const TVector4 &a_rcVec);
    inline void Unk7F01F8B4(const TVector4 &a_rcVec);
    inline void Unk7F01F920(const TVector4 *a_pVec, TINT a_iCount);
    inline TBOOL Unk7F01F974(const void *a_pData);

    TUINT8 m_aUnk04[0xC];    // 0x4..0xF
    // The four vectors at 0x10 are the camera's matrix (rows right, up,
    // forward, translation): AParticleEmitter::Unk7F233FCC reads them
    // through it.
    TMatrix44 &GetMatrix() { return *(TMatrix44 *)&m_vUnk10; }
    // The translation row (the AI network editor moves its camera with it).
    void SetTranslation(const TVector4 &a_rcTranslation) { GetMatrix().GetTranslation() = a_rcTranslation; }

    TVector4 m_vUnk10;       // 0x10
    TVector4 m_vUnk20;       // 0x20
    TVector4 m_vPosition;    // 0x30
    TVector4 m_vUnk40;       // 0x40
    TVector4 m_vUnk50;       // 0x50
    TVector4 m_vUnk60;       // 0x60
    TVector4 m_vUnk70;       // 0x70
    TVector4 m_vUnk80;       // 0x80

    TFLOAT m_f90;          // 0x90
    TFLOAT m_f94;          // 0x94
    TFLOAT m_f98;          // 0x98
    TFLOAT m_f9C;          // 0x9C
    TFLOAT m_fA0;          // 0xA0
    TUINT8 m_aUnkA4[0xC];  // 0xA4..0xAF
    TFLOAT m_afUnkB0[24];  // 0xB0: six vectors copied by Unk7F01F920
};

extern TVector4 s_oCameraDirection;
extern TFLOAT s_afCameraTuning[4];
extern TFLOAT lbl_80196B64;

// The GUI elements the HUD elements below allocate. Their constructors are
// in other units; the sizes are the ones those constructors allocate.
class TUnk7F204B5C : public TUnk7F204B5CData {
public:
    TUnk7F204B5C(const TCHAR *a_szName) __asm__("__12TUnk7F204B5CPCc");
    void Unk7F20DE58() __asm__("Unk7F20DE58__12TUnk7F20DA24");
    TUINT8 m_aUnk98[0x124 - 0x98];
};
// Two floats passed by value to the HUD element constructors below (a
// position and a size; the callers copy it word by word, so it has no
// constructors of its own).
struct TUnkHudPair {
    TUnkHudPair() {}
    TUnkHudPair(const TUnkHudPair &a_rcOther) { *this = a_rcOther; }
    TFLOAT x;
    TFLOAT y;
};

class TUnk7F204E20 : public TUnkGUIElement {
public:
    TUnk7F204E20(TINT a_i0, TUnkHudPair a_oSize, TFLOAT a_f0, TFLOAT a_f1, TFLOAT a_f2,
                 TINT a_i4, TINT a_i5, TINT a_i6) __asm__("fn_7F204E20");
    void Unk7F2056E4() __asm__("Unk7F2056E4__12TUnk7F204E20");
    void Unk7F205708() __asm__("Unk7F205708__12TUnk7F204E20");
    void Unk7F20572C() __asm__("Unk7F20572C__12TUnk7F204E20");
    void Unk7F205750() __asm__("Unk7F205750__12TUnk7F204E20");
    void Unk7F205774() __asm__("Unk7F205774__12TUnk7F204E20");
    void Unk7F2057BC(TINT a_iFlag) __asm__("Unk7F2057BC__12TUnk7F204E20i");
    void Unk7F205814(TFLOAT a_fValue) __asm__("Unk7F205814__12TUnk7F204E20f");
    void Unk7F2058F4() __asm__("Unk7F2058F4__12TUnk7F204E20ii");
    void Unk7F205918() __asm__("Unk7F205918__12TUnk7F204E20f");
    // Refreshes the element from its player's id (0x4C->0x314).
    void Unk7F20593C() __asm__("fn_7F20593C");
    TUINT8 m_aUnk4C[0xC];  // 0x4C..0x57
    TINT m_iUnk58;         // 0x58
    TUINT8 m_aUnk5C[0x8];  // 0x5C..0x63
    TINT m_iUnk64;         // 0x64
    TUINT8 m_aUnk68[0x80 - 0x68]; // 0x68..0x7F
};
class TUnk7F20A894 : public TUnk7F204B5CData {
public:
    TUnk7F20A894() __asm__("fn_7F20A894");
    void Unk7F20AEEC() __asm__("Unk7F20AEEC__12TUnk7F20A894");
    void Unk7F20AF38(TUINT32 a_uiColour) __asm__("Unk7F20AF38__12TUnk7F20A894Ul");
    void Unk7F20AE74(TINT a_iFlag) __asm__("Unk7F20AE74__12TUnk7F20A894i");
    void Unk7F20AF24(TFLOAT a_fValue) __asm__("Unk7F20AF24__12TUnk7F20A894f");
    TUINT8 m_aUnk98[0x118 - 0x98];
};
// The text object embedded at the overlay-shadow element's 0xB8 (0x64
// bytes, TUnk7F2AE940 in game/TUnk7F20E4B0.h); only the fields this unit
// writes are declared.
class TUnk7F20E4B0Text {
public:
    TUINT8 m_aUnk00[0x3C];
    TUINT32 m_uiColour; // 0x3C
    TUINT8 m_aUnk40[0xC];
    const TWCHAR *m_wszText; // 0x4C
    TUINT8 m_aUnk50[0xC];
    TINT m_iUnk5C;      // 0x5C
    TUINT8 m_aUnk60[0x4];
};

class TUnk7F20E4B0 : public TUnkGUIElement {
public:
    TUnk7F20E4B0() __asm__("__12TUnk7F20E4B0");
    virtual void GetDimensions(TFLOAT &a_rX, TFLOAT &a_rY) __asm__("GetDimensions__12TUnk7F20E4B0RfT1");

    TUINT8 m_aUnk4C[0x14];      // 0x4C..0x5F
    TUnkGUIElement *m_pUnk60;   // 0x60
    TUINT8 m_aUnk64[0xC];       // 0x64..0x6F
    TVector4 m_vUnk70;          // 0x70
    TVector4 m_vUnk80;          // 0x80
    TUINT8 m_aUnk90[0x28];      // 0x90..0xB7
    TUnk7F20E4B0Text m_oText;   // 0xB8..0x11B
};
// A stand-in of the menu picture (game/TUnk7F038C88.h has the real class);
// left out when that header came first.
#ifndef GAME_TUNK7F038C88_H
class TUnk7F038C88 : public TUnk7F204B5CData {
public:
    TUnk7F038C88() __asm__("__12TUnk7F038C88");
    // Set the size and the texture section of the picture (fn_7F038D1C,
    // fn_7F038D40); the picture is the TUnk7F2AE5C0 member at 0x58.
    void SetSize(TFLOAT a_fWidth, TFLOAT a_fHeight) __asm__("SetSize__12TUnk7F038C88ff");
    void SetSection(class TUnk7F2AECAC *a_pSection) __asm__("SetSection__12TUnk7F038C88P12TUnk7F2AECAC");
    class TUnk7F2AE5C0 *GetPicture() { return (class TUnk7F2AE5C0 *)((TUINT8 *)this + 0x58); }
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    // Slot 16: TUnk7F038B90::SetEnabled.
    virtual void SetEnabled(TBOOL a_bEnabled);
    virtual void Unk16(TINT a_iUnk);
    TUINT8 m_aUnk98[0xC8 - 0x98];
};
#endif

// The GUI manager whose root element is at 0x24 (the same object as
// TUnk801956D8's m_pUnkCC in other units).
class TUnk80195DE0 {
public:
    TUINT8 m_aUnk00[0x24];
    TUnkGUIElement *m_pUnk24;
    TUnkGUIElement *m_pUnk28;

    static TUnk80195DE0 *ms_pSingleton __asm__("lbl_80195DE0");
};

// "Plankton" (the string in this unit): the walk-bar derived class whose
// constructor is fn_7F01CAE0. It changes only its destructor.
class TUnk7F01CAE0 : public TUnk7F017890 {
public:
    TUnk7F01CAE0(void *a_pUnk);
    virtual ~TUnk7F01CAE0();
};

// "ScrewBit"/"WireBit": the HUD element with seven GUI elements and a
// listener, whose constructor is fn_7F01CC28.
class TUnk7F01CC28 : public AHudElement {
public:
    TUnk7F01CC28();
    virtual ~TUnk7F01CC28();

    virtual TBOOL OnAttach();
    virtual void OnDetach();
    virtual TBOOL Show();
    virtual void Hide();
    virtual void Update(TFLOAT a_fDeltaTime);

    static TBOOL Unk7F01D084();
    static void Unk7F01D064();
    void Unk7F01CF48();
    void Unk7F01CFA8();
    void Unk7F01D090();
    void Unk7F01D0EC(TINT a_iUnk);
    void Unk7F01D18C(TFLOAT a_fUnk);
    void Unk7F01D1C4(TFLOAT a_fUnk);
    void Unk7F01D1FC(TFLOAT a_fUnk);

    TGenericListener m_oListener;   // 0x18
    TUnk7F204B5C *m_apElements[6]; // 0x2C..0x40
    TUnk7F204B5C *m_pElement;      // 0x44
};

// The single-GUI-element HUD element built by fn_7F01D234.
class TUnk7F01D234 : public AHudElement {
public:
    TUnk7F01D234(TINT a_i0, TUnkHudPair a_oPos, TUnkHudPair a_oSize,
                 TFLOAT a_f0, TFLOAT a_f1, TFLOAT a_f2, TINT a_i4, TINT a_i5, TINT a_i6);
    virtual ~TUnk7F01D234();

    virtual TBOOL OnAttach();
    virtual void OnDetach();
    virtual TBOOL Show();
    virtual void Hide();
    virtual void Update(TFLOAT a_fDeltaTime);

    void Unk7F01D43C();
    void Unk7F01D468();
    void Unk7F01D494();
    void Unk7F01D4C0();
    void Unk7F01D4EC();
    // These wrappers leave r4/f1 for the GUI call (ANickToonsWorldState
    // passes a flag or a float).
    void Unk7F01D518(TINT a_iFlag);
    void Unk7F01D544(TFLOAT a_fValue);
    void Unk7F01D570();
    void Unk7F01D59C();
    TINT Unk7F01D5C8();
    TINT Unk7F01D5D4();

    TUnk7F204E20 *m_pElement; // 0x18
};

// The HUD element built by fn_7F01D5E0, with a listener and one GUI element.
class TUnk7F01D5E0 : public AHudElement {
public:
    TUnk7F01D5E0(TVector4 *a_p0, TFLOAT a_f0, TFLOAT a_f1);
    virtual ~TUnk7F01D5E0();

    virtual TBOOL OnAttach();
    virtual void OnDetach();
    virtual TBOOL Show();
    virtual void Hide();
    virtual void Update(TFLOAT a_fDeltaTime);

    static TBOOL Unk7F01D928();
    static void Unk7F01D908();
    void Unk7F01D934();
    void Unk7F01D960(TINT a_iFlag);
    void Unk7F01D98C(TFLOAT a_fValue);

    TGenericListener m_oListener;   // 0x18
    TUnk7F20A894 *m_pElement;       // 0x2C
};

// The overlay-shadow HUD element built by fn_7F01DBCC.
class TUnk7F01DBCC : public AHudElement {
public:
    TUnk7F01DBCC(TINT a_iUnk);
    virtual ~TUnk7F01DBCC();

    virtual TBOOL OnAttach();
    virtual void OnDetach();
    virtual TBOOL Show();
    virtual void Hide();
    virtual void Update(TFLOAT a_fDeltaTime);

    void Unk7F01DFF4(TINT a_iUnk);
    void Unk7F01E048(TINT a_iUnk, TFLOAT a_fUnk);
    void Unk7F01E054(TFLOAT a_fDeltaTime);
    void Unk7F01E18C(TINT a_iUnk);
    void Unk7F01E22C(TINT a_iUnk);
    TINT Unk7F01E2CC();
    // Shows a_wszText, sized to the font at 0x58.
    void Unk7F01E2D4(const TWCHAR *a_wszText);
    void Unk7F01E560(TVector4 &a_rOut);
    void Unk7F01E788();
    void Unk7F01E7E4(TINT a_iUnk);
    void Unk7F01E840(TINT a_iUnk);
    void Unk7F01E8F4(TFLOAT a_f0, TFLOAT a_f1, TFLOAT a_f2);
    void Unk7F01EC5C(TFLOAT a_fUnk);
    void Unk7F01ECC8(TINT &a_rValue, TFLOAT a_fUnk);
    TBOOL Unk7F01EE08(TINT *a_pValue, TINT a_iUnk);
    TBOOL Unk7F01EF0C(TINT *a_pValue, TINT a_iUnk);

    TINT m_iUnk18;                // 0x18
    TFLOAT m_fUnk1C;              // 0x1C
    TFLOAT m_fUnk20;              // 0x20
    TINT m_iUnk24;                // 0x24
    TUnk7F20E4B0 *m_pElement28;   // 0x28
    TINT m_iUnk2C;                // 0x2C
    TINT m_iUnk30;                // 0x30
    TINT m_iUnk34;                // 0x34
    TINT m_iUnk38;                // 0x38
    TUnkGUIElement *m_pUnk3C;     // 0x3C
    TUnkGUIElement *m_pUnk40;     // 0x40
    TUnk7F038C88 *m_pElement44;  // 0x44
    TUnk7F038C88 *m_pElement48;  // 0x48
    TINT m_iUnk4C;                // 0x4C
    TINT m_iUnk50;                // 0x50
    TINT m_iUnk54;                // 0x54
    class TUnk801956CC *m_pUnk58; // 0x58
};

// "Vlad": the walk-bar derived class built by fn_7F01F00C.
class TUnk7F01F00C : public TUnk7F017890 {
public:
    TUnk7F01F00C(void *a_pUnk);
    virtual ~TUnk7F01F00C();
};


#endif
