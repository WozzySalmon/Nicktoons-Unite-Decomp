// Unit 0x7F245D70-0x7F246108: the game's console variables (named settings,
// include/game/AConsoleVar.h). Only their static initialiser and destructor
// code is here; other units read their values.

#include <new>
#include "toshi/TMemory.h"
#include "game/AConsoleVar.h"

AConsoleVar g_cvCollisionPushback("collision_pushback", 0.1f);
AConsoleVar g_cvCollisionVerticalPushback("collision_vertical_pushback", 0.01f);
AConsoleVar g_cvCollisionOscillateDot("collision_oscillate_dot", -0.1f);
AConsoleVar g_cvNetworkBuildSegment("network_build_segment", -1);
AConsoleVar g_cvNetworkClearIsolatedNodes("network_clear_isolated_nodes", true);
AConsoleVar g_cvNetworkShowVisitedNodes("network_show_visited_nodes", false);
AConsoleVar g_cvAIPauseEnemies("ai_pause_enemies", false);
AConsoleVar g_cvAIPausePlayers("ai_pause_players", false);
AConsoleVar g_cvEntityShowClassname("entity_show_classname", false);
AConsoleVar g_cvEntityShowName("entity_show_name", false);
AConsoleVar g_cvEntityShowPosition("entity_show_position", false);
AConsoleVar g_cvEntityShowCollisionObj("entity_show_collision_obj", false);
AConsoleVar g_cvGodMode("god_mode", false);
AConsoleVar g_cvAIFollowspeedBoost("ai_followspeed_boost", 0.3f);
AConsoleVar g_cvAIFollowmouseClick("ai_followmouse_click", false);
AConsoleVar g_cvSoundShowBreakpoints("sound_show_breakpoints", false);
AConsoleVar g_cvShaderLineZtest("shader_line_ztest", true);
AConsoleVar g_cvEntityRenderPtr("entity_render_ptr", false);
AConsoleVar g_cvWorldShowVolumes("world_show_volumes", false);
