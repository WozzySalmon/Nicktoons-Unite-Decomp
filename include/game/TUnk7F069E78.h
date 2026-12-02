#ifndef GAME_TUNK7F069E78_H
#define GAME_TUNK7F069E78_H

#include "toshi/Defines.h"
#include "toshi/TPString8.h"
#include "toshi/TMatrix44.h"
#include "toshi/TVector4.h"

// The property list passed to the world entities' slot 34 (Unk7F0828CC).
// Its float getter takes the property name as a plain C string (fn_7F069C10
// compares it case-insensitively), so it is not PProperties.
class TPString8;
class TUnk7F069A64List;

class TUnk7F069E78 {
public:
    TBOOL Unk7F069E78(TFLOAT &a_rValue, const char *a_pName) const __asm__("fn_7F069E78");
    // Each writes the value of the property a_pName to a_rValue (an int and
    // a flag: AMusicTrigger reads "Music" and "PlayImmediately" with them).
    TBOOL Unk7F069E58(TINT &a_rValue, const char *a_pName) const __asm__("fn_7F069E58");
    TBOOL Unk7F069CC4(TBOOL &a_rValue, const char *a_pName) const __asm__("fn_7F069CC4");
    // Reads an integer property ("Counter" in ATriggerCounter).
    TBOOL Unk7F069AA8(TINT &a_rValue, const char *a_pName) const __asm__("fn_7F069AA8");
    TBOOL Unk7F069C10(TFLOAT &a_rValue, const char *a_pName) const __asm__("fn_7F069C10");
    // Finds a string property of a_pName and writes it to a_rValue.
    TBOOL Unk7F069ED8(const char *&a_rValue, const char *a_pName) const __asm__("fn_7F069ED8");
    // Writes the value of the property a_pName to a_rValue (ATeleporterHelper
    // reads entity names with it).
    TBOOL Unk7F06A0F4(const char *&a_rValue, const char *a_pName) const __asm__("fn_7F06A0F4");
    // Fills a vector from four named floats (fn_7F069D88).
    TBOOL Unk7F069D88(TVector4 &a_rValue, const char *a_pName) const __asm__("fn_7F069D88");
    TBOOL Unk7F069EB8(TVector4 &a_rValue, const char *a_pName) const __asm__("fn_7F069EB8");
    // Copies the vector of a four-float property (AParticleEffectTrigger's
    // "AABBDimensions") into a_rValue; returns whether it was found.
    // Finds a property by name; entries are 0x14 bytes each.
    class TUnk7F0699C0 *Unk7F0699C0(const char *a_pName) const __asm__("fn_7F0699C0");
    TBOOL Unk7F069F8C(TPString8 &a_rString, const char *a_pName) const __asm__("fn_7F069F8C");
    // Looks up a pooled-string property by name (fn_7F069F8C).
    TBOOL Unk7F06A0D4(TPString8 &a_rValue, const TCHAR *a_pName) const __asm__("fn_7F06A0D4");
    TBOOL Unk7F069E98(TINT &a_rValue, const char *a_pName) const __asm__("fn_7F069E98");
    // Returns the list behind a type-8 property (fn_7F069A64).
    TUnk7F069A64List *Unk7F069A64() const __asm__("fn_7F069A64");
    // These three read an int, a TBOOL and a byte out of a property entry.
    TBOOL Unk7F069B5C(TBOOL &a_rValue, const char *a_pName) const __asm__("fn_7F069B5C");

    // The type-8 entries returned by Unk7F069A64 are property lists with a
    // class name at 0, a matrix at 0xC and a vector at 0x10.
    const char *m_szClassName; // 0x0
    TINT m_iUnk4;              // 0x4
    void *m_pUnk8;             // 0x8
    TMatrix44 *m_pMatrix;      // 0xC
    TVector4 *m_pVector;       // 0x10
};

// One entry returned by TUnk7F069E78::Unk7F0699C0. Type 7 holds an array of
// string pointers at 0x10, counted at 0xC; the other types hold one string.
class TUnk7F0699C0 {
public:
    TUINT8 m_aUnk00[0x8];
    TINT m_iUnk08;
    TINT m_iUnk0C;
    const char **m_pUnk10;
};

// fn_7F0626F4 maps one collision group name to its bit mask; it is called
// with a plain C string. lbl_80197CF8 in .sdata2 holds the default mask, 7.
extern const TINT lbl_80197CF8;
TINT Unk7F0626F4(const char *a_szName) __asm__("fn_7F0626F4");

#endif
