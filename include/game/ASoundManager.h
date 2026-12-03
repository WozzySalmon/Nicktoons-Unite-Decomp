#ifndef GAME_ASOUNDMANAGER_H
#define GAME_ASOUNDMANAGER_H

#include "toshi/TPString8.h"
#include "toshi/TVector3.h"
#include "toshi/TVector4.h"

// The sound manager (game/Unk7F037D6C.cpp), which is still the original's
// code. Only the functions this unit needs are declared; their names are
// unknown, so they keep their addresses.
class ASoundManager {
public:
    // The real class has a vtable; only slot 7 (the update) is used here.
    virtual void Unk0();
    virtual void Unk1();
    virtual void Unk2();
    virtual void Unk3();
    virtual void Unk4();
    virtual void Unk5();
    virtual void Unk6();
    virtual void Update(TFLOAT a_fDeltaTime);

    TINT Unk7F03CA00(const TPString8 &a_rName) __asm__("fn_7F03CA00");
    // Returns the sound handle, or -1 (AFxTorch stores the result).
    TINT Unk7F03CE84(TINT a_iSound, const TVector3 &a_rcPosition, TFLOAT a_fVolume) __asm__("fn_7F03CE84");
    TINT Unk7F03CEBC(TINT a_iSound, const TVector4 &a_rcPosition, TINT a_iUnk, TFLOAT a_fUnk1, TFLOAT a_fUnk2, TFLOAT a_fDistanceSq) __asm__("fn_7F03CEBC");
    void Unk7F03D078(TINT a_iSound) __asm__("fn_7F03D078");
    // The air blaster changes a playing sound's pitch and reads its step.
    // Plays a sound at a position with an explicit volume (AActor's slot 11).
    void Unk7F03D92C(TINT a_iSound, const TVector3 &a_rcPosition, TFLOAT a_fVolume)
        __asm__("fn_7F03D92C");
    void Unk7F03D768(TINT a_iSound, TFLOAT a_fVolume) __asm__("fn_7F03D768");
    void Unk7F03D2F4(TINT a_iSound, TFLOAT a_fVolume) __asm__("fn_7F03D2F4");
    TFLOAT Unk7F03D8EC(TINT a_iId) __asm__("fn_7F03D8EC");
    void Unk7F03DA64(TINT a_iSound, TINT a_iUnk, TFLOAT a_f1, TFLOAT a_f2) __asm__("fn_7F03DA64");
    TINT Unk7F040FB4(TINT a_iSound) __asm__("fn_7F040FB4");
    // Stores a_bOn; when it is 0, sets every one of the 128 sounds' volume
    // (the main menu's first screen calls it with 0).
    void Unk7F03DCB8(TBOOL a_bOn) __asm__("fn_7F03DCB8");
    // Plays front-end sound a_iSound (1: can't, 7: page turn in the level picker).
    TINT Unk7F03CBE8(TINT a_iSound) __asm__("fn_7F03CBE8");
    // The volume of a group of sounds ("InGame": what the movies play at).
    TFLOAT Unk7F03D688(const TPString8 &a_rName) __asm__("fn_7F03D688");
    TFLOAT Unk7F03CAC4(TINT a_iSound) __asm__("fn_7F03CAC4");
    TINT Unk7F03E3D0(TINT a_iSound) __asm__("fn_7F03E3D0");
    // Sets the function that is called with a playing sound's handle and a_pData
    // when the sound ends.
    void Unk7F03CFA8(TINT a_iSound, TINT a_iFlag, void (*a_pCallback)(void *, TINT, void *), void *a_pData) __asm__("fn_7F03CFA8");
    TINT Unk7F03E370(TINT a_iSound) __asm__("fn_7F03E370");
    // Adds/removes a named sound category (called with "InGame" and
    // "Music" by the weapon-upgrade state).
    void Unk7F03E060(const TPString8 &a_rName, TINT a_iUnk) __asm__("fn_7F03E060");

    // Plays front-end sound a_iSound with a volume and a pitch (fn_7F03CCBC).
    void Unk7F03CCBC(TINT a_iSound, TINT a_i0, TINT a_i1, TINT a_i2, TINT a_i3, TFLOAT a_fVolume, TFLOAT a_fPitch) __asm__("fn_7F03CCBC");
    // Sets the music mode (fn_7F03FD24).
    void Unk7F03FD24(TINT a_iMode) __asm__("fn_7F03FD24");

    // The music mode (4: menu music?, 2: ...), 0xAAF24 into the manager.
    TINT GetMusicMode() { return *(TINT *)((TUINT8 *)this + 0xAAF24); }

    // sdata2 constant used by the sequence sound restart; another unit owns it.
    static const TFLOAT ms_fVolume3 __asm__("lbl_80197C6C");
    static ASoundManager *ms_pSingleton __asm__("lbl_80195730");
};

#endif
