#ifndef GAME_TUNK80195D48_H
#define GAME_TUNK80195D48_H

// A stand-in view of TUnk7F1D9754 (include/game/TUnk7F1D9410.h, the object
// its TSingleton pointer at 0x80195D48 holds). TUnk7F1D9754::Unk7F1D9870 passes its argument (AGorillaBehaviour gives
// its owner) to Unk7F1D9898 with 2 and 0.
class TUnk80195D48 {
public:
    void Unk7F1D9818(void *a_pOwner) __asm__("Unk7F1D9818__12TUnk7F1D9754i");
    void Unk7F1D9870(void *a_pOwner) __asm__("Unk7F1D9870__12TUnk7F1D9754i");

    void Unk7F1D9898(void *a_pOwner, TINT a_iUnk1, TINT a_iUnk2) __asm__("Unk7F1D9898__12TUnk7F1D9754iii");
    static TUnk80195D48 *ms_pSingleton __asm__("_t10TSingleton1Z12TUnk7F1D9754.ms_pSingleton");
};

#endif
