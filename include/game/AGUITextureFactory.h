#ifndef GAME_AGUITEXTUREFACTORY_H
#define GAME_AGUITEXTUREFACTORY_H

#include "toshi/TGUITextureFactory.h"
#include "game/ASpriteMaterial.h"
#include "toshi/TPString8.h"
#include "toshi/TTextureResource.h"
#include "toshi/TArray.h"
#include "toshi/TRefCounted.h"

class ATextureLibrary;
class TTexture;

class ATextureLibrary : public TRefCounted {
public:
    TUINT8 m_aUnk04[0x14];      // 0x4..0x17
    TINT m_iUseCount;              // 0x18: the loading world counts its uses
    ASpriteTexture *m_pTexture; // 0x1C

    // TRef calls Delete when the count reaches zero; fn_7F05AB6C is the
    // original's release of this object.
    void Delete() __asm__("Release__14AT2TextureNode");
};

// The renderer's material library manager (fn_7F036BD4+0x60). Its slot 6
// (+0x28) gives the sprite material that owns the texture resource.
class AMaterialLibraryManagerView {
public:
    virtual void Unk00(); // slot 1
    virtual void Unk01(); // slot 2
    virtual void Unk02(); // slot 3
    virtual void Unk03(); // slot 4
    virtual void Unk04(); // slot 5
    virtual ASpriteMaterial *Unk05(); // slot 6

    virtual void Unk06(); // slot 7
    virtual void Unk07(); // slot 8
    virtual void Unk08(TINT); // slot 9
    virtual void Unk09(); // slot 10
    virtual void Unk10(); // slot 11
    virtual void Unk11(); // slot 12
    virtual void Unk12(TINT); // slot 13
};

class TTextureFactoryHALView {
public:
    TUINT8 m_aUnk00[8]; // 0x0
    TINT m_iUnk8; // 0x8: default texture

    static TTextureFactoryHALView *ms_pSingleton __asm__("g_pTextureFactory");
};

class ASpriteShaderView {
public:
    virtual void Unk00(); // slot 1
    virtual void Unk01(); // slot 2
    virtual void Unk02(); // slot 3
    virtual void Unk03(); // slot 4
    virtual void Unk04(); // slot 5
    virtual void Unk05(); // slot 6
    virtual void Unk06(); // slot 7
    virtual void Unk07(); // slot 8
    virtual void Unk08(); // slot 9
    virtual void Unk09(); // slot 10
    virtual void Unk10(); // slot 11
    virtual ASpriteMaterial *Unk12(TINT); // slot 13

    static ASpriteShaderView *ms_pSingleton __asm__("_t10TSingleton1Z13ASpriteShader.ms_pSingleton");
};

// The GUI's texture factory (0x24 bytes), in src/game/AGUITextureFactory.cpp.
// The texture list and its methods are OpenJPOG's
// PGUITRTextureFactory; here the texture IDs are TINT16 and the factory also
// keeps an unnamed TString8 at 0x14 (used to build the file name in
// LoadTTexture).
class AGUITextureFactory : public TGUITextureFactory {
    TDECLARE_CLASS();

public:
    class Texture {
    public:
        Texture(const TPString8 &a_rName, AGUITextureFactory *a_pFactory, TBOOL a_bValidate);
        ~Texture();

        void Validate();
        void Invalidate(TBOOL a_bMode);
        const TPString8 &GetName() const;
        TBOOL GetFlag(TextureFlag a_eFlag) const;
        void SetFlag(TextureFlag a_eFlag, TBOOL a_bValue);

        TPString8 m_sName;                // 0x0
        AGUITextureFactory *m_pFactory;   // 0x4
        ASpriteMaterial *m_pMaterial;     // 0x8
        ASpriteTexture *m_pTextureResource; // 0xC
        TINT m_iWidth;                    // 0x10
        TINT m_iHeight;                   // 0x14
        TUINT32 m_eFlags;                 // 0x18
        void *m_pUnk1C;                   // 0x1C
    };

    AGUITextureFactory();
    virtual ~AGUITextureFactory();

    virtual TINT16 GetTextureID(const TPString8 &a_rcName);                 // slot 4
    virtual TINT16 FindTextureID(const TPString8 &a_rcName);                // slot 5
    virtual const TPString8 &GetTextureName(TINT16 a_iID) const;            // slot 6
    virtual TINT16 GetTextureWidth(TINT16 a_iID) const;                     // slot 7
    virtual TINT16 GetTextureHeight(TINT16 a_iID) const;                    // slot 8
    virtual TBOOL GetTextureFlag(TINT16 a_iID, TextureFlag a_eFlag) const;   // slot 9
    virtual void SetTextureFlag(TINT16 a_iID, TextureFlag a_eFlag, TBOOL a_bValue); // slot 10
    virtual TINT16 GetFirstTextureID() const;                               // slot 11
    virtual TINT16 GetNextTextureID(TINT16 a_iID) const;                     // slot 12
    virtual TINT16 ReserveTextureID(const TPString8 &a_rcName);              // slot 13
    virtual TBOOL IsTextureIDValid(TINT16 a_iID) const;                      // slot 14
    virtual TINT LoadTTexture(const TPString8 &a_rcName, TINT &a_rWidth, TINT &a_rHeight); // slot 15

    void Create(void *a_pDisplayContext);
    void InvalidateAll();
    void ValidateAll();
    Texture *GetTexture(TINT16 a_iID) const;
    TINT16 AllocatedTextureID();
    TBOOL IsAlphaBinary(const TUINT8 *a_pData, TINT a_iUnk, TINT a_iRows, TINT a_iColumns, TINT a_iStride);

    TArray<Texture *> m_oTextures; // 0x4
    TString8 m_oBasePath;             // 0x14
    void *m_pDisplayContext;       // 0x20
};

#endif
