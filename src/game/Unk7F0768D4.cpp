// Unit 0x7F0768D4-0x7F0777E4: the AI state helpers before TUnkRecordArray (no constants).
#include <new>
#include "game/TUnk8019599C.h"

// The character-state tests (other units call them by their addresses).
TBOOL IsPlayerAttack(TINT a_iState) __asm__("fn_7F0776EC");

TBOOL IsEnemyAttack(TINT a_iState) __asm__("fn_7F077700");

TBOOL IsPropAttack(TINT a_iState) __asm__("fn_7F077714");

TBOOL IsPickupMessage(TINT a_iState) __asm__("fn_7F0777D0");

TBOOL IsAttack(TINT a_iState) __asm__("fn_7F07768C");

TBOOL ShowsHitEffect(TINT a_iState) __asm__("fn_7F077728");

TINT GetHitEffectKind(TINT a_iState) __asm__("fn_7F077784");

// The tuning-table lookup: a character state's id selects a word of the
// table at +4 of the tuning-data singleton (the table's layout is unknown).
TINT GetAttackDamage(TINT a_iState) __asm__("fn_7F0768D4");

TINT GetAttackPlayer(TINT a_iState) __asm__("fn_7F076FD0");

TINT GetAttackKnockback(TINT a_iState) __asm__("fn_7F077050");

