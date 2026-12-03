// Unit 0x7F045B60-0x7F045BDC: registers 476 pooled strings (property and
// class names, sorted) with the string pool at startup. Its data is split
// into the unit too: the table (.data 0x800B7098), its strings (.rodata
// 0x8004A46C) and the initialiser object (.bss 0x800E8F54).

#include <new>
#include "toshi/TPString8.h"

// The pooled strings, in .sbss. Defined somewhere else for now: this unit's
// .sbss isn't split (no .dtors here, so they have no destructor where they are
// defined). Names with a dot (class statics) are declared under a label.
extern TPString8 lbl_80196B84;
extern TPString8 lbl_80196B88;
extern TPString8 lbl_80196B8C;
extern TPString8 lbl_80196B90;
extern TPString8 lbl_80196B94;
extern TPString8 lbl_80196B98;
extern TPString8 lbl_80196B9C;
extern TPString8 lbl_80196BA0;
extern TPString8 lbl_80196BA4;
extern TPString8 lbl_80196BA8;
extern TPString8 lbl_80196BAC;
extern TPString8 lbl_80196BB0;
extern TPString8 lbl_80196BB4;
extern TPString8 lbl_80196BB8;
extern TPString8 lbl_80196BBC;
extern TPString8 lbl_80196BC0;
extern TPString8 lbl_80196BC4;
extern TPString8 lbl_80196BC8;
extern TPString8 lbl_80196BCC;
extern TPString8 lbl_80196BD0;
extern TPString8 lbl_80196BD4;
extern TPString8 lbl_80196BD8;
extern TPString8 lbl_80196BDC;
extern TPString8 lbl_80196BE0;
extern TPString8 lbl_80196BE4;
extern TPString8 lbl_80196BE8;
extern TPString8 lbl_80196BEC;
extern TPString8 lbl_80196BF0;
extern TPString8 lbl_80196BF4;
extern TPString8 lbl_80196BF8;
extern TPString8 lbl_80196BFC;
extern TPString8 lbl_80196C00;
extern TPString8 lbl_80196C04;
extern TPString8 lbl_80196C08;
extern TPString8 lbl_80196C0C;
extern TPString8 lbl_80196C10;
extern TPString8 lbl_80196C14;
extern TPString8 lbl_80196C18;
extern TPString8 lbl_80196C1C;
extern TPString8 lbl_80196C20;
extern TPString8 lbl_80196C24;
extern TPString8 lbl_80196C28;
extern TPString8 lbl_80196C2C;
extern TPString8 lbl_80196C30;
extern TPString8 lbl_80196C34;
extern TPString8 lbl_80196C38;
extern TPString8 lbl_80196C3C;
extern TPString8 lbl_80196C40;
extern TPString8 lbl_80196C44;
extern TPString8 lbl_80196C48;
extern TPString8 lbl_80196C4C;
extern TPString8 lbl_80196C50;
extern TPString8 lbl_80196C54;
extern TPString8 lbl_80196C58;
extern TPString8 lbl_80196C5C;
extern TPString8 lbl_80196C60;
extern TPString8 lbl_80196C64;
extern TPString8 lbl_80196C68;
extern TPString8 lbl_80196C6C;
extern TPString8 lbl_80196C70;
extern TPString8 lbl_80196C74;
extern TPString8 lbl_80196C78;
extern TPString8 lbl_80196C7C;
extern TPString8 lbl_80196C80;
extern TPString8 lbl_80196C84;
extern TPString8 lbl_80196C88;
extern TPString8 lbl_80196C8C;
extern TPString8 lbl_80196C90;
extern TPString8 lbl_80196C94;
extern TPString8 lbl_80196C98;
extern TPString8 lbl_80196C9C;
extern TPString8 lbl_80196CA0;
extern TPString8 lbl_80196CA4;
extern TPString8 lbl_80196CA8;
extern TPString8 lbl_80196CAC;
extern TPString8 lbl_80196CB0;
extern TPString8 lbl_80196CB4;
extern TPString8 lbl_80196CB8;
extern TPString8 lbl_80196CBC;
extern TPString8 lbl_80196CC0;
extern TPString8 lbl_80196CC4;
extern TPString8 lbl_80196CC8;
extern TPString8 lbl_80196CCC;
extern TPString8 lbl_80196CD0;
extern TPString8 lbl_80196CD4;
extern TPString8 lbl_80196CD8;
extern TPString8 lbl_80196CDC;
extern TPString8 lbl_80196CE0;
extern TPString8 lbl_80196CE4;
extern TPString8 lbl_80196CE8;
extern TPString8 lbl_80196CEC;
extern TPString8 lbl_80196CF0;
extern TPString8 lbl_80196CF4;
extern TPString8 lbl_80196CF8;
extern TPString8 lbl_80196CFC;
extern TPString8 lbl_80196D00;
extern TPString8 lbl_80196D04;
extern TPString8 lbl_80196D08;
extern TPString8 lbl_80196D0C;
extern TPString8 lbl_80196D10;
extern TPString8 lbl_80196D14;
extern TPString8 lbl_80196D18;
extern TPString8 lbl_80196D1C;
extern TPString8 lbl_80196D20;
extern TPString8 lbl_80196D24;
extern TPString8 lbl_80196D28;
extern TPString8 lbl_80196D2C;
extern TPString8 lbl_80196D30;
extern TPString8 lbl_80196D34;
extern TPString8 lbl_80196D38;
extern TPString8 lbl_80196D3C;
extern TPString8 lbl_80196D40;
extern TPString8 lbl_80196D44;
extern TPString8 lbl_80196D48;
extern TPString8 lbl_80196D4C;
extern TPString8 lbl_80196D50;
extern TPString8 lbl_80196D54;
extern TPString8 lbl_80196D58;
extern TPString8 lbl_80196D5C;
extern TPString8 lbl_80196D60;
extern TPString8 lbl_80196D64;
extern TPString8 lbl_80196D68;
extern TPString8 lbl_80196D6C;
extern TPString8 lbl_80196D70;
extern TPString8 lbl_80196D74;
extern TPString8 lbl_80196D78;
extern TPString8 lbl_80196D7C;
extern TPString8 lbl_80196D80;
extern TPString8 lbl_80196D84;
extern TPString8 lbl_80196D88;
extern TPString8 lbl_80196D8C;
extern TPString8 lbl_80196D90;
extern TPString8 lbl_80196D94;
extern TPString8 lbl_80196D98;
extern TPString8 lbl_80196D9C;
extern TPString8 lbl_80196DA0;
extern TPString8 lbl_80196DA4;
extern TPString8 lbl_80196DA8;
extern TPString8 lbl_80196DAC;
extern TPString8 lbl_80196DB0;
extern TPString8 lbl_80196DB4;
extern TPString8 lbl_80196DB8;
extern TPString8 lbl_80196DBC;
extern TPString8 lbl_80196DC0;
extern TPString8 lbl_80196DC4;
extern TPString8 lbl_80196DC8;
extern TPString8 lbl_80196DCC;
extern TPString8 lbl_80196DD0;
extern TPString8 lbl_80196DD4;
extern TPString8 lbl_80196DD8;
extern TPString8 lbl_80196DDC;
extern TPString8 lbl_80196DE0;
extern TPString8 lbl_80196DE4;
extern TPString8 lbl_80196DE8;
extern TPString8 lbl_80196DEC;
extern TPString8 lbl_80196DF0;
extern TPString8 lbl_80196DF4;
extern TPString8 lbl_80196DF8;
extern TPString8 lbl_80196DFC;
extern TPString8 lbl_80196E00;
extern TPString8 lbl_80196E04;
extern TPString8 lbl_80196E08;
extern TPString8 lbl_80196E0C;
extern TPString8 lbl_80196E10;
extern TPString8 lbl_80196E14;
extern TPString8 lbl_80196E18;
extern TPString8 lbl_80196E1C;
extern TPString8 lbl_80196E20;
extern TPString8 lbl_80196E24;
extern TPString8 lbl_80196E28;
extern TPString8 lbl_80196E2C;
extern TPString8 lbl_80196E30;
extern TPString8 lbl_80196E34;
extern TPString8 lbl_80196E38;
extern TPString8 lbl_80196E3C;
extern TPString8 lbl_80196E40;
extern TPString8 lbl_80196E44;
extern TPString8 lbl_80196E48;
extern TPString8 lbl_80196E4C;
extern TPString8 lbl_80196E50;
extern TPString8 lbl_80196E54;
extern TPString8 lbl_80196E58;
extern TPString8 lbl_80196E5C;
extern TPString8 lbl_80196E60;
extern TPString8 lbl_80196E64;
extern TPString8 lbl_80196E68;
extern TPString8 lbl_80196E6C;
extern TPString8 lbl_80196E70;
extern TPString8 lbl_80196E74;
extern TPString8 lbl_80196E78;
extern TPString8 lbl_80196E7C;
extern TPString8 lbl_80196E80;
extern TPString8 lbl_80196E84;
extern TPString8 lbl_80196E88;
extern TPString8 lbl_80196E8C;
extern TPString8 lbl_80196E90;
extern TPString8 lbl_80196E94;
extern TPString8 lbl_80196E98;
extern TPString8 lbl_80196E9C;
extern TPString8 lbl_80196EA0;
extern TPString8 lbl_80196EA4;
extern TPString8 pstr_80196EA8 __asm__("_20APropShieldGenerator.ms_strUnk80196EA8");
extern TPString8 pstr_80196EAC __asm__("_20APropShieldGenerator.ms_strUnk80196EAC");
extern TPString8 pstr_80196EB0 __asm__("_20APropShieldGenerator.ms_strUnk80196EB0");
extern TPString8 pstr_80196EB4 __asm__("_20APropShieldGenerator.ms_strUnk80196EB4");
extern TPString8 pstr_80196EB8 __asm__("_20APropShieldGenerator.ms_strUnk80196EB8");
extern TPString8 pstr_80196EBC __asm__("_20APropShieldGenerator.ms_strUnk80196EBC");
extern TPString8 lbl_80196EC0;
extern TPString8 lbl_80196EC4;
extern TPString8 lbl_80196EC8;
extern TPString8 lbl_80196ECC;
extern TPString8 lbl_80196ED0;
extern TPString8 lbl_80196ED4;
extern TPString8 lbl_80196ED8;
extern TPString8 lbl_80196EDC;
extern TPString8 lbl_80196EE0;
extern TPString8 lbl_80196EE4;
extern TPString8 lbl_80196EE8;
extern TPString8 lbl_80196EEC;
extern TPString8 lbl_80196EF0;
extern TPString8 lbl_80196EF4;
extern TPString8 lbl_80196EF8;
extern TPString8 lbl_80196EFC;
extern TPString8 lbl_80196F00;
extern TPString8 lbl_80196F04;
extern TPString8 lbl_80196F08;
extern TPString8 lbl_80196F0C;
extern TPString8 lbl_80196F10;
extern TPString8 lbl_80196F14;
extern TPString8 lbl_80196F18;
extern TPString8 lbl_80196F1C;
extern TPString8 lbl_80196F20;
extern TPString8 lbl_80196F24;
extern TPString8 lbl_80196F28;
extern TPString8 lbl_80196F2C;
extern TPString8 lbl_80196F30;
extern TPString8 lbl_80196F34;
extern TPString8 lbl_80196F38;
extern TPString8 lbl_80196F3C;
extern TPString8 lbl_80196F40;
extern TPString8 lbl_80196F44;
extern TPString8 lbl_80196F48;
extern TPString8 lbl_80196F4C;
extern TPString8 lbl_80196F50;
extern TPString8 lbl_80196F54;
extern TPString8 lbl_80196F58;
extern TPString8 lbl_80196F5C;
extern TPString8 lbl_80196F60;
extern TPString8 lbl_80196F64;
extern TPString8 lbl_80196F68;
extern TPString8 lbl_80196F6C;
extern TPString8 lbl_80196F70;
extern TPString8 lbl_80196F74;
extern TPString8 lbl_80196F78;
extern TPString8 lbl_80196F7C;
extern TPString8 lbl_80196F80;
extern TPString8 lbl_80196F84;
extern TPString8 lbl_80196F88;
extern TPString8 lbl_80196F8C;
extern TPString8 lbl_80196F90;
extern TPString8 lbl_80196F94;
extern TPString8 lbl_80196F98;
extern TPString8 lbl_80196F9C;
extern TPString8 lbl_80196FA0;
extern TPString8 lbl_80196FA4;
extern TPString8 lbl_80196FA8;
extern TPString8 lbl_80196FAC;
extern TPString8 lbl_80196FB0;
extern TPString8 lbl_80196FB4;
extern TPString8 lbl_80196FB8;
extern TPString8 lbl_80196FBC;
extern TPString8 lbl_80196FC0;
extern TPString8 lbl_80196FC4;
extern TPString8 lbl_80196FC8;
extern TPString8 lbl_80196FCC;
extern TPString8 lbl_80196FD0;
extern TPString8 lbl_80196FD4;
extern TPString8 lbl_80196FD8;
extern TPString8 lbl_80196FDC;
extern TPString8 lbl_80196FE0;
extern TPString8 lbl_80196FE4;
extern TPString8 lbl_80196FE8;
extern TPString8 lbl_80196FEC;
extern TPString8 lbl_80196FF0;
extern TPString8 lbl_80196FF4;
extern TPString8 lbl_80196FF8;
extern TPString8 lbl_80196FFC;
extern TPString8 lbl_80197000;
extern TPString8 lbl_80197004;
extern TPString8 lbl_80197008;
extern TPString8 lbl_8019700C;
extern TPString8 lbl_80197010;
extern TPString8 lbl_80197014;
extern TPString8 lbl_80197018;
extern TPString8 lbl_8019701C;
extern TPString8 lbl_80197020;
extern TPString8 lbl_80197024;
extern TPString8 lbl_80197028;
extern TPString8 lbl_8019702C;
extern TPString8 lbl_80197030;
extern TPString8 lbl_80197034;
extern TPString8 lbl_80197038;
extern TPString8 lbl_8019703C;
extern TPString8 lbl_80197040;
extern TPString8 lbl_80197044;
extern TPString8 lbl_80197048;
extern TPString8 lbl_8019704C;
extern TPString8 lbl_80197050;
extern TPString8 lbl_80197054;
extern TPString8 lbl_80197058;
extern TPString8 lbl_8019705C;
extern TPString8 lbl_80197060;
extern TPString8 lbl_80197064;
extern TPString8 lbl_80197068;
extern TPString8 lbl_8019706C;
extern TPString8 lbl_80197070;
extern TPString8 lbl_80197074;
extern TPString8 lbl_80197078;
extern TPString8 lbl_8019707C;
extern TPString8 lbl_80197080;
extern TPString8 lbl_80197084;
extern TPString8 lbl_80197088;
extern TPString8 lbl_8019708C;
extern TPString8 lbl_80197090;
extern TPString8 lbl_80197094;
extern TPString8 lbl_80197098;
extern TPString8 lbl_8019709C;
extern TPString8 lbl_801970A0;
extern TPString8 lbl_801970A4;
extern TPString8 lbl_801970A8;
extern TPString8 lbl_801970AC;
extern TPString8 lbl_801970B0;
extern TPString8 lbl_801970B4;
extern TPString8 lbl_801970B8;
extern TPString8 lbl_801970BC;
extern TPString8 lbl_801970C0;
extern TPString8 lbl_801970C4;
extern TPString8 lbl_801970C8;
extern TPString8 lbl_801970CC;
extern TPString8 lbl_801970D0;
extern TPString8 lbl_801970D4;
extern TPString8 lbl_801970D8;
extern TPString8 lbl_801970DC;
extern TPString8 lbl_801970E0;
extern TPString8 lbl_801970E4;
extern TPString8 lbl_801970E8;
extern TPString8 lbl_801970EC;
extern TPString8 lbl_801970F0;
extern TPString8 lbl_801970F4;
extern TPString8 lbl_801970F8;
extern TPString8 lbl_801970FC;
extern TPString8 lbl_80197100;
extern TPString8 lbl_80197104;
extern TPString8 lbl_80197108;
extern TPString8 lbl_8019710C;
extern TPString8 lbl_80197110;
extern TPString8 lbl_80197114;
extern TPString8 lbl_80197118;
extern TPString8 lbl_8019711C;
extern TPString8 lbl_80197120;
extern TPString8 lbl_80197124;
extern TPString8 lbl_80197128;
extern TPString8 lbl_8019712C;
extern TPString8 lbl_80197130;
extern TPString8 lbl_80197134;
extern TPString8 lbl_80197138;
extern TPString8 lbl_8019713C;
extern TPString8 lbl_80197140;
extern TPString8 lbl_80197144;
extern TPString8 lbl_80197148;
extern TPString8 lbl_8019714C;
extern TPString8 lbl_80197150;
extern TPString8 lbl_80197154;
extern TPString8 lbl_80197158;
extern TPString8 lbl_8019715C;
extern TPString8 lbl_80197160;
extern TPString8 lbl_80197164;
extern TPString8 lbl_80197168;
extern TPString8 lbl_8019716C;
extern TPString8 lbl_80197170;
extern TPString8 lbl_80197174;
extern TPString8 lbl_80197178;
extern TPString8 lbl_8019717C;
extern TPString8 lbl_80197180;
extern TPString8 lbl_80197184;
extern TPString8 lbl_80197188;
extern TPString8 lbl_8019718C;
extern TPString8 lbl_80197190;
extern TPString8 lbl_80197194;
extern TPString8 lbl_80197198;
extern TPString8 lbl_8019719C;
extern TPString8 lbl_801971A0;
extern TPString8 lbl_801971A4;
extern TPString8 lbl_801971A8;
extern TPString8 lbl_801971AC;
extern TPString8 lbl_801971B0;
extern TPString8 lbl_801971B4;
extern TPString8 lbl_801971B8;
extern TPString8 lbl_801971BC;
extern TPString8 lbl_801971C0;
extern TPString8 lbl_801971C4;
extern TPString8 lbl_801971C8;
extern TPString8 lbl_801971CC;
extern TPString8 lbl_801971D0;
extern TPString8 lbl_801971D4;
extern TPString8 lbl_801971D8;
extern TPString8 lbl_801971DC;
extern TPString8 lbl_801971E0;
extern TPString8 lbl_801971E4;
extern TPString8 lbl_801971E8;
extern TPString8 lbl_801971EC;
extern TPString8 lbl_801971F0;
extern TPString8 lbl_801971F4;
extern TPString8 lbl_801971F8;
extern TPString8 lbl_801971FC;
extern TPString8 lbl_80197200;
extern TPString8 lbl_80197204;
extern TPString8 lbl_80197208;
extern TPString8 lbl_8019720C;
extern TPString8 lbl_80197210;
extern TPString8 lbl_80197214;
extern TPString8 lbl_80197218;
extern TPString8 lbl_8019721C;
extern TPString8 lbl_80197220;
extern TPString8 lbl_80197224;
extern TPString8 lbl_80197228;
extern TPString8 lbl_8019722C;
extern TPString8 lbl_80197230;
extern TPString8 lbl_80197234;
extern TPString8 lbl_80197238;
extern TPString8 lbl_8019723C;
extern TPString8 lbl_80197240;
extern TPString8 lbl_80197244;
extern TPString8 lbl_80197248;
extern TPString8 lbl_8019724C;
extern TPString8 lbl_80197250;
extern TPString8 lbl_80197254;
extern TPString8 lbl_80197258;
extern TPString8 lbl_8019725C;
extern TPString8 lbl_80197260;
extern TPString8 lbl_80197264;
extern TPString8 lbl_80197268;
extern TPString8 lbl_8019726C;
extern TPString8 lbl_80197270;
extern TPString8 lbl_80197274;
extern TPString8 lbl_80197278;
extern TPString8 lbl_8019727C;
extern TPString8 lbl_80197280;
extern TPString8 lbl_80197284;
extern TPString8 lbl_80197288;
extern TPString8 lbl_8019728C;
extern TPString8 lbl_80197290;
extern TPString8 lbl_80197294;
extern TPString8 lbl_80197298;
extern TPString8 lbl_8019729C;
extern TPString8 lbl_801972A0;
extern TPString8 lbl_801972A4;
extern TPString8 lbl_801972A8;
extern TPString8 lbl_801972AC;
extern TPString8 lbl_801972B0;
extern TPString8 lbl_801972B4;
extern TPString8 lbl_801972B8;
extern TPString8 lbl_801972BC;
extern TPString8 lbl_801972C0;
extern TPString8 lbl_801972C4;
extern TPString8 lbl_801972C8;
extern TPString8 lbl_801972CC;
extern TPString8 lbl_801972D0;
extern TPString8 lbl_801972D4;
extern TPString8 lbl_801972D8;
extern TPString8 lbl_801972DC;
extern TPString8 lbl_801972E0;
extern TPString8 lbl_801972E4;
extern TPString8 lbl_801972E8;
extern TPString8 lbl_801972EC;
extern TPString8 lbl_801972F0;

