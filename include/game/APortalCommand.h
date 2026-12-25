#ifndef GAME_APORTALCOMMAND_H
#define GAME_APORTALCOMMAND_H

// The message APropPortal's slot 5 reads: the text of the command is the
// pointer at 0xC (fn_7F1337D8 compares it with "open" and "close" as a C
// string). Its unit is not decompiled, so it keeps its function's address.
class APortalCommand {
public:
    TUINT8 m_aUnk00[0xC]; // 0x0..0xB
    const TCHAR *m_pCommand; // 0xC
};

#endif
