// Unit 0x7F26D354-0x7F26D928: TGUITextureSection (a named rectangle in a GUI
// texture), as in OpenBarnyard (TGUI/TGUITextureSection.cpp).

#include <new>
#include "toshi/TGUITextureSection.h"

TDEFINE_CLASS(TGUITextureSection, TObject, 0x10000, 4);

TGUITextureSection::TGUITextureSection()
    : m_iTexture(-1)
    , m_uiX(0)
    , m_uiY(0)
    , m_uiWidth(0)
    , m_uiHeight(0)
    , m_uiRotation(0)
    , m_bWrap(TFALSE)
    , m_bMirrorX(TFALSE)
    , m_bMirrorY(TFALSE)
{
}

TGUITextureSection::TGUITextureSection(TINT16 a_iTexture, const TPString8 &a_rcName, TINT a_iX, TINT a_iY,
                                       TINT a_iWidth, TINT a_iHeight, TINT a_iRotation, TBOOL a_bWrap,
                                       TBOOL a_bMirrorX, TBOOL a_bMirrorY)
{
    m_iTexture = a_iTexture;
    m_strName = a_rcName;
    m_uiX = TUINT16(a_iX);
    m_uiY = TUINT16(a_iY);
    m_uiWidth = TUINT16(a_iWidth);
    m_uiHeight = TUINT16(a_iHeight);
    m_uiRotation = a_iRotation;
    m_bWrap = a_bWrap;
    m_bMirrorX = a_bMirrorX;
    m_bMirrorY = a_bMirrorY;
}

TGUITextureSection::TGUITextureSection(const TGUITextureSection &a_rcOther)
{
    Assign(a_rcOther);
}

TGUITextureSection::~TGUITextureSection()
{
}

TGUITextureSection *TGUITextureSection::Clone() const
{
    return new TGUITextureSection(*this);
}

void TGUITextureSection::Assign(const TGUITextureSection &a_rcOther)
{
    m_iTexture = a_rcOther.m_iTexture;
    m_strName = a_rcOther.m_strName;
    m_uiX = a_rcOther.m_uiX;
    m_uiY = a_rcOther.m_uiY;
    m_uiWidth = a_rcOther.m_uiWidth;
    m_uiHeight = a_rcOther.m_uiHeight;
    m_uiRotation = a_rcOther.m_uiRotation;
    m_bWrap = a_rcOther.m_bWrap;
    m_bMirrorX = a_rcOther.m_bMirrorX;
    m_bMirrorY = a_rcOther.m_bMirrorY;
}

void TGUITextureSection::Set(TINT16 a_iTexture, const TPString8 &a_rcName, TINT a_iX, TINT a_iY,
                             TINT a_iWidth, TINT a_iHeight, TINT a_iRotation, TBOOL a_bWrap,
                             TBOOL a_bMirrorX, TBOOL a_bMirrorY)
{
    m_iTexture = a_iTexture;
    m_strName = a_rcName;
    m_uiX = TUINT16(a_iX);
    m_uiY = TUINT16(a_iY);
    m_uiWidth = TUINT16(a_iWidth);
    m_uiHeight = TUINT16(a_iHeight);
    m_uiRotation = a_iRotation;
    m_bWrap = a_bWrap;
    m_bMirrorX = a_bMirrorX;
    m_bMirrorY = a_bMirrorY;
}
