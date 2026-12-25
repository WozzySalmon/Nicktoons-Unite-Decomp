#ifndef TOSHI_TGUIDISPLAYCONTEXT_H
#define TOSHI_TGUIDISPLAYCONTEXT_H

#include "toshi/TGUIAlignment.h"
#include "toshi/TGUIColour.h"
#include "toshi/TGUIFormattedText.h"
#include "toshi/TGUIRectangle.h"
#include "toshi/TGUITextureSection.h"
#include "toshi/TObject.h"

// Where the GUI paints (0x210 bytes): a stack of 32 clip rectangles, the
// time of the animations and the drawing functions implemented by the
// platform's display context (AGUIDisplayContext). The names, the member
// layout and the vtable order come from OpenBarnyard's
// Toshi/Source/TGUI/TGUIDisplayContext.h, which notes the Nicktoons vtable.
class TGUIDisplayContext : public TObject {
    TDECLARE_CLASS();

    // The component paint functions evaluate their functions at m_fTime.
    friend class TGUIStretch1x5Component;
    friend class TGUIStretch5x1Component;
    friend class TGUIVerticalTripletComponent;
    friend class TGUIFrameComponent;
    friend class TGUIHorizontalTripletComponent;

public:
    static const TINT MAX_CLIP_DEPTH = 32;

    // The stack of absolute clip rectangles. Top's code is in the unit that
    // also holds AGUIDisplayContext (TGUIDisplayContext::ClipStack::Top), not in this one.
    struct ClipStack {
        ClipStack() : m_iTop(0) {}

        void Push(const TGUIRectangle &a_rcRect) __asm__("Push__Q218TGUIDisplayContext9ClipStackRC13TGUIRectangle");
        void Push() __asm__("Push__Q218TGUIDisplayContext9ClipStack");
        TGUIRectangle &Pop() __asm__("Pop__Q218TGUIDisplayContext9ClipStack");
        TGUIRectangle &Top();

        TINT m_iTop;                             // 0x0
        TGUIRectangle m_aRects[MAX_CLIP_DEPTH];  // 0x4
    };

    TGUIDisplayContext();
    virtual ~TGUIDisplayContext();

    // TGUIIconComponent's Paint reads the animation time directly; an
    // inline getter here would be emitted out of line in every unit that
    // includes this header (ProDG -fno-weak).
    friend class TGUIIconComponent;
    friend class TGUIWidget;
    friend class AGUISystem; // sets m_fCurrentTime each frame

    virtual void PushClip(TINT a_iX, TINT a_iY, TINT a_iWidth, TINT a_iHeight);
    virtual void PopClip();
    virtual void PushRotation(TFLOAT a_fAngle);
    virtual void PushRotation(TFLOAT a_fAngle, TINT a_iCentreX, TINT a_iCentreY) = 0;
    virtual void PushScale(TFLOAT a_fScaleX, TFLOAT a_fScaleY) = 0;
    virtual void PopTransform() = 0;
    virtual void PushModulateColour(const TGUIColour &a_rcColour) = 0;
    virtual void PopModulateColour() = 0;
    virtual void PushAdditiveColour(const TGUIColour &a_rcColour) = 0;
    virtual void PopAdditiveColour() = 0;
    virtual void BeginScene() = 0;
    virtual void EndScene() = 0;
    virtual void BeginPostpone() = 0;
    virtual void EndPostpone() = 0;
    virtual void DrawPostpone() = 0;
    virtual void DrawLine(TINT a_iX1, TINT a_iY1, TINT a_iX2, TINT a_iY2, const TGUIColour &a_rcColour) = 0;
    virtual void DrawTexturePie(const TGUITextureSection *a_pTextureSection, const TGUIColour &a_rcColour, TINT a_iX, TINT a_iY, TFLOAT a_fStartAngle, TFLOAT a_fEndAngle) = 0;
    virtual void DrawLabel(const TGUIRectangle *a_pRect, const TGUIFont *a_pFont, const TGUIColour &a_rcColour, const TWCHAR *a_wszLabel) = 0;
    virtual void DrawLabel(const TGUIRectangle *a_pRect, const TGUIFont *a_pFont, const TGUIColour &a_rcColour, const TWCHAR *a_wszLabel, const TGUIRectangle *a_pClipRect) = 0;
    virtual void DrawFormattedText(TGUIFormattedText &a_rText, TINT a_iX, TINT a_iY, TINT a_iWidth, TINT a_iHeight);
    virtual void Unknown_0x64() = 0;
    virtual void Imp_DrawTextureSection(const TGUITextureSection *a_pTextureSection, const TGUIColour &a_rcColour, TINT a_iX, TINT a_iY, TINT a_iWidth, TINT a_iHeight, TGUIAlignment a_eAlignX, TGUIAlignment a_eAlignY) = 0;
    virtual void Imp_DrawFilledRectangle(TINT a_iX1, TINT a_iY1, TINT a_iX2, TINT a_iY2, const TGUIColour &a_rcColour) = 0;
    virtual void Imp_DrawOutlineRectangle(TINT a_iX1, TINT a_iY1, TINT a_iX2, TINT a_iY2, const TGUIColour &a_rcColour) = 0;

    // OpenBarnyard's; inlined here (ABarHudElement).
    TSTRIPPED void DrawFilledRectangle(const TGUIRectangle &a_rcRect, const TGUIColour &a_rcColour);

protected:
    ClipStack m_oClipStack;   // 0x004
    TFLOAT m_fCurrentTime;    // 0x208
    TFLOAT m_fTime;           // 0x20C
};

inline void TGUIDisplayContext::DrawFilledRectangle(const TGUIRectangle &a_rcRect, const TGUIColour &a_rcColour)
{
    Imp_DrawFilledRectangle(a_rcRect.m_iX, a_rcRect.m_iY, a_rcRect.GetRight(), a_rcRect.GetBottom(), a_rcColour);
}

#endif
