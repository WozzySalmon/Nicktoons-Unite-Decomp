// Unit 0x7F052674-0x7F052BAC: the game's main (called by the start-up code
// in main.dol), as OpenJPOG's main.cpp: it starts Toshi, creates and runs
// the application (g_oTheApp, game/AApplication.cpp) and then takes the
// engine down again.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TClass.h"
#include "toshi/TUtil.h"
#include "toshi/TMemory.h"
#include "toshi/TFreeList.h"
#include "toshi/TPString8Static.h"
#include "toshi/TStringManager.h"
#include "toshi/TPString8Pool.h"
#include "toshi/TPString16.h"
#include "toshi/TString8.h"
#include "toshi/TGUIFrameComponent.h"
#include "toshi/TGUIIconComponent.h"
#include "toshi/TGUITextComponent.h"
#include "game/AApplication.h"
#include "game/ALocaleManager.h"

// The GUI classes whose definition files create objects by name; only their
// TClass objects are used here.
class TGUIVerticalTripletComponent {
public:
    static TClass ms_oClass;
};
class TGUIHorizontalTripletComponent {
public:
    static TClass ms_oClass;
};
class TGUIStretch1x5Component {
public:
    static TClass ms_oClass;
};
class TGUIStretch5x1Component {
public:
    static TClass ms_oClass;
};
class TGUISineFunction {
public:
    static TClass ms_oClass;
};
class TGUISawtoothFunction {
public:
    static TClass ms_oClass;
};
class TGUIConstantFunction {
public:
    static TClass ms_oClass;
};

// Start-up and shut-down functions in other units.
// The GameCube start-up (toshi/GCInit.cpp).
void GCInit(TINT argc, TCHAR **argv) __asm__("GCInit__Fv");
// Frees one of the game's memory pools (game/AMemoryPools.cpp).
void DestroyPool(TINT a_iPool) __asm__("DestroyPool__Fi");
// TString8's default allocator callback (toshi/TString.cpp reads it).
extern T2Allocator *(*g_pfnStringAllocator)();

// The PlayStation 2 version's IOP modules; nothing on the GameCube reads it.
const TCHAR *g_apszIOPModules[] = {
    "SIO2MAN", "SIO2MAN", "MTAPMAN", "PADMAN", "MCMAN", "MCSERV", "LIBSD", "SDRDRV", "FMOD", TNULL,
};

// Copies the TClass of each GUI class whose objects the GUI definition files
// create by name, so the linker keeps those classes.
void ReferenceGUIClasses()
{
    { TClass oClass(TGUIVerticalTripletComponent::ms_oClass); }
    { TClass oClass(TGUIHorizontalTripletComponent::ms_oClass); }
    { TClass oClass(TGUIStretch1x5Component::ms_oClass); }
    { TClass oClass(TGUIStretch5x1Component::ms_oClass); }
    { TClass oClass(TGUIFrameComponent::ms_oClass); }
    { TClass oClass(TGUIIconComponent::ms_oClass); }
    { TClass oClass(TGUITextComponent::ms_oClass); }
    { TClass oClass(TGUISineFunction::ms_oClass); }
    { TClass oClass(TGUISawtoothFunction::ms_oClass); }
    { TClass oClass(TGUIConstantFunction::ms_oClass); }
}

TBOOL DeinitialiseClassCallback(TClass *a_pClass, void *a_pData)
{
    if (a_pClass->IsInitialized())
        a_pClass->Deinitialize();
    return TTRUE;
}

int main(int argc, char **argv)
{
    GCInit(argc, argv);
    TUtil::ToshiCreate("", 0, 0);
    TMemory::DumpMemInfo();
    TMemory::DebugPrintHALMemInfo("start");
    TFreeList::PreallocateAll();
    TMemory::TestMemIntegrity(TNULL);
    ReferenceGUIClasses();
    TMemory::DebugPrintHALMemInfo(TNULL);
    if (g_oTheApp.Create("NickToons - (c) Blue Tongue Software", argc, argv) == TTRUE) {
        TMemory::DebugPrintHALMemInfo(TNULL);
        g_oTheApp.Execute();
    }
    TObject::ms_oClass.RecurseTree(TNULL, TNULL, DeinitialiseClassCallback, TNULL);
    TPString8Static::DeinitialiseStatic();
    ALocaleManager::Destroy();
    TStringPools *pStrings = TStringPools::ms_pInstance;
    delete TStringPools::GetTPString8Pool();
    pStrings->SetTPString8Pool(TNULL);
    delete TStringPools::GetTPString16Pool();
    pStrings->SetTPString16Pool(TNULL);
    TFreeList::DeinitialiseAll();
    g_pfnStringAllocator = TString8::GetDefaultAllocatorCB;
    DestroyPool(0);
    TUtil::ToshiDestroy();
    return 0;
}
