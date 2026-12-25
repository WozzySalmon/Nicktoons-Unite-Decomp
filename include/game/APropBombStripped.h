#ifndef GAME_APROPBOMBSTRIPPED_H
#define GAME_APROPBOMBSTRIPPED_H

// Stand-in for an inline member removed by the original linker: its
// "centreway" string sits between TRenderName's message and the texture
// factory strings in this unit's .rodata.
class APropBombStripped {
public:
    static TSTRIPPED const TCHAR *Get();
};

inline const TCHAR *APropBombStripped::Get()
{
    return "centreway";
}

#endif
