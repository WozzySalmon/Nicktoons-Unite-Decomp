#ifndef GAME_TUNK80195D48_H
#define GAME_TUNK80195D48_H

// The object lbl_80195D48 points to. Its unit (game/Unk7F1D9410.cpp) is not
// decompiled yet. TUnk7F1D9754::Unk7F1D9870 passes its argument (AGorillaBehaviour gives
// its owner) to Unk7F1D9898 with 2 and 0.
class TUnk80195D48 {
public:
    void Unk7F1D9818(void *a_pOwner) __asm__("Unk7F1D9818__12TUnk7F1D9754i");
    void Unk7F1D9870(void *a_pOwner) __asm__("Unk7F1D9870__12TUnk7F1D9754i");

    void Unk7F1D9898(void *a_pOwner, TINT a_iUnk1, TINT a_iUnk2) __asm__("Unk7F1D9898__12TUnk7F1D9754iii");
    static TUnk80195D48 *ms_pSingleton __asm__("lbl_80195D48");
};

#endif
