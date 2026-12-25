#ifndef GAME_ALOCATIONICON_H
#define GAME_ALOCATIONICON_H

#include "toshi/Defines.h"
#include "game/T2GUIElement.h"

// The "LocationIcon" object created by fn_7F21B410 and stored in characters
// at +0x2F0: a picture that follows its owner on the screen (code in
// game/AGUIMessagePrompt.cpp). GCC puts its vtable pointer after the 0x48 bytes
// of the base's data. APatrick and ASandy clear the flag at 0x6C.
class ANTWorldEntity;
class T2GUIPolygon;
class T2GUIRectangle;

class ALocationIcon : public T2GUIElement {
public:
    ALocationIcon(ANTWorldEntity *a_pOwner, const TCHAR *a_szName);
    virtual ~ALocationIcon();
    // Slot 1 (ALocationIcon::Tick): shows or hides the icon and moves it.
    virtual void Tick(TFLOAT a_fDeltaTime);
    // Slot 3 (fn_7F21BEB8): draws the children.
    virtual void Render();

    // Sets the colour of the frame (fn_7F21BED8).
    void SetFrameColour(TINT a_iUnk);
    void SetArrowAngle(TFLOAT a_fAngle);
    // Shows both pictures and places the icon at the screen's edge (ALocationIcon::PlaceAtScreenEdge).
    void ShowAlways(TFLOAT a_fDeltaTime);
    void PlaceAtScreenEdge();
    void ShowWhenHidden(TFLOAT a_fDeltaTime);

    T2GUIPolygon *m_pFrame;   // 0x4C
    T2GUIRectangle *m_pIcon;    // 0x50
    TFLOAT m_fIconWidth;          // 0x54
    TFLOAT m_fIconHeight;          // 0x58
    ANTWorldEntity *m_pOwner; // 0x5C
    TFLOAT m_fIconSize;          // 0x60
    TFLOAT m_fIconScale;          // 0x64
    TFLOAT m_fVisibilityCheckTime;          // 0x68
    TINT m_iEnabled;            // 0x6C
};

#endif
