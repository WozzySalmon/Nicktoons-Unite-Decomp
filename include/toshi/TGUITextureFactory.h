#ifndef TOSHI_TGUITEXTUREFACTORY_H
#define TOSHI_TGUITEXTUREFACTORY_H

#include "toshi/TObject.h"

class TPString8;

// Gives the GUI's textures by ID; the game implements it
// (AGUITextureFactory). As in OpenBarnyard (TGUI/TGUITextureFactory.h); the
// code is in src/toshi/TGUITextureFactory.cpp.
class TGUITextureFactory : public TObject {
    TDECLARE_CLASS();

public:
    // The values are unknown.
    enum TextureFlag {
    };

    TGUITextureFactory();
    virtual ~TGUITextureFactory();

    virtual TINT16 GetTextureID(const TPString8 &a_rcName) = 0;
    virtual TINT16 FindTextureID(const TPString8 &a_rcName) = 0;
    virtual const TPString8 &GetTextureName(TINT16 a_iID) const = 0;
    virtual TINT16 GetTextureWidth(TINT16 a_iID) const = 0;
    virtual TINT16 GetTextureHeight(TINT16 a_iID) const = 0;
    virtual TBOOL GetTextureFlag(TINT16 a_iID, TextureFlag a_eFlag) const = 0;
    virtual void SetTextureFlag(TINT16 a_iID, TextureFlag a_eFlag, TBOOL a_bValue) = 0;
    virtual TINT16 GetFirstTextureID() const = 0;
    virtual TINT16 GetNextTextureID(TINT16 a_iID) const = 0;
};

#endif
