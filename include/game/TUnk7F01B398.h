#ifndef GAME_TUNK7F01B398_H
#define GAME_TUNK7F01B398_H

class ANTWorldEntity;

// The 0xB8-byte message-box element fn_7F01B398 constructs in memory the
// caller allocated (it receives the boss as its second argument). The
// sibling constructor fn_7F01C4FC is in ALetterBoxHudElement.h.
class TUnk7F01B398 {
public:
    TUnk7F01B398(ANTWorldEntity *a_pOwner) __asm__("fn_7F01B398");
};

#endif
