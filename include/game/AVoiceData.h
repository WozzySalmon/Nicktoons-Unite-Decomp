#ifndef GAME_AVOICEDATA_H
#define GAME_AVOICEDATA_H

#include "toshi/Defines.h"

class TTRB;

// The voice settings of the characters (AVoiceData::ms_pSingleton). Only the fields
// APatrick and ADanny read are declared. Danny reads m_pPlayers, Patrick
// m_pPatrick: the inner type is assumed to be the same.
class ACharacterVoiceData {
public:
    TINT m_iIdleChance;                  // 0x0
    TFLOAT m_fMinIdleDelay;                // 0x4
    TFLOAT m_fMaxIdleDelay;                // 0x8
    union {
        TFLOAT m_fDannyWeaponDelay;            // 0xC: ADanny reads it
        TINT m_iSayChance1;              // 0xC: Vlad's (m_pVlad) is an int
    };
    union {
        TINT m_iSayChance2;              // 0x10
        TFLOAT m_fJimmyWeaponDelay;            // 0x10: AJimmy passes it with 0x87 to slot 187
    };
    union {
        TFLOAT m_fTimmyWeaponDelay1;            // 0x14: Timmy's (m_pPlayers) goes with 0x89 to slot 187
        TINT m_iSayChance3;              // 0x14: APlankton reads m_pPlankton's as an int
    };
    TFLOAT m_fTimmyWeaponDelay2;                // 0x18: ATimmy passes it with 0x8A to slot 187
    TFLOAT m_fBobWeaponDelay;                // 0x1C: ABob passes it with 0x88 to slot 187
};

class AVoiceData {
public:
    ACharacterVoiceData *m_pPlayers;     // 0x0
    ACharacterVoiceData *m_pPatrick;     // 0x4
    ACharacterVoiceData *m_pCalamitous;     // 0x8
    ACharacterVoiceData *m_pCrocker;     // 0xC
    ACharacterVoiceData *m_pPlankton;    // 0x10: APlankton reads it
    ACharacterVoiceData *m_pVlad;    // 0x14: AVlad reads it

    static AVoiceData *ms_pSingleton;
};

// The file they come from and its name (game/AVoiceData.cpp).
extern TTRB *g_pVoiceDataTRB;
extern const TCHAR *g_szVoiceDataFile;

#endif
