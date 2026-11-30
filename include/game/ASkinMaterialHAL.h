#ifndef GAME_ASKINMATERIALHAL_H
#define GAME_ASKINMATERIALHAL_H

#include "game/ASkinMaterial.h"
#include "dolphin/gx.h"

class TOrderTable;

// The GameCube skin material (0x64 bytes), the platform implementation of
// OpenBarnyard's ASkinMaterialHAL. The word at 0x5C is left unset by the
// constructor. The code is in src/game/ASkinShaderHAL.cpp.
class ASkinMaterialHAL : public ASkinMaterial {
    TDECLARE_CLASS();

public:
    ASkinMaterialHAL();

    virtual void OnDestroy();
    virtual void PreRender();
    virtual void PostRender();
    virtual TBOOL Create(BLENDMODE a_eBlendMode);
    virtual void SetBlendMode(BLENDMODE a_eBlendMode);

    void SetOrderTable(TOrderTable *a_pOrderTable, TINT a_iUnk);
    TBOOL Unk7F04A264(TTexture *a_pTexture);

    TOrderTable *m_pOrderTable; // 0x58
    TINT m_iUnk5C;              // 0x5C, not set by the constructor
    TINT m_iUnk60;              // 0x60
};

#endif