TINT GetAttackDamage(TINT a_iState)
{
    TINT *aiTable = TUnk8019599C::ms_pSingleton->m_piUnk04;
    switch (a_iState) {
    case 0x1:
        return aiTable[0x8 / 4];
    case 0x2:
        return aiTable[0xC / 4];
    case 0x3:
        return aiTable[0x10 / 4];
    case 0x4:
        return aiTable[0x44 / 4];
    case 0x5:
        return aiTable[0x44 / 4];
    case 0x8:
        return aiTable[0xC4 / 4];
    case 0x9:
        return aiTable[0xC8 / 4];
    case 0xA:
        return aiTable[0xCC / 4];
    case 0xB:
        return aiTable[0xD0 / 4];
    case 0xC:
        return aiTable[0xD4 / 4];
    case 0xD:
        return aiTable[0xD8 / 4];
    case 0x6:
        return aiTable[0xDC / 4];
    case 0x7:
        return aiTable[0xE0 / 4];
    case 0xE:
        return aiTable[0x14 / 4];
    case 0xF:
        return aiTable[0x18 / 4];
    case 0x12:
        return aiTable[0x1C / 4];
    case 0x13:
        return aiTable[0x20 / 4];
    case 0x14:
        return aiTable[0x24 / 4];
    case 0x15:
        return aiTable[0x28 / 4];
    case 0x20:
        return aiTable[0x3C / 4];
    case 0x21:
        return aiTable[0x40 / 4];
    case 0x23:
        return aiTable[0x5C / 4];
    case 0x22:
        return aiTable[0x48 / 4];
    case 0x24:
        return aiTable[0x9C / 4];
    case 0x25:
        return aiTable[0xA0 / 4];
    case 0x27:
        return aiTable[0xA4 / 4];
    case 0x26:
        return aiTable[0xA4 / 4];
    case 0x16:
        return aiTable[0x2C / 4];
    case 0x17:
        return aiTable[0x30 / 4];
    case 0x18:
        return aiTable[0x34 / 4];
    case 0x19:
        return aiTable[0x38 / 4];
    case 0x1B:
        return aiTable[0xBC / 4];
    case 0x1C:
        return aiTable[0xBC / 4];
    case 0x1A:
        return aiTable[0xBC / 4];
    case 0x2C:
        return aiTable[0x6C / 4];
    case 0x2D:
        return aiTable[0x70 / 4];
    case 0x2E:
        return aiTable[0x74 / 4];
    case 0x2F:
        return aiTable[0xA8 / 4];
    case 0x30:
        return aiTable[0xAC / 4];
    case 0x31:
        return aiTable[0xF8 / 4];
    case 0x32:
        return aiTable[0xFC / 4];
    case 0x1E:
        return aiTable[0x10C / 4];
    case 0x1F:
        return aiTable[0x10C / 4];
    case 0x1D:
        return aiTable[0x10C / 4];
    case 0x34:
        return aiTable[0x12C / 4];
    case 0x35:
        return aiTable[0x130 / 4];
    case 0x33:
        return aiTable[0x174 / 4];
    case 0x36:
        return aiTable[0x134 / 4];
    case 0x37:
        return aiTable[0x138 / 4];
    case 0x28:
        return aiTable[0x4C / 4];
    case 0x29:
        return aiTable[0x50 / 4];
    case 0x2A:
        return aiTable[0x54 / 4];
    case 0x2B:
        return aiTable[0x58 / 4];
    case 0x38:
        return aiTable[0x11C / 4];
    case 0x6F:
        return aiTable[0x94 / 4];
    case 0x87:
        return aiTable[0x98 / 4];
    case 0x59:
        return aiTable[0x100 / 4];
    case 0x68:
        return aiTable[0xE8 / 4];
    case 0x58:
        return aiTable[0xE4 / 4];
    case 0x6B:
        return aiTable[0xEC / 4];
    case 0x6C:
        return aiTable[0xF0 / 4];
    case 0x6D:
        return aiTable[0xF4 / 4];
    case 0x3B:
        return aiTable[0x60 / 4];
    case 0x3C:
        return aiTable[0x64 / 4];
    case 0x3D:
        return aiTable[0x68 / 4];
    case 0x3E:
        return aiTable[0x4 / 4];
    case 0x3F:
        return aiTable[0x78 / 4];
    case 0x40:
        return aiTable[0x7C / 4];
    case 0x41:
        return aiTable[0x80 / 4];
    case 0x42:
        return aiTable[0x84 / 4];
    case 0x4C:
        return aiTable[0x120 / 4];
    case 0x4D:
        return aiTable[0x124 / 4];
    case 0x4E:
        return aiTable[0x128 / 4];
    case 0x43:
        return aiTable[0xB0 / 4];
    case 0x44:
        return aiTable[0xB4 / 4];
    case 0x45:
        return aiTable[0xB8 / 4];
    case 0x46:
        return aiTable[0x88 / 4];
    case 0x47:
        return aiTable[0x8C / 4];
    case 0x48:
        return aiTable[0x90 / 4];
    case 0x49:
        return aiTable[0x110 / 4];
    case 0x4A:
        return aiTable[0x114 / 4];
    case 0x4B:
        return aiTable[0x118 / 4];
    case 0x4F:
        return aiTable[0x13C / 4];
    case 0x50:
        return aiTable[0x104 / 4];
    case 0x51:
        return aiTable[0x108 / 4];
    case 0x54:
        return aiTable[0x148 / 4];
    case 0x55:
        return aiTable[0x14C / 4];
    case 0x56:
        return aiTable[0x150 / 4];
    case 0x57:
        return aiTable[0x154 / 4];
    case 0x52:
        return aiTable[0x140 / 4];
    case 0x53:
        return aiTable[0x144 / 4];
    case 0x5A:
        return aiTable[0x158 / 4];
    case 0x5B:
        return aiTable[0x15C / 4];
    case 0x5E:
        return aiTable[0x160 / 4];
    case 0x5F:
        return aiTable[0x164 / 4];
    case 0x60:
        return aiTable[0x168 / 4];
    case 0x61:
        return aiTable[0x16C / 4];
    case 0x62:
        return aiTable[0x170 / 4];
    case 0x64:
        return aiTable[0x17C / 4];
    case 0x63:
        return aiTable[0x178 / 4];
    default:
        return 0;
    }
}

