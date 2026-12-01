#ifndef GAME_APLAYERENTITY_H
#define GAME_APLAYERENTITY_H

#include "game/ANTCharEntity.h"

class TUnk7F0AEAF8;
class AShield;
class APropBomb;

// A player entity (0x540 bytes; its unit is game/Unk7F09B16C.cpp, its
// constructor fn_7F09B190). Its own virtual functions, after
// ANTCharEntity's 144, are declared in the order of its main vtable
// (lbl_80058B28, slots 145-198), each under the name of the function in that
// slot; its overrides of earlier slots are not declared. The types are
// guesses (void, no arguments) unless a comment gives the code that shows
// them: fix a slot's type here when your code calls it.
class APlayerEntity : public ANTCharEntity {
public:
    static TClass ms_oClass;

    // The first argument is stored at 0x318, the name goes to ANTCharEntity.
    APlayerEntity(void *a_pUnk318, const TPString8 &a_rName) __asm__("fn_7F09B190");

    void Unk7F0A0190(TINT a_iUnk) __asm__("fn_7F0A0190");
    // AWeaponPhaseShift reads the weapon state and clears the collision mask.
    TINT Unk7F0A34A8() __asm__("fn_7F0A34A8");
    void Unk7F0A55FC() __asm__("fn_7F0A55FC");
    // TUnk7F01D234's functions (game/ACamera.cpp), called on this object.
    void Unk7F01D468() __asm__("Unk7F01D468__12TUnk7F01D234");
    void Unk7F01D494() __asm__("Unk7F01D494__12TUnk7F01D234");
    // Called by APlayerInputComponent when a controller event stops its repeats.
    void Unk7F09C8C8() __asm__("fn_7F09C8C8");
    void Unk7F0A5668(TINT a_iUnk) __asm__("fn_7F0A5668");
    // Called by AGiantClam when it grabs and releases a player.
    void Unk7F0A5498(TINT a_iUnk) __asm__("fn_7F0A5498");
    TINT Unk7F0A6F0C() __asm__("fn_7F0A6F0C");
    // The shield in this player's 0x3A8 slot (fn_7F0A5660).
    AShield *Unk7F0A5660() __asm__("fn_7F0A5660");
    ANTWorldEntity *Unk7F0A0CE8(TINT a_iUnk1, TINT a_iUnk2) __asm__("fn_7F0A0CE8");
    // Both clear the player's teleport/harvest state (fn_7F0A33DC,
    // fn_7F0A5E1C), called by APropPlayerTeleport.
    void Unk7F0A33DC() __asm__("fn_7F0A33DC");
    void Unk7F0A69BC(ANTWorldEntity *a_pOwner) __asm__("fn_7F0A69BC");
    TINT Unk7F0A69E0() __asm__("fn_7F0A69E0");
    void Unk7F0A6998(ANTCharEntity *a_pTarget) __asm__("fn_7F0A6998");
    void *Unk7F0A6A04(ANTCharEntity *a_pTarget) __asm__("fn_7F0A6A04");
    void Unk7F0A5E1C() __asm__("fn_7F0A5E1C");

    // Distance from this player's translation to the current camera.
    TFLOAT Unk7F07E8F8() __asm__("fn_7F07E8F8");

