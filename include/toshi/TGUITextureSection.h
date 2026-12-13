#ifndef TOSHI_TGUITEXTURESECTION_H
#define TOSHI_TGUITEXTURESECTION_H

#include "toshi/TNodeList.h"
#include "toshi/TPString8.h"
#include "toshi/TObject.h"

// A named rectangle of a GUI texture ("[texturesections]" blocks), as in
// OpenBarnyard (TGUI/TGUITextureSection.h): a texture ID, a pooled name,
// position and size, a rotation and wrap/mirror flags. 0x24 bytes: the
// TNodeList node sits at 0x4, after TObject's vtable pointer. The code is in
// src/toshi/TGUITextureSection.cpp.
class TGUITextureSection : public TObject, public TNodeList<TGUITextureSection>::TNode {
    TDECLARE_CLASS();

    friend class TGUITextureSectionBlock;

public:
    TGUITextureSection();
    TGUITextureSection(TINT16 a_iTexture, const TPString8 &a_rcName, TINT a_iX, TINT a_iY, TINT a_iWidth, TINT a_iHeight,
                       TINT a_iRotation, TBOOL a_bWrap, TBOOL a_bMirrorX, TBOOL a_bMirrorY);
    TGUITextureSection(const TGUITextureSection &a_rcOther);
    virtual ~TGUITextureSection();

    virtual TGUITextureSection *Clone() const;
    // The float version comes first in this game's vtable, as OpenBarnyard
    // notes (the int version ignores its frame argument too).
    virtual void GetBBox(TUINT16 &a_rX, TUINT16 &a_rY, TUINT16 &a_rWidth, TUINT16 &a_rHeight, TFLOAT a_fTime) const;
    virtual void GetBBox(TUINT16 &a_rX, TUINT16 &a_rY, TUINT16 &a_rWidth, TUINT16 &a_rHeight, TINT a_iFrame) const;
    virtual void SetBBox(TUINT16 a_uiX, TUINT16 a_uiY, TUINT16 a_uiWidth, TUINT16 a_uiHeight, TINT a_iFrame);

    void Set(TINT16 a_iTexture, const TPString8 &a_rcName, TINT a_iX, TINT a_iY, TINT a_iWidth, TINT a_iHeight,
             TINT a_iRotation, TBOOL a_bWrap, TBOOL a_bMirrorX, TBOOL a_bMirrorY);
    const TPString8 &GetName() const TSTRIPPED;
    // OpenBarnyard's accessors, inlined into AGUIDisplayContext's tiling.
    TINT16 GetTexture() const TSTRIPPED;
    TBOOL GetMirrorX() const TSTRIPPED;
    TBOOL GetMirrorY() const TSTRIPPED;
    // OpenBarnyard's accessors, inlined into TGUIElement's painting.
    TUINT16 GetWidth() const TSTRIPPED;
    TUINT16 GetHeight() const TSTRIPPED;
    // A 16-bit result: the 2-bit field is then read with a shift, not an
    // extract (TGUIElement::PaintTextureSection tests it with srwi.).
    TUINT16 GetRotation() const TSTRIPPED;

    void Assign(const TGUITextureSection &a_rcOther);

protected:
    TINT16 m_iTexture; // 0x10, -1 if not set
    TPString8 m_strName; // 0x14
    TUINT16 m_uiX; // 0x18
    TUINT16 m_uiY; // 0x1A
    TUINT16 m_uiWidth; // 0x1C
    TUINT16 m_uiHeight; // 0x1E

    TUINT32 m_uiRotation : 2; // 0x20
    TUINT32 m_bWrap : 1;
    TUINT32 m_bMirrorX : 1;
    TUINT32 m_bMirrorY : 1;
};

// Inline in the original: the linker kept their out-of-line copies because
// they are virtual (they are after the static initialiser in the unit).
// The original inlined this accessor without keeping an out-of-line copy.
inline const TPString8 &TGUITextureSection::GetName() const { return m_strName; }
inline TUINT16 TGUITextureSection::GetWidth() const { return m_uiWidth; }
inline TUINT16 TGUITextureSection::GetHeight() const { return m_uiHeight; }
inline TUINT16 TGUITextureSection::GetRotation() const { return m_uiRotation; }
inline TINT16 TGUITextureSection::GetTexture() const { return m_iTexture; }
inline TBOOL TGUITextureSection::GetMirrorX() const { return m_bMirrorX; }
inline TBOOL TGUITextureSection::GetMirrorY() const { return m_bMirrorY; }

inline void TGUITextureSection::GetBBox(TUINT16 &a_rX, TUINT16 &a_rY, TUINT16 &a_rWidth, TUINT16 &a_rHeight, TFLOAT) const
{
    a_rX = m_uiX;
    a_rY = m_uiY;
    a_rWidth = m_uiWidth;
    a_rHeight = m_uiHeight;
}

inline void TGUITextureSection::GetBBox(TUINT16 &a_rX, TUINT16 &a_rY, TUINT16 &a_rWidth, TUINT16 &a_rHeight, TINT) const
{
    a_rX = m_uiX;
    a_rY = m_uiY;
    a_rWidth = m_uiWidth;
    a_rHeight = m_uiHeight;
}

inline void TGUITextureSection::SetBBox(TUINT16 a_uiX, TUINT16 a_uiY, TUINT16 a_uiWidth, TUINT16 a_uiHeight, TINT)
{
    m_uiX = a_uiX;
    m_uiY = a_uiY;
    m_uiWidth = a_uiWidth;
    m_uiHeight = a_uiHeight;
}

#endif
