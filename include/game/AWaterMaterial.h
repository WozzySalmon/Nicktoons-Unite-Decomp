#ifndef GAME_AWATERMATERIAL_H
#define GAME_AWATERMATERIAL_H

#include "toshi/TMaterial.h"

// The water material (0x54 bytes). Its destructor is implicit (emitted
// after the shader's inline functions); its one new function keeps its
// address's name. The code is in src/game/AWaterShader.cpp.
class AWaterMaterial : public TMaterial {
    TDECLARE_CLASS();

public:
    virtual void SetUnk50(TINT a_iUnk) __asm__("fn_7F04EAB0");

    TUINT8 m_aUnk48[0x8]; // 0x48
    TINT m_iUnk50;        // 0x50
};

#endif
