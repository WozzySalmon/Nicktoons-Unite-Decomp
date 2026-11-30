#ifndef GAME_TUNK7F01F154_H
#define GAME_TUNK7F01F154_H

// The 0xB8-byte health/walk-bar element fn_7F01F154 constructs in place at
// the end of a boss's constructor. The walker passes it to
// AEnemyBoss::Unk7F0C3B14. Its vtable is lbl_80047540.
class TUnk7F01F154 {
public:
    TUnk7F01F154(void *a_pOwner) __asm__("fn_7F01F154");

    TUINT8 m_aUnk00[0xB8]; // 0x00..0xB7
};

#endif
