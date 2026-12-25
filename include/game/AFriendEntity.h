#ifndef GAME_AFRIENDENTITY_H
#define GAME_AFRIENDENTITY_H

#include "game/ANTCharEntity.h"
#include "game/ASandyHudBar.h"
#include "game/ACharacterVoice.h"

class TPString8;

// A friend character (0x2F0 bytes), the parent of the playable companions
// (ASandy...). Its unit, game/ASortedRefs.cpp, is decompiled in
// game/AFriendEntity.cpp. The main vtable is _vt.13AFriendEntity (slots
// 145-149: Unk145, Unk146, Unk147, Unk148, Unk149); the TObject subobject's
// is _vt.13AFriendEntity.7TObject.
class AFriendEntity : public ANTCharEntity {
public:
    static TClass ms_oClass;
    AFriendEntity();
    AFriendEntity(const TPString8 &a_rName);

    virtual TClass *GetClass() const;
    static TObject *CreateTObject();
    static TObject *CreateTObjectInPlace(void *a_pPtr);
    static void InitialiseClass();
    static void DeinitialiseClass();

    virtual ~AFriendEntity(); // slot 1

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void OnDeath();                     // slot 46
    virtual TBOOL IsPlayerControlled();                    // slot 81

    // Slots 145 and 146: AFriendEntity::IsIgnoredByEnemies
    // returns r3=0, and PlayIfNotPlaying forwards its argument to
    // AAnimatableObject::IsPlayingAnimation, whose other asm callers pass pooled-string addresses.
    virtual TBOOL IsIgnoredByEnemies();                         // slot 145
    virtual TBOOL PlayIfNotPlaying(const TPString8 &a_rName); // slot 146
    virtual void HideHudElement();                          // slot 147
    virtual void Unk148();                          // slot 148
    virtual void SayFollowMe();                          // slot 149

    void CreateHelper();
    void SetHudElement(ASandyHudBar *a_pHudElement);
    void ShowHudElement(TINT a_iShow);
    void SayMaybe(TINT a_iCue, TINT a_iRange);
    void SetIdleCue(TINT a_iIdleCue);
    void SetIdleSound(TINT a_iChance, TFLOAT a_f1, TFLOAT a_f2);

    ASandyHudBar *m_pHudElement;  // 0x2E0
    TINT m_iIntroOver;               // 0x2E4
    ACharacterVoice *m_pHelper;      // 0x2E8
    TUINT8 m_aUnk2EC[0x4];        // 0x2EC..0x2EF
};

// The original emits these after the static initialiser, in this order.
inline TBOOL AFriendEntity::IsIgnoredByEnemies() { return TFALSE; }
inline TBOOL AFriendEntity::IsPlayerControlled() { return m_iPossessed; }
inline void AFriendEntity::Unk148() {}
inline void AFriendEntity::SayFollowMe() {}

#endif
