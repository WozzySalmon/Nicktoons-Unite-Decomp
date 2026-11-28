#ifndef GAME_AWATERSHADER_H
#define GAME_AWATERSHADER_H

#include "toshi/TShader.h"
#include "toshi/TSingleton.h"

// The water shader (0x34 bytes). No Toshi decomp has it, so its own
// functions keep their addresses' names and their arguments are unknown;
// its members aren't used in its unit. No code stores its vtable, its
// material's or its mesh's. The file defines the shader first (the vtables
// come out in the reverse order). Its destructor and own functions are
// inline, emitted after the static initialiser in the order of their
// definitions below. The code is in src/game/AWaterShader.cpp.
class AWaterShader : public TShader, public TSingleton<AWaterShader> {
    TDECLARE_CLASS();

public:
    virtual ~AWaterShader() {}

    virtual TBOOL Create();

    virtual TBOOL Unk11() __asm__("fn_7F04ED44");
    virtual void Unk12() __asm__("fn_7F04ED4C");
    virtual void Unk13() = 0;
    virtual void Unk14() = 0;
    virtual void Unk15() = 0;
    virtual void Unk16() __asm__("fn_7F04ED50");
    virtual void Unk17() __asm__("fn_7F04ED54");
    virtual TBOOL Unk18() __asm__("fn_7F04ED58");
    virtual TBOOL Unk19() __asm__("fn_7F04ED60");
    virtual void Unk20() __asm__("fn_7F04ED68");

    TUINT8 m_aUnk10[0x24]; // 0x10
};

inline TBOOL AWaterShader::Unk11() { return TFALSE; }
inline void AWaterShader::Unk12() {}
inline void AWaterShader::Unk16() {}
inline void AWaterShader::Unk17() {}
inline TBOOL AWaterShader::Unk18() { return TTRUE; }
inline TBOOL AWaterShader::Unk19() { return TTRUE; }
inline void AWaterShader::Unk20() {}

#endif
