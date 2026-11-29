#ifndef GAME_APLAYERENTITY_H
#define GAME_APLAYERENTITY_H

#include "game/ANTWorldEntity.h"

// A player entity, as far as AWeapon needs it. The classes between this and
// ANTWorldEntity (ANTCharEntity, AActor, ANTWorldEntityAnimated) are not
// declared yet, so their virtual slots and bytes are placeholders.
class APlayerEntity : public ANTWorldEntity {
public:
    static TClass ms_oClass;

    void Unk7F0A0190(TINT a_iUnk) __asm__("fn_7F0A0190");

    virtual void UnkSlot72() = 0;
    virtual void UnkSlot73() = 0;
    virtual void UnkSlot74() = 0;
    virtual void UnkSlot75() = 0;
    virtual void UnkSlot76() = 0;
    virtual void UnkSlot77() = 0;
    virtual void UnkSlot78() = 0;
    virtual void UnkSlot79() = 0;
    virtual void UnkSlot80() = 0;
    virtual void UnkSlot81() = 0;
    virtual void UnkSlot82() = 0;
    virtual void UnkSlot83() = 0;
    virtual void UnkSlot84() = 0;
    virtual void *Unk2A8() = 0; // slot 85

    TUINT8 m_aUnkD0[0x2E8 - 0xD0]; // 0xD0..0x2E7
    TINT m_iUnk2E8;                // 0x2E8
    TUINT8 m_aUnk2EC[0xC];         // 0x2EC..0x2F7
    TINT m_iUnk2F8;                // 0x2F8
    TUINT8 m_aUnk2FC[0x1C];        // 0x2FC..0x317
    void *m_pUnk318;               // 0x318
};

#endif
