#ifndef GAME_APLAYERENTITY_H
#define GAME_APLAYERENTITY_H

#include "game/ANTWorldEntity.h"

// A player entity (0x540 bytes; its unit is game/Unk7F09B16C.cpp, its
// constructor fn_7F09B190). The classes between this and ANTWorldEntity
// (ANTCharEntity, constructor fn_7F078DE0, and ANTWorldEntityAnimated,
// fn_7F08494C) are not declared yet, so their bytes are padding
// here, and the virtual functions after ANTWorldEntity's 71 are declared in
// the order of APlayerEntity's main vtable (lbl_80058B28, slots 72-198),
// each under the name of the function in that slot. The types are guesses
// (void, no arguments) unless a comment gives the code that shows them: fix
// a slot's type here when your code calls it.
class APlayerEntity : public ANTWorldEntity {
public:
    static TClass ms_oClass;

    void Unk7F0A0190(TINT a_iUnk) __asm__("fn_7F0A0190");

    virtual void Unk7F086BE0() __asm__("fn_7F086BE0"); // slot 72
    virtual void Unk7F085164() __asm__("fn_7F085164"); // slot 73
    virtual void Unk7F0860B8() __asm__("fn_7F0860B8"); // slot 74
    virtual void Unk7F086A10() __asm__("fn_7F086A10"); // slot 75
    virtual void Unk7F085EEC() __asm__("fn_7F085EEC"); // slot 76
    virtual void Unk7F086BE8() __asm__("fn_7F086BE8"); // slot 77
    virtual void Unk7F086538() __asm__("fn_7F086538"); // slot 78
    virtual void Unk7F0867E8() __asm__("fn_7F0867E8"); // slot 79
    virtual void Unk7F086264() __asm__("fn_7F086264"); // slot 80
    virtual TBOOL Unk7F080388() __asm__("fn_7F080388"); // slot 81: AGameState tests it before adding a controller
    virtual void Unk7F0A7658() __asm__("fn_7F0A7658"); // slot 82
    virtual void Unk7F0A4EBC() __asm__("fn_7F0A4EBC"); // slot 83
    virtual void Unk7F0A7680() __asm__("fn_7F0A7680"); // slot 84
    virtual void *Unk7F0803B8() __asm__("fn_7F0803B8"); // slot 85: AWeapon reads the result
    virtual void Unk7F07FAA4() __asm__("fn_7F07FAA4"); // slot 86
    virtual void Unk7F07FAB0() __asm__("fn_7F07FAB0"); // slot 87
    virtual void Unk7F07FABC() __asm__("fn_7F07FABC"); // slot 88
    virtual void Unk7F07EB78() __asm__("fn_7F07EB78"); // slot 89
    virtual void Unk7F07EBF0() __asm__("fn_7F07EBF0"); // slot 90
    virtual void Unk7F0803C0() __asm__("fn_7F0803C0"); // slot 91
    virtual void Unk7F0803CC() __asm__("fn_7F0803CC"); // slot 92
    virtual void Unk7F07EB70() __asm__("fn_7F07EB70"); // slot 93
    virtual void Unk7F0A7624() __asm__("fn_7F0A7624"); // slot 94
    virtual void Unk7F0A6EC8() __asm__("fn_7F0A6EC8"); // slot 95
    virtual void Unk7F07CB10() __asm__("fn_7F07CB10"); // slot 96
    virtual void Unk7F0A763C() __asm__("fn_7F0A763C"); // slot 97
    virtual void Unk7F0A61F8() __asm__("fn_7F0A61F8"); // slot 98
    virtual void Unk7F07E24C() __asm__("fn_7F07E24C"); // slot 99
    virtual void Unk7F07E374() __asm__("fn_7F07E374"); // slot 100
    virtual void Unk7F07E49C() __asm__("fn_7F07E49C"); // slot 101
    virtual void Unk7F07E5C4() __asm__("fn_7F07E5C4"); // slot 102
    virtual void Unk7F07F1A4() __asm__("fn_7F07F1A4"); // slot 103
    virtual void Unk7F0A7644() __asm__("fn_7F0A7644"); // slot 104
    virtual void Unk7F0A764C() __asm__("fn_7F0A764C"); // slot 105
    virtual void Unk7F07EA70() __asm__("fn_7F07EA70"); // slot 106
    virtual void Unk7F080474() __asm__("fn_7F080474"); // slot 107
    virtual void Unk7F08047C() __asm__("fn_7F08047C"); // slot 108
    virtual void Unk7F0A4E68() __asm__("fn_7F0A4E68"); // slot 109
    virtual void Unk7F07FA60() __asm__("fn_7F07FA60"); // slot 110
    virtual void Unk7F080484() __asm__("fn_7F080484"); // slot 111
    virtual void Unk7F07FC00() __asm__("fn_7F07FC00"); // slot 112
    virtual void Unk7F08048C() __asm__("fn_7F08048C"); // slot 113
    virtual void Unk7F080490() __asm__("fn_7F080490"); // slot 114
    virtual void Unk7F080494() __asm__("fn_7F080494"); // slot 115
    virtual void Unk7F0804A0() __asm__("fn_7F0804A0"); // slot 116
    virtual void Unk7F0804A8() __asm__("fn_7F0804A8"); // slot 117
    virtual void Unk7F0804B0() __asm__("fn_7F0804B0"); // slot 118
    virtual void Unk7F0804B8() __asm__("fn_7F0804B8"); // slot 119
    virtual void Unk7F0804C0() __asm__("fn_7F0804C0"); // slot 120
    virtual void Unk7F0804C4() __asm__("fn_7F0804C4"); // slot 121
    virtual void Unk7F0A33AC() __asm__("fn_7F0A33AC"); // slot 122
    virtual void Unk7F0804D0() __asm__("fn_7F0804D0"); // slot 123
    virtual void Unk7F0A3AEC() __asm__("fn_7F0A3AEC"); // slot 124
    virtual void Unk7F0A3B64() __asm__("fn_7F0A3B64"); // slot 125
    virtual void Unk7F07BE88() __asm__("fn_7F07BE88"); // slot 126
    virtual void Unk7F0804F8() __asm__("fn_7F0804F8"); // slot 127
    virtual void Unk7F080504() __asm__("fn_7F080504"); // slot 128
    virtual void Unk7F07B170() __asm__("fn_7F07B170"); // slot 129
    virtual void Unk7F079A08() __asm__("fn_7F079A08"); // slot 130
    virtual void Unk7F079990() __asm__("fn_7F079990"); // slot 131
    virtual void Unk7F07A364() __asm__("fn_7F07A364"); // slot 132
    virtual void Unk7F0A03BC() __asm__("fn_7F0A03BC"); // slot 133
    virtual void Unk7F079730() __asm__("fn_7F079730"); // slot 134
    virtual void Unk7F09B89C() __asm__("fn_7F09B89C"); // slot 135
    virtual void Unk7F0797A4() __asm__("fn_7F0797A4"); // slot 136
    virtual void Unk7F079888() __asm__("fn_7F079888"); // slot 137
    virtual void Unk7F0A1BC4() __asm__("fn_7F0A1BC4"); // slot 138
    virtual void Unk7F080538() __asm__("fn_7F080538"); // slot 139
    virtual void Unk7F0A20B8() __asm__("fn_7F0A20B8"); // slot 140
    virtual void Unk7F0A1DC0() __asm__("fn_7F0A1DC0"); // slot 141
    virtual void Unk7F07F5BC() __asm__("fn_7F07F5BC"); // slot 142
    virtual void Unk7F080548() __asm__("fn_7F080548"); // slot 143
    virtual void Unk7F07BFF8() __asm__("fn_7F07BFF8"); // slot 144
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
    virtual void Unk7F0A3240() __asm__("fn_7F0A3240"); // slot 176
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

    TUINT8 m_aUnkD0[0x2E8 - 0xD0]; // 0xD0..0x2E7
    TINT m_iUnk2E8;                // 0x2E8
    TUINT8 m_aUnk2EC[0xC];         // 0x2EC..0x2F7
    TINT m_iUnk2F8;                // 0x2F8
    TUINT8 m_aUnk2FC[0x1C];        // 0x2FC..0x317
    void *m_pUnk318;               // 0x318
};

#endif
