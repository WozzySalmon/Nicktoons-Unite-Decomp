#ifndef GAME_TUNK80195D48_H
#define GAME_TUNK80195D48_H

// A stand-in view of TUnk7F1D9754 (include/game/TUnk7F1D9410.h, the object
// its TSingleton pointer at 0x80195D48 holds). TUnk7F1D9754::StartStunRing passes its argument (AGorillaBehaviour gives
// its owner) to StartRing with 2 and 0.
class TUnk80195D48 {
public:
    void StartGlow(void *a_pOwner) __asm__("StartGlow__12TUnk7F1D9754i");
    void StartStunRing(void *a_pOwner) __asm__("StartStunRing__12TUnk7F1D9754i");

    void StartRing(void *a_pOwner, TINT a_iUnk1, TINT a_iUnk2) __asm__("StartRing__12TUnk7F1D9754iii");
    static TUnk80195D48 *ms_pSingleton __asm__("_t10TSingleton1Z12TUnk7F1D9754.ms_pSingleton");
};

#endif
