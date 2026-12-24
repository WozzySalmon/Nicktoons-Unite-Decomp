#ifndef GAME_AGLOWMANAGERVIEW_H
#define GAME_AGLOWMANAGERVIEW_H

// A stand-in view of AGlowManager (include/game/AShadowManager.h, the object
// its TSingleton pointer at 0x80195D48 holds). AGlowManager::StartStunRing passes its argument (AGorillaBehaviour gives
// its owner) to StartRing with 2 and 0.
class AGlowManagerView {
public:
    void StartGlow(void *a_pOwner) __asm__("StartGlow__12AGlowManageri");
    void StartStunRing(void *a_pOwner) __asm__("StartStunRing__12AGlowManageri");

    void StartRing(void *a_pOwner, TINT a_iUnk1, TINT a_iUnk2) __asm__("StartRing__12AGlowManageriii");
    static AGlowManagerView *ms_pSingleton __asm__("_t10TSingleton1Z12AGlowManager.ms_pSingleton");
};

#endif