static TPString8Initialiser::StringMap s_aNameStrings[] = {
    { &lbl_80196B84, "AABBDimensions" },
    { &lbl_80196B88, "ANickToonsIngameDebugState" },
    { &lbl_80196B8C, "ANickToonsIngameState" },
    { &lbl_80196B90, "AParticleSystemGeneric" },
    { &lbl_80196B94, "Additive" },
    { &lbl_80196B98, "Affector" },
    { &lbl_80196B9C, "AffectsPrimary" },
    { &lbl_80196BA0, "AffectsSecondary" },
    { &lbl_80196BA4, "All" },
    { &lbl_80196BA8, "Alpha" },
    { &lbl_80196BAC, "AnimObjTypes" },
    { &lbl_80196BB0, "AnimatableObjectType" },
    { &lbl_80196BB4, "AnimateUVs" },
    { &lbl_80196BB8, "Animation" },
    { &lbl_80196BBC, "Axis" },
    { &lbl_80196BC0, "Background" },
    { &lbl_80196BC4, "Billboard" },
    { &lbl_80196BC8, "BlasterAttach" },
    { &lbl_80196BCC, "BlasterDetach" },
    { &lbl_80196BD0, "BlendMode" },
    { &lbl_80196BD4, "Bone" },
    { &lbl_80196BD8, "BoneName" },
    { &lbl_80196BDC, "BreakPoint" },
    { &lbl_80196BE0, "Breakpoint" },
    { &lbl_80196BE4, "BubbleBomb" },
    { &lbl_80196BE8, "CanBeCulled" },
    { &lbl_80196BEC, "ChargeShield" },
    { &lbl_80196BF0, "Class" },
    { &lbl_80196BF4, "ClassName" },
    { &lbl_80196BF8, "Colour" },
    { &lbl_80196BFC, "ConeHalfAngle" },
    { &lbl_80196C00, "CullWhenClipping" },
    { &lbl_80196C04, "DeactivateShield" },
    { &lbl_80196C08, "DefaultBlendInTime" },
    { &lbl_80196C0C, "DefaultBlendOutTime" },
    { &lbl_80196C10, "DefaultFinishType" },
    { &lbl_80196C14, "DefaultSpeed" },
    { &lbl_80196C18, "DefaultWeight" },
    { &lbl_80196C1C, "DialogInputMap" },
    { &lbl_80196C20, "DisableAmbientEffect" },
    { &lbl_80196C24, "DoodleBob" },
    { &lbl_80196C28, "DoubleSided" },
    { &lbl_80196C2C, "Effect" },
    { &lbl_80196C30, "EmitEndTime" },
    { &lbl_80196C34, "EmitFromCenter" },
    { &lbl_80196C38, "EmitRate" },
    { &lbl_80196C3C, "EmitStartTime" },
    { &lbl_80196C40, "EmitStrategy" },
    { &lbl_80196C44, "EmitterType" },
    { &lbl_80196C48, "EndOfAnim" },
    { &lbl_80196C4C, "ExportedName" },
    { &lbl_80196C50, "Field" },
    { &lbl_80196C54, "FireBlaster" },
    { &lbl_80196C58, "FireBubbles" },
    { &lbl_80196C5C, "FireFreezeRay" },
    { &lbl_80196C60, "FirePoofer" },
    { &lbl_80196C64, "FireShrinker" },
    { &lbl_80196C68, "Flinch" },
    { &lbl_80196C6C, "Force" },
    { &lbl_80196C70, "ForceVariance" },
    { &lbl_80196C74, "ForceVector" },
    { &lbl_80196C78, "GhostBlast" },
    { &lbl_80196C7C, "Gravity" },
    { &lbl_80196C80, "HalfAngle" },
    { &lbl_80196C84, "Height" },
    { &lbl_80196C88, "Hit" },
    { &lbl_80196C8C, "ImpactEnd" },
    { &lbl_80196C90, "ImpactStart" },
    { &lbl_80196C94, "Include" },
    { &lbl_80196C98, "InheritAngVel" },
    { &lbl_80196C9C, "InheritDir" },
    { &lbl_80196CA0, "InheritPosVel" },
    { &lbl_80196CA4, "InitAlpha" },
    { &lbl_80196CA8, "Instant" },
    { &lbl_80196CAC, "Interaction" },
    { &lbl_80196CB0, "InterpolateMode" },
    { &lbl_80196CB4, "InwardVelocity" },
    { &lbl_80196CB8, "Length" },
    { &lbl_80196CBC, "LevelUpDialogInputMap" },
    { &lbl_80196CC0, "Loop" },
    { &lbl_80196CC4, "LoopUVs" },
    { &lbl_80196CC8, "Magnitude" },
    { &lbl_80196CCC, "MaterialName" },
    { &lbl_80196CD0, "MaterialUVIndex" },
    { &lbl_80196CD4, "MaxAge" },
    { &lbl_80196CD8, "MaxAgeFrac" },
    { &lbl_80196CDC, "MaxEmitCount" },
    { &lbl_80196CE0, "MaxSpeed" },
    { &lbl_80196CE4, "Message" },
    { &lbl_80196CE8, "MinAge" },
    { &lbl_80196CEC, "MinAgeFrac" },
    { &lbl_80196CF0, "Mode" },
    { &lbl_80196CF4, "Model" },
    { &lbl_80196CF8, "Modulate" },
    { &lbl_80196CFC, "Name" },
    { &lbl_80196D00, "NamedAnimation" },
    { &lbl_80196D04, "NamedAnimationSet" },
    { &lbl_80196D08, "NumToPool" },
    { &lbl_80196D0C, "NumToPreEmit" },
    { &lbl_80196D10, "Opaque" },
    { &lbl_80196D14, "OvershadowIcon" },
    { &lbl_80196D18, "ParkManager" },
    { &lbl_80196D1C, "ParticleInitAngle" },
    { &lbl_80196D20, "ParticleInitAngularSpeed" },
    { &lbl_80196D24, "ParticleInitColour" },
    { &lbl_80196D28, "ParticleInitSpeed" },
    { &lbl_80196D2C, "ParticleLifeTime" },
    { &lbl_80196D30, "ParticleMaterial" },
    { &lbl_80196D34, "ParticleSize" },
    { &lbl_80196D38, "PassFraction" },
    { &lbl_80196D3C, "PlayAnimation" },
    { &lbl_80196D40, "Position" },
    { &lbl_80196D44, "PowerUpName" },
    { &lbl_80196D48, "PowerUpTime" },
    { &lbl_80196D4C, "Radius" },
    { &lbl_80196D50, "Rate" },
    { &lbl_80196D54, "ReleaseGhostFist" },
    { &lbl_80196D58, "Render" },
    { &lbl_80196D5C, "Shadow" },
    { &lbl_80196D60, "Slam" },
    { &lbl_80196D64, "Slide" },
    { &lbl_80196D68, "Slow_Time" },
    { &lbl_80196D6C, "Sound" },
    { &lbl_80196D70, "SpawnType" },
    { &lbl_80196D74, "Speed" },
    { &lbl_80196D78, "Spin" },
    { &lbl_80196D7C, "Sprite" },
    { &lbl_80196D80, "Start" },
    { &lbl_80196D84, "StartFiring" },
    { &lbl_80196D88, "Static" },
    { &lbl_80196D8C, "Stop" },
    { &lbl_80196D90, "StopFiring" },
    { &lbl_80196D94, "Stop_Slow_Time" },
    { &lbl_80196D98, "Subtractive" },
    { &lbl_80196D9C, "Summon" },
    { &lbl_80196DA0, "SyncToEmitterPos" },
    { &lbl_80196DA4, "Target" },
    { &lbl_80196DA8, "TargetDelay" },
    { &lbl_80196DAC, "TargetDuration" },
    { &lbl_80196DB0, "TargetRadius" },
    { &lbl_80196DB4, "TargetRelHeight" },
    { &lbl_80196DB8, "TargetSize" },
    { &lbl_80196DBC, "TargetXZDist" },
    { &lbl_80196DC0, "Test" },
    { &lbl_80196DC4, "TextureFileName" },
    { &lbl_80196DC8, "This" },
    { &lbl_80196DCC, "Time" },
    { &lbl_80196DD0, "Timmy_HealBox" },
    { &lbl_80196DD4, "Translucent" },
    { &lbl_80196DD8, "Type" },
    { &lbl_80196DDC, "UV" },
    { &lbl_80196DE0, "UVFramesPerSecond" },
    { &lbl_80196DE4, "Voice" },
    { &lbl_80196DE8, "Width" },
    { &lbl_80196DEC, "ability_pod_charge_dp" },
    { &lbl_80196DF0, "ability_pod_charge_jn" },
    { &lbl_80196DF4, "ability_pod_charge_sb" },
    { &lbl_80196DF8, "ability_pod_charge_tt" },
    { &lbl_80196DFC, "ability_pod_gas_close_dp" },
    { &lbl_80196E00, "ability_pod_gas_close_jn" },
    { &lbl_80196E04, "ability_pod_gas_close_sb" },
    { &lbl_80196E08, "ability_pod_gas_close_tt" },
    { &lbl_80196E0C, "ability_pod_gas_cloud_dp" },
    { &lbl_80196E10, "ability_pod_gas_cloud_jn" },
    { &lbl_80196E14, "ability_pod_gas_cloud_sb" },
    { &lbl_80196E18, "ability_pod_gas_cloud_tt" },
    { &lbl_80196E1C, "ability_pod_glow_shadow" },
    { &lbl_80196E20, "air_blast_ground" },
    { &lbl_80196E24, "air_puff" },
    { &lbl_80196E28, "air_puff_freeze" },
    { &lbl_80196E2C, "air_puff_freeze_hit" },
    { &lbl_80196E30, "air_puff_moving" },
    { &lbl_80196E34, "air_puff_moving_big" },
    { &lbl_80196E38, "air_ring" },
    { &lbl_80196E3C, "air_trail" },
    { &lbl_80196E40, "air_vortex" },
    { &lbl_80196E44, "ambient_bubbles" },
    { &lbl_80196E48, "anim" },
    { &lbl_80196E4C, "anim_bounce" },
    { &lbl_80196E50, "anim_close" },
    { &lbl_80196E54, "anim_default" },
    { &lbl_80196E58, "anim_idle" },
    { &lbl_80196E5C, "anim_jump" },
    { &lbl_80196E60, "anim_loop" },
    { &lbl_80196E64, "anim_main" },
    { &lbl_80196E68, "anim_move" },
    { &lbl_80196E6C, "anim_off" },
    { &lbl_80196E70, "anim_on" },
    { &lbl_80196E74, "anim_open" },
    { &lbl_80196E78, "anim_shake" },
    { &lbl_80196E7C, "anim_stamp" },
    { &lbl_80196E80, "awaken" },
    { &lbl_80196E84, "bob" },
    { &lbl_80196E88, "bob_paperplane" },
    { &lbl_80196E8C, "bobcs" },
    { &lbl_80196E90, "bubble" },
    { &lbl_80196E94, "bubble_bomb_charged" },
    { &lbl_80196E98, "bubble_bomb_explosion" },
    { &lbl_80196E9C, "bubble_trail" },
    { &lbl_80196EA0, "bubbles" },
    { &lbl_80196EA4, "bubbles_shield" },
    { &pstr_80196EA8, "calamitous_gen_calamitous1" },
    { &pstr_80196EAC, "calamitous_gen_calamitous2" },
    { &pstr_80196EB0, "calamitous_gen_crocker1" },
    { &pstr_80196EB4, "calamitous_gen_crocker2" },
    { &pstr_80196EB8, "calamitous_gen_plankton1" },
    { &pstr_80196EBC, "calamitous_gen_plankton2" },
    { &lbl_80196EC0, "chained" },
    { &lbl_80196EC4, "chained_struggle" },
    { &lbl_80196EC8, "charge1" },
    { &lbl_80196ECC, "charge2" },
    { &lbl_80196ED0, "cleft_decal" },
    { &lbl_80196ED4, "cleftguy_fragments" },
    { &lbl_80196ED8, "crockerbazookatrail" },
    { &lbl_80196EDC, "crockerexplode_dustring" },
    { &lbl_80196EE0, "crockerexplode_ground" },
    { &lbl_80196EE4, "crockerfoot_fire" },
    { &lbl_80196EE8, "crockerimplode_ring" },
    { &lbl_80196EEC, "crockerimplode_sphere" },
    { &lbl_80196EF0, "crockerspawn_firingglow" },
    { &lbl_80196EF4, "crockerstarseeker" },
    { &lbl_80196EF8, "crockerstarseeker_explosion" },
    { &lbl_80196EFC, "crockerstarseeker_firingglow" },
    { &lbl_80196F00, "crockerstarseeker_puff" },
    { &lbl_80196F04, "crockerstarseeker_trail" },
    { &lbl_80196F08, "crockertoyzap_firingglow" },
    { &lbl_80196F0C, "danny" },
    { &lbl_80196F10, "dannycs" },
    { &lbl_80196F14, "ddtrooper_explode_dark" },
    { &lbl_80196F18, "ddtrooper_explode_light" },
    { &lbl_80196F1C, "ddtrooper_firingglow" },
    { &lbl_80196F20, "ddtrooper_trail" },
    { &lbl_80196F24, "death" },
    { &lbl_80196F28, "death_idle" },
    { &lbl_80196F2C, "death_start" },
    { &lbl_80196F30, "door" },
    { &lbl_80196F34, "double_duplicate" },
    { &lbl_80196F38, "doubledupe" },
    { &lbl_80196F3C, "drip_water" },
    { &lbl_80196F40, "dropglow_megahealth" },
    { &lbl_80196F44, "dust_puff" },
    { &lbl_80196F48, "dust_ring" },
    { &lbl_80196F4C, "dust_ring_vlad" },
    { &lbl_80196F50, "dust_skid" },
    { &lbl_80196F54, "empty" },
    { &lbl_80196F58, "enemy_spawn" },
    { &lbl_80196F5C, "explosion_barrel" },
    { &lbl_80196F60, "explosion_fairy" },
    { &lbl_80196F64, "explosion_glass" },
    { &lbl_80196F68, "explosion_sparks" },
    { &lbl_80196F6C, "explosion_sparks_green" },
    { &lbl_80196F70, "explosion_sparks_red" },
    { &lbl_80196F74, "explosion_vlad" },
    { &lbl_80196F78, "explosion_water" },
    { &lbl_80196F7C, "facing" },
    { &lbl_80196F80, "fast_missile" },
    { &lbl_80196F84, "fentonpunch1" },
    { &lbl_80196F88, "fentonpunch2" },
    { &lbl_80196F8C, "fentonpunch3" },
    { &lbl_80196F90, "fire_torch" },
    { &lbl_80196F94, "flare" },
    { &lbl_80196F98, "flare_explosion" },
    { &lbl_80196F9C, "flare_flash" },
    { &lbl_80196FA0, "flare_smoke" },
    { &lbl_80196FA4, "flare_trail" },
    { &lbl_80196FA8, "flash" },
    { &lbl_80196FAC, "flash_pickup_common" },
    { &lbl_80196FB0, "flash_pickup_health" },
    { &lbl_80196FB4, "flash_pickup_misc" },
    { &lbl_80196FB8, "flash_pickup_power" },
    { &lbl_80196FBC, "flash_pickup_token" },
    { &lbl_80196FC0, "flash_sparks" },
    { &lbl_80196FC4, "fleabot_ball" },
    { &lbl_80196FC8, "fleabot_ball_trail" },
    { &lbl_80196FCC, "fleabot_missile" },
    { &lbl_80196FD0, "fleabotboss" },
    { &lbl_80196FD4, "fleabotboss_ball" },
    { &lbl_80196FD8, "fleabotboss_ball_impact" },
    { &lbl_80196FDC, "fleabotboss_ball_trail" },
    { &lbl_80196FE0, "fleabotboss_dust_jumpdown" },
    { &lbl_80196FE4, "fleabotboss_dust_jumpup" },
    { &lbl_80196FE8, "fleabotboss_explosion_sparks" },
    { &lbl_80196FEC, "fleabotboss_recharge" },
    { &lbl_80196FF0, "flee_lp" },
    { &lbl_80196FF4, "format" },
    { &lbl_80196FF8, "freeze_decal" },
    { &lbl_80196FFC, "freeze_decal_centre" },
    { &lbl_80197000, "fx_crockershield" },
    { &lbl_80197004, "fx_ddaytroopermissile" },
    { &lbl_80197008, "fx_dpshield" },
    { &lbl_8019700C, "fx_icecube" },
    { &lbl_80197010, "fx_invulnerabilityshield" },
    { &lbl_80197014, "fx_jnshield" },
    { &lbl_80197018, "fx_laserpulseeye" },
    { &lbl_8019701C, "fx_phasesoldiercharge" },
    { &lbl_80197020, "fx_planktonshield" },
    { &lbl_80197024, "fx_sbshield" },
    { &lbl_80197028, "fx_ttshield" },
    { &lbl_8019702C, "fx_vladchargemissile" },
    { &lbl_80197030, "fx_vladshield" },
    { &lbl_80197034, "fx_walkershield" },
    { &lbl_80197038, "fx_walkershockwave" },
    { &lbl_8019703C, "generator_sparks" },
    { &lbl_80197040, "ghost_blast_flash" },
    { &lbl_80197044, "ghost_death" },
    { &lbl_80197048, "ghost_fist_chargeup" },
    { &lbl_8019704C, "ghost_fist_fire" },
    { &lbl_80197050, "ghostfist_startrail" },
    { &lbl_80197054, "ghostfist_startrailcharged" },
    { &lbl_80197058, "giantclam" },
    { &lbl_8019705C, "giantclam_rumble" },
    { &lbl_80197060, "giantclam_snap" },
    { &lbl_80197064, "giantclam_spit" },
    { &lbl_80197068, "glove_snowflake" },
    { &lbl_8019706C, "glow" },
    { &lbl_80197070, "grunt_ball" },
    { &lbl_80197074, "grunt_ball_trail" },
    { &lbl_80197078, "harvester_cannon_explosion" },
    { &lbl_8019707C, "harvester_crater_bubbles" },
    { &lbl_80197080, "harvester_water_cannon" },
    { &lbl_80197084, "head_stars" },
    { &lbl_80197088, "head_stars_orbit" },
    { &lbl_8019708C, "healthmegaorbits" },
    { &lbl_80197090, "ice_ring" },
    { &lbl_80197094, "ice_shreds_freeze" },
    { &lbl_80197098, "id" },
    { &lbl_8019709C, "idle" },
    { &lbl_801970A0, "idle1" },
    { &lbl_801970A4, "idle2" },
    { &lbl_801970A8, "idle_lp" },
    { &lbl_801970AC, "jackfenton" },
    { &lbl_801970B0, "jellyfish" },
    { &lbl_801970B4, "jellyfishharvester" },
    { &lbl_801970B8, "jfharvest_attack" },
    { &lbl_801970BC, "jfharvest_chase" },
    { &lbl_801970C0, "jimmy" },
    { &lbl_801970C4, "jimmy_wpncone" },
    { &lbl_801970C8, "jimmycs" },
    { &lbl_801970CC, "jumpDown" },
    { &lbl_801970D0, "jumpDown_Karate_STATIC" },
    { &lbl_801970D4, "jumpDown_STATIC" },
    { &lbl_801970D8, "jumpEnd" },
    { &lbl_801970DC, "jumpEnd_Karate_STATIC" },
    { &lbl_801970E0, "jumpEnd_STATIC" },
    { &lbl_801970E4, "jumpStart" },
    { &lbl_801970E8, "jumpStart_STATIC" },
    { &lbl_801970EC, "jumpUp" },
    { &lbl_801970F0, "jumpUp_Karate_STATIC" },
    { &lbl_801970F4, "jumpUp_STATIC" },
    { &lbl_801970F8, "jump_slam" },
    { &lbl_801970FC, "jump_slam_bob" },
    { &lbl_80197100, "jump_slam_cleft" },
    { &lbl_80197104, "knockBack" },
    { &lbl_80197108, "knockDown" },
    { &lbl_8019710C, "knockStand" },
    { &lbl_80197110, "labels" },
    { &lbl_80197114, "laser" },
    { &lbl_80197118, "laser_explosion" },
    { &lbl_8019711C, "laser_flash" },
    { &lbl_80197120, "luper" },
    { &lbl_80197124, "lure" },
    { &lbl_80197128, "mat" },
    { &lbl_8019712C, "matlib" },
    { &lbl_80197130, "megahealth_pickup_ground" },
    { &lbl_80197134, "megapower_pickup_ground" },
    { &lbl_80197138, "minifleabot" },
    { &lbl_8019713C, "mouth_spray" },
    { &lbl_80197140, "null" },
    { &lbl_80197144, "open" },
    { &lbl_80197148, "phase_glow" },
    { &lbl_8019714C, "phase_soldier_explode_dark" },
    { &lbl_80197150, "phase_soldier_explode_light" },
    { &lbl_80197154, "phase_soldier_summon" },
    { &lbl_80197158, "phase_soldier_summon_chargeup" },
    { &lbl_8019715C, "phasein" },
    { &lbl_80197160, "phaseout" },
    { &lbl_80197164, "pickup_damage" },
    { &lbl_80197168, "pickup_invul" },
    { &lbl_8019716C, "pickup_unlimited_power" },
    { &lbl_80197170, "pickup_unlimited_power_down" },
    { &lbl_80197174, "plank" },
    { &lbl_80197178, "plankton_ball_impact" },
    { &lbl_8019717C, "plankton_ball_trail" },
    { &lbl_80197180, "plankton_explosion_sparks" },
    { &lbl_80197184, "plankton_laser_bubbles" },
    { &lbl_80197188, "plankton_laser_explosion" },
    { &lbl_8019718C, "plankton_laser_flash" },
    { &lbl_80197190, "plankton_laser_ground" },
    { &lbl_80197194, "player_double_damage" },
    { &lbl_80197198, "player_pickup_damageboost" },
    { &lbl_8019719C, "player_pickup_invulnerability" },
    { &lbl_801971A0, "player_pickup_megahealth" },
    { &lbl_801971A4, "player_pickup_megapower" },
    { &lbl_801971A8, "player_unlimited_power" },
    { &lbl_801971AC, "poofer_puff" },
    { &lbl_801971B0, "poofer_star" },
    { &lbl_801971B4, "poofer_star_explosion" },
    { &lbl_801971B8, "popper" },
    { &lbl_801971BC, "popper_mine_explode_dark" },
    { &lbl_801971C0, "popper_mine_explode_light" },
    { &lbl_801971C4, "popper_mine_shockwave" },
    { &lbl_801971C8, "powerup" },
    { &lbl_801971CC, "powerupmegaorbits" },
    { &lbl_801971D0, "powerupunlimitedorbits" },
    { &lbl_801971D4, "qBack_hair" },
    { &lbl_801971D8, "recoil" },
    { &lbl_801971DC, "remedy_projectile" },
    { &lbl_801971E0, "remedy_rain" },
    { &lbl_801971E4, "remedy_sparks" },
    { &lbl_801971E8, "remedy_trail" },
    { &lbl_801971EC, "run_lp" },
    { &lbl_801971F0, "seesaw" },
    { &lbl_801971F4, "selection" },
    { &lbl_801971F8, "shadow" },
    { &lbl_801971FC, "shield_break_bob" },
    { &lbl_80197200, "shield_break_danny" },
    { &lbl_80197204, "shield_break_jimmy" },
    { &lbl_80197208, "shield_break_timmy" },
    { &lbl_8019720C, "shock" },
    { &lbl_80197210, "shockwave" },
    { &lbl_80197214, "shockwave_fleabot" },
    { &lbl_80197218, "shockwave_phase_sholdier" },
    { &lbl_8019721C, "shockwave_vlad" },
    { &lbl_80197220, "shoot" },
    { &lbl_80197224, "shoot_left" },
    { &lbl_80197228, "shoot_right" },
    { &lbl_8019722C, "slow_missile" },
    { &lbl_80197230, "smoke_torch" },
    { &lbl_80197234, "soak_slam_impact" },
    { &lbl_80197238, "soak_slam_ripples" },
    { &lbl_8019723C, "soundbanks" },
    { &lbl_80197240, "spark" },
    { &lbl_80197244, "spawn" },
    { &lbl_80197248, "spin" },
    { &lbl_8019724C, "splash_shield_impact" },
    { &lbl_80197250, "sprinkler" },
    { &lbl_80197254, "star_trail" },
    { &lbl_80197258, "stars_shield" },
    { &lbl_8019725C, "stars_shield_impact" },
    { &lbl_80197260, "start_recharge" },
    { &lbl_80197264, "start_turn" },
    { &lbl_80197268, "stop_recharge" },
    { &lbl_8019726C, "stunned_flinch" },
    { &lbl_80197270, "stunned_lp" },
    { &lbl_80197274, "stunned_walk" },
    { &lbl_80197278, "summon" },
    { &lbl_8019727C, "switch" },
    { &lbl_80197280, "timmy" },
    { &lbl_80197284, "timmychin" },
    { &lbl_80197288, "timmycs" },
    { &lbl_8019728C, "turn_left" },
    { &lbl_80197290, "turn_right" },
    { &lbl_80197294, "type" },
    { &lbl_80197298, "unfold" },
    { &lbl_8019729C, "vlad" },
    { &lbl_801972A0, "vlad_cluster" },
    { &lbl_801972A4, "vlad_fast_missile_trail" },
    { &lbl_801972A8, "vlad_fist_chargeup" },
    { &lbl_801972AC, "vlad_fist_fire" },
    { &lbl_801972B0, "vlad_missile" },
    { &lbl_801972B4, "vlad_missile_explosion_sparks" },
    { &lbl_801972B8, "vlad_missile_impact" },
    { &lbl_801972BC, "vlad_missile_trail" },
    { &lbl_801972C0, "vlad_shield" },
    { &lbl_801972C4, "walk_lp" },
    { &lbl_801972C8, "walker" },
    { &lbl_801972CC, "walker_chains_explosion" },
    { &lbl_801972D0, "walker_chains_orbit" },
    { &lbl_801972D4, "walker_dash" },
    { &lbl_801972D8, "walker_dashcharge" },
    { &lbl_801972DC, "walker_dust_trail" },
    { &lbl_801972E0, "walker_ghostblast" },
    { &lbl_801972E4, "walker_jumpslam" },
    { &lbl_801972E8, "walker_slam" },
    { &lbl_801972EC, "water_spray" },
    { &lbl_801972F0, "water_spray_ripples" },
};

static TPString8Initialiser s_oNameInitialiser(s_aNameStrings, sizeof(s_aNameStrings) / sizeof(*s_aNameStrings), TTRUE);

// Twelve more bytes of .bss follow the initialiser in the original. Nothing
// refers to them (a static the linker dropped the code for), so only their
// size is known.
static TUINT8 s_aUnk800E8F64[0xC];
