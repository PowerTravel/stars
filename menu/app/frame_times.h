#pragma once

#include "menu/imgui/border_window.h"
#include "debug.h"

namespace imgui { 
namespace app {

struct frame_times {
  imgui_bordered_window FramesWindow;
  imgui_bordered_window ThreadsWindow;
  b32 ThreadsWindowActive;
  debug_state* DebugState;
  debug_frame* SelectedFrame;
  debug_thread* SelectedThread;
};

frame_times* CreateFrameTimes(memory_arena* Arena, debug_state* DebugState);
void DrawFrameTimes(menu* AppImgui);
} // namespace app
} // namespace imgui

