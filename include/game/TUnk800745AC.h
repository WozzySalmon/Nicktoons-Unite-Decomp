#ifndef GAME_TUNK800745AC_H
#define GAME_TUNK800745AC_H

// Stand-in for an inline member removed by the original linker: its
// "centreway" string sits between TRenderName's message and the texture
// factory strings in this unit's .rodata.
class TUnk800745AC {
public:
    static TSTRIPPED const TCHAR *Get();
};

inline const TCHAR *TUnk800745AC::Get()
{
    return "centreway";
}

#endif