TINT GetAttackPlayer(TINT a_iState)
{
    switch (a_iState) {
    case 0x1:
    case 0x2:
    case 0x3:
    case 0x4:
    case 0x5:
    case 0x6:
    case 0x7:
    case 0x8:
    case 0x9:
    case 0xA:
    case 0xB:
    case 0xC:
    case 0xD:
        return 0;
    case 0xE:
    case 0xF:
    case 0x10:
    case 0x11:
    case 0x12:
    case 0x13:
    case 0x14:
    case 0x15:
        return 1;
    case 0x20:
    case 0x21:
    case 0x22:
    case 0x23:
    case 0x24:
    case 0x25:
    case 0x26:
    case 0x27:
        return 2;
    case 0x16:
    case 0x17:
    case 0x18:
    case 0x19:
    case 0x1A:
    case 0x1B:
    case 0x1C:
    case 0x1D:
    case 0x1E:
    case 0x1F:
        return 3;
    case 0x28:
        return 0;
    case 0x29:
        return 1;
    case 0x2A:
        return 3;
    case 0x2B:
        return 2;
    case 0x2C:
    case 0x2D:
    case 0x2E:
    case 0x2F:
    case 0x30:
    case 0x31:
    case 0x32:
    case 0x33:
    case 0x34:
    case 0x35:
    case 0x36:
    case 0x37:
        return 3;
    case 0x6F:
        return 2;
    default:
        return 5;
    }
}