    virtual void Unk7F09FC4C() __asm__("fn_7F09FC4C"); // slot 145
    virtual void Unk7F0A2B08() __asm__("fn_7F0A2B08"); // slot 146
    virtual void Unk7F09CFE4() __asm__("fn_7F09CFE4"); // slot 147
    virtual void Unk7F09B9C8() __asm__("fn_7F09B9C8"); // slot 148
    virtual void Unk7F09C968() __asm__("fn_7F09C968"); // slot 149
    virtual void Unk7F09D14C() __asm__("fn_7F09D14C"); // slot 150
    virtual void Unk7F0A2D5C() __asm__("fn_7F0A2D5C"); // slot 151
    virtual void Unk7F0A2DE0() __asm__("fn_7F0A2DE0"); // slot 152
    virtual void Unk7F09C650() __asm__("fn_7F09C650"); // slot 153
    virtual void Unk7F0A3AE0() __asm__("fn_7F0A3AE0"); // slot 154
    virtual void Unk7F0A3BDC() __asm__("fn_7F0A3BDC"); // slot 155
    virtual void Unk7F0A3CFC() __asm__("fn_7F0A3CFC"); // slot 156
    virtual void Unk7F0A3D8C() __asm__("fn_7F0A3D8C"); // slot 157
    virtual void Unk158() = 0; // slot 158: pure
    virtual void Unk7F0A7654() __asm__("fn_7F0A7654"); // slot 159
    virtual void Unk7F0A56A8() __asm__("fn_7F0A56A8"); // slot 160
    virtual void Unk7F0A706C() __asm__("fn_7F0A706C"); // slot 161
    virtual void Unk7F0A76E4() __asm__("fn_7F0A76E4"); // slot 162
    virtual void Unk7F09C768() __asm__("fn_7F09C768"); // slot 163
    virtual void Unk7F09BDF0() __asm__("fn_7F09BDF0"); // slot 164
    virtual void Unk7F09D298() __asm__("fn_7F09D298"); // slot 165
    virtual void Unk7F0A2F74() __asm__("fn_7F0A2F74"); // slot 166
    virtual void Unk7F0A76E8() __asm__("fn_7F0A76E8"); // slot 167
    virtual void Unk7F0A76EC() __asm__("fn_7F0A76EC"); // slot 168
    virtual void Unk7F09D7D0() __asm__("fn_7F09D7D0"); // slot 169
    virtual void Unk7F0A76F0() __asm__("fn_7F0A76F0"); // slot 170
    virtual void Unk7F0A76F8() __asm__("fn_7F0A76F8"); // slot 171
    virtual void Unk7F0A76FC() __asm__("fn_7F0A76FC"); // slot 172
    virtual void Unk7F09D4EC() __asm__("fn_7F09D4EC"); // slot 173
    virtual void Unk7F09C758() __asm__("fn_7F09C758"); // slot 174
    virtual void Unk7F09C7FC() __asm__("fn_7F09C7FC"); // slot 175
    virtual void Unk7F0A3240() __asm__("fn_7F0A3240"); // slot 176: AFlyThroughState::OnInsertion calls it
    virtual void Unk7F0A3260() __asm__("fn_7F0A3260"); // slot 177
    virtual void Unk7F0A3318() __asm__("fn_7F0A3318"); // slot 178
    virtual void Unk7F0A3E30() __asm__("fn_7F0A3E30"); // slot 179
    virtual void Unk7F0A3E70() __asm__("fn_7F0A3E70"); // slot 180
    virtual void Unk7F0A3F30() __asm__("fn_7F0A3F30"); // slot 181
    virtual void Unk7F0A3F80() __asm__("fn_7F0A3F80"); // slot 182
    virtual void Unk7F0A4044() __asm__("fn_7F0A4044"); // slot 183
    virtual void Unk7F0A4120() __asm__("fn_7F0A4120"); // slot 184
    virtual void Unk7F0A41E4() __asm__("fn_7F0A41E4"); // slot 185
    virtual void Unk7F0A428C() __asm__("fn_7F0A428C"); // slot 186
    virtual void Unk7F0A433C() __asm__("fn_7F0A433C"); // slot 187
    virtual void Unk7F0A7704() __asm__("fn_7F0A7704"); // slot 188
    virtual void Unk7F0A4400() __asm__("fn_7F0A4400"); // slot 189
    virtual void Unk7F0A46B0() __asm__("fn_7F0A46B0"); // slot 190
    virtual void Unk7F0A4940() __asm__("fn_7F0A4940"); // slot 191
    virtual void Unk7F0A7708() __asm__("fn_7F0A7708"); // slot 192
    virtual void Unk7F0A7710() __asm__("fn_7F0A7710"); // slot 193
    virtual void Unk7F0A7714() __asm__("fn_7F0A7714"); // slot 194
    virtual void Unk195() = 0; // slot 195: pure
    virtual void Unk7F0A771C() __asm__("fn_7F0A771C"); // slot 196
    virtual void Unk7F0A7724() __asm__("fn_7F0A7724"); // slot 197
    virtual void Unk7F0A772C() __asm__("fn_7F0A772C"); // slot 198

    TUINT8 m_aUnk2E0[0x4];        // 0x2E0..0x2E3
    TINT m_iUnk2E4;               // 0x2E4: AWeaponQuarterBackGear's state test
    TINT m_iUnk2E8;                // 0x2E8
    TUINT8 m_aUnk2EC[0x8];         // 0x2EC..0x2F3
    TINT m_iUnk2F4;               // 0x2F4: AWeaponQuarterBackGear's state test
    TINT m_iUnk2F8;                // 0x2F8
    TUINT8 m_aUnk2FC[0x14];        // 0x2FC..0x30F
    TINT m_iUnk310;                // 0x310: read by APlayerInputComponent's camera-key handler
    TINT m_iUnk314;                // 0x314: player id copied by APickup2
    TINT m_pUnk318;                // 0x318: the player index used for respawns
    TUINT8 m_aUnk31C[0x4];         // 0x31C..0x31F
    APropBomb *m_pUnk320;         // 0x320: the bomb a player is carrying
    TUINT8 m_aUnk324[0x1C];          // 0x324..0x33F
    TINT m_iUnk340;                  // 0x340: the player's held prop flag
    TUINT8 m_aUnk344[0x44C - 0x344]; // 0x344..0x44B
    TUnk7F0AEAF8 *m_pUnk44C;       // 0x44C: ADannyBehaviour's slot 25
    TUINT8 m_aUnk450[0x4DC - 0x450]; // 0x450..0x4DB
    TINT m_iUnk4DC;                // 0x4DC: ATriggerCounter's slot 43
    void *m_pUnk4E0;               // 0x4E0: the entity whose slot 24 APlayerInputComponent reads
    TUINT8 m_aUnk4E4[0x528 - 0x4E4]; // 0x4E4..0x527
    TUINT32 m_uiFlags528;          // 0x528: set by AHardDeathZone
    TUINT8 m_aUnk52C[0x540 - 0x52C]; // 0x52C..0x53F (the TClass size is 0x540)
};

#endif
