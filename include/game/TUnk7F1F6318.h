#ifndef GAME_TUNK7F1F6318_H
#define GAME_TUNK7F1F6318_H

// Placeholder for the 0xC-byte object at AProjectileFlareFalling+0x4C. Its
// own unit is still the original's code, so the constructor keeps its
// address's name; it calls fn_7F1F6434. The destructor (the original
// fn_7F1F6348) frees the object only when its flag's low bit is set.
class TUnk7F1F6318 {
public:
    TUnk7F1F6318() __asm__("fn_7F1F6318");
    ~TUnk7F1F6318();

    TUINT8 m_aUnk0[0xC];
};

#endif