TINT GetAttackKnockback(TINT a_iState)
{
    TINT *aiTable = *reinterpret_cast<TINT **>(TUnk8019599C::ms_pSingleton->m_aUnk10);
    switch (a_iState) {
    case 0x1:
        return aiTable[0x4 / 4];
    case 0x2:
        return aiTable[0x8 / 4];
    case 0x3:
        return aiTable[0xC / 4];
    case 0x5:
        return aiTable[0x3C / 4];
    case 0x4:
        return aiTable[0x3C / 4];
    case 0x8:
        return aiTable[0xB4 / 4];
    case 0x9:
        return aiTable[0xB8 / 4];
    case 0xA:
        return aiTable[0xBC / 4];
    case 0xB:
        return aiTable[0xC0 / 4];
    case 0xC:
        return aiTable[0xC4 / 4];
    case 0xD:
        return aiTable[0xC8 / 4];
    case 0xE:
        return aiTable[0x14 / 4];
    case 0xF:
        return aiTable[0x18 / 4];
    case 0x12:
        return aiTable[0x1C / 4];
    case 0x13:
        return aiTable[0x20 / 4];
    case 0x14:
        return aiTable[0x24 / 4];
    case 0x15:
        return aiTable[0x28 / 4];
    case 0x18:
        return aiTable[0x2C / 4];
    case 0x16:
        return aiTable[0x2C / 4];
    case 0x17:
        return aiTable[0x30 / 4];
    case 0x19:
        return aiTable[0x30 / 4];
    case 0x1A:
        return aiTable[0xAC / 4];
    case 0x1C:
        return aiTable[0xAC / 4];
    case 0x1B:
        return aiTable[0xAC / 4];
    case 0x2C:
        return aiTable[0x64 / 4];
    case 0x2D:
        return aiTable[0x68 / 4];
    case 0x2E:
        return aiTable[0x6C / 4];
    case 0x2F:
        return aiTable[0xE0 / 4];
    case 0x30:
        return aiTable[0xE4 / 4];
    case 0x31:
        return aiTable[0xD8 / 4];
    case 0x32:
        return aiTable[0xDC / 4];
    case 0x33:
        return aiTable[0x13C / 4];
    case 0x20:
        return aiTable[0x34 / 4];
    case 0x21:
        return aiTable[0x38 / 4];
    case 0x22:
        return aiTable[0x40 / 4];
    case 0x23:
        return aiTable[0x54 / 4];
    case 0x24:
        return aiTable[0xA0 / 4];
    case 0x25:
        return aiTable[0xA4 / 4];
    case 0x26:
        return aiTable[0xA8 / 4];
    case 0x27:
        return aiTable[0xA8 / 4];
    case 0x28:
        return aiTable[0x44 / 4];
    case 0x29:
        return aiTable[0x48 / 4];
    case 0x2A:
        return aiTable[0x4C / 4];
    case 0x2B:
        return aiTable[0x50 / 4];
    case 0x36:
        return aiTable[0x154 / 4];
    case 0x37:
        return aiTable[0x158 / 4];
    case 0x6F:
        return aiTable[0x98 / 4];
    case 0x59:
        return aiTable[0xE8 / 4];
    case 0x6B:
        return aiTable[0xFC / 4];
    case 0x6C:
        return aiTable[0x100 / 4];
    case 0x6D:
        return aiTable[0x104 / 4];
    case 0x3B:
        return aiTable[0x58 / 4];
    case 0x3C:
        return aiTable[0x5C / 4];
    case 0x3D:
        return aiTable[0x60 / 4];
    case 0x3E:
        return aiTable[0x0 / 4];
    case 0x3F:
        return aiTable[0x70 / 4];
    case 0x40:
        return aiTable[0x74 / 4];
    case 0x41:
        return aiTable[0x78 / 4];
    case 0x42:
        return aiTable[0x7C / 4];
    case 0x4C:
        return aiTable[0x80 / 4];
    case 0x4D:
        return aiTable[0x84 / 4];
    case 0x4E:
        return aiTable[0x88 / 4];
    case 0x43:
        return aiTable[0xCC / 4];
    case 0x44:
        return aiTable[0xD0 / 4];
    case 0x45:
        return aiTable[0xD4 / 4];
    case 0x46:
        return aiTable[0x8C / 4];
    case 0x47:
        return aiTable[0x90 / 4];
    case 0x48:
        return aiTable[0x94 / 4];
    case 0x49:
        return aiTable[0x108 / 4];
    case 0x4A:
        return aiTable[0x10C / 4];
    case 0x4F:
        return aiTable[0x118 / 4];
    case 0x50:
        return aiTable[0x11C / 4];
    case 0x51:
        return aiTable[0x120 / 4];
    case 0x52:
        return aiTable[0x124 / 4];
    case 0x53:
        return aiTable[0x128 / 4];
    case 0x54:
        return aiTable[0x12C / 4];
    case 0x55:
        return aiTable[0x130 / 4];
    case 0x56:
        return aiTable[0x134 / 4];
    case 0x57:
        return aiTable[0x138 / 4];
    case 0x5E:
        return aiTable[0x140 / 4];
    case 0x5F:
        return aiTable[0x144 / 4];
    case 0x60:
        return aiTable[0x148 / 4];
    case 0x61:
        return aiTable[0x14C / 4];
    case 0x62:
        return aiTable[0x150 / 4];
    case 0x5A:
        return aiTable[0xEC / 4];
    case 0x5B:
        return aiTable[0xF0 / 4];
    case 0x5C:
        return aiTable[0xF4 / 4];
    case 0x5D:
        return aiTable[0xF8 / 4];
    case 0x64:
        return aiTable[0x10 / 4];
    default:
        return 0;
    }
}

TBOOL IsAttack(TINT a_iState)
{
    TBOOL bResult = 0;
    if (IsPlayerAttack(a_iState) || IsEnemyAttack(a_iState) || IsPropAttack(a_iState))
        bResult = 1;
    return bResult;
}

TBOOL IsPlayerAttack(TINT a_iState) { return a_iState >= 1 && a_iState <= 0x38; }

TBOOL IsEnemyAttack(TINT a_iState) { return a_iState >= 0x3B && a_iState <= 0x65; }

TBOOL IsPropAttack(TINT a_iState) { return a_iState >= 0x68 && a_iState <= 0x6F; }

TBOOL ShowsHitEffect(TINT a_iState)
{
    if (a_iState == 0x62)
        return 0;
    if (!IsAttack(a_iState))
        return 0;
    TBOOL bResult = 1;
    if (a_iState == 0x5B)
        bResult = 0;
    return bResult;
}

TINT GetHitEffectKind(TINT a_iState)
{
    if (!IsAttack(a_iState))
        return 0;
    TINT iResult = 1;
    if (a_iState == 0x5B)
        iResult = 2;
    return iResult;
}

TBOOL IsPickupMessage(TINT a_iState) { return a_iState >= 0x77 && a_iState <= 0x82; }
