#include "border_window.h"

namespace imgui { 

imgui_bordered_window ImguiBorderedWindow( rect2f Region, v2 CornerSize, r32 HeaderSize )
{
  imgui_bordered_window Result = {};
  Result.LeftID = NewButtonID();
  Result.RightID = NewButtonID();
  Result.TopID = NewButtonID();
  Result.BotID = NewButtonID();
  Result.BotLeftID = NewButtonID();
  Result.BotRightID = NewButtonID();
  Result.TopLeftID = NewButtonID();
  Result.TopRightID = NewButtonID();
  Result.HeaderID = NewButtonID();
  Result.Region = Region;
  Result.CornerSize = CornerSize;
  Result.HeaderSize = HeaderSize;
  Result.Position = imgui_bordered_window::position::FLOATING;
  Result.PreviousRegion = Region;
  return Result;
}

inline file_local v2 SetMouseDownOffset(imgui_bordered_window* BorderWindow, const rect2f& BorderRect) {
  if(GlobalImguiContext->ActiveID.idEdge)
  {
    BorderWindow->MouseDownOffset = Offset(BorderRect, V2(GlobalImguiContext->MouseX, GlobalImguiContext->MouseY));
  }
  return BorderWindow->MouseDownOffset;
}

inline file_local v2 UpdateLeft(const rect2f& LeftBorder, const rect2f& Region, const rect2f& EnclosingRegion, const v2& MinWindowSize, v2 MouseDownOffset){
    r32 RegionLeft = GlobalImguiContext->MouseX + (Width(LeftBorder) - MouseDownOffset.X);
    r32 NewRegionLeft = Clamp(RegionLeft, Left(EnclosingRegion) + Width(LeftBorder), Right(Region)-MinWindowSize.X);
    v2 Result = V2(NewRegionLeft, Right(Region));
    return Result;
}

inline file_local void UpdateLeftBorder(imgui_bordered_window* BorderWindow, const rect2f& EnclosingRegion, const v2& MinWindowSize, const imgui_button_color& BorderColor) {
  
  rect2f Region = BorderWindow->Region;
  rect2f LeftBorder = Rect2f(
    Region.X - BorderWindow->CornerSize.X,
    Region.Y,
    BorderWindow->CornerSize.X,
    Region.H + BorderWindow->HeaderSize);
  if(ImguiPlainButton(GlobalImguiContext, BorderWindow->LeftID, LeftBorder, BorderColor))
  {
    v2 MouseDownOffset = SetMouseDownOffset(BorderWindow, LeftBorder);
    v2 NewX = UpdateLeft(LeftBorder, Region, EnclosingRegion, MinWindowSize, MouseDownOffset);
    Region.X = NewX.X;
    Region.W = NewX.Y - NewX.X;
  }
  BorderWindow->Region = Region;
}

inline file_local v2 UpdateRight(const rect2f& RightBorder, const rect2f& Region, const rect2f& EnclosingRegion, const v2& MinWindowSize, v2 MouseDownOffset){
  r32 RegionRight = GlobalImguiContext->MouseX - MouseDownOffset.X;
  r32 NewRegionRight = Clamp(RegionRight, Left(Region) + MinWindowSize.X, Right(EnclosingRegion) - Width(RightBorder));
  v2 Result = V2(Left(Region), NewRegionRight);
  return Result;
}

void UpdateRightBorder(imgui_bordered_window* BorderWindow, const rect2f& EnclosingRegion, const v2& MinWindowSize, const imgui_button_color& BorderColor) {
  
  rect2f Region = BorderWindow->Region;
  rect2f RightBorder = Rect2f(
    Region.X + Region.W,
    Region.Y,
    BorderWindow->CornerSize.X,
    Region.H + BorderWindow->HeaderSize);
  if(ImguiPlainButton(GlobalImguiContext, BorderWindow->RightID, RightBorder, BorderColor))
  {
    v2 MouseDownOffset = SetMouseDownOffset(BorderWindow, RightBorder);
    v2 NewX = UpdateRight(RightBorder, Region, EnclosingRegion, MinWindowSize, MouseDownOffset);
    Region.X = NewX.X;
    Region.W = NewX.Y - NewX.X;
  }
  BorderWindow->Region = Region;
}

inline file_local v2 UpdateTop(const rect2f& TopBorder, const rect2f& Region, r32 HeaderSize, const rect2f& EnclosingRegion, const v2& MinWindowSize, v2 MouseDownOffset){

  r32 RegionTop = GlobalImguiContext->MouseY - MouseDownOffset.Y - HeaderSize;
  r32 NewRegionTop = Clamp(RegionTop, Bot(Region) + MinWindowSize.Y, Top(EnclosingRegion) - Height(TopBorder) - HeaderSize);
  v2 Result = V2(Bot(Region), NewRegionTop);
  return Result;
}

void UpdateTopBorder(imgui_bordered_window* BorderWindow, const rect2f& EnclosingRegion, const v2& MinWindowSize, const imgui_button_color& BorderColor) {
  
  rect2f Region = BorderWindow->Region;
  rect2f TopBorder = Rect2f(
    Region.X,
    Region.Y + Region.H + BorderWindow->HeaderSize,
    Region.W,
    BorderWindow->CornerSize.Y);
  if(ImguiPlainButton(GlobalImguiContext, BorderWindow->TopID, TopBorder, BorderColor))
  {
    v2 MouseDownOffset = SetMouseDownOffset(BorderWindow, TopBorder);
    v2 NewY = UpdateTop(TopBorder, Region, BorderWindow->HeaderSize, EnclosingRegion, MinWindowSize, MouseDownOffset);
    Region.Y = NewY.X;
    Region.H = NewY.Y - NewY.X;
  }
  BorderWindow->Region = Region;
}

inline file_local v2 UpdateBot(const rect2f& BotBorder, const rect2f& Region, const rect2f& EnclosingRegion, const v2& MinWindowSize, v2 MouseDownOffset){
  r32 RegionBot = GlobalImguiContext->MouseY + (Height(BotBorder) - MouseDownOffset.Y);
  r32 NewRegionBot = Clamp(RegionBot, Bot(EnclosingRegion) + Height(BotBorder), Top(Region) - MinWindowSize.Y);
  v2 Result = V2(NewRegionBot, Top(Region));
  return Result;
}

void UpdateBotBorder(imgui_bordered_window* BorderWindow, const rect2f& EnclosingRegion, const v2& MinWindowSize, const imgui_button_color& BorderColor) {

  rect2f Region = BorderWindow->Region;
  rect2f BotBorder = Rect2f(
    Region.X,
    Region.Y - BorderWindow->CornerSize.Y,
    Region.W,
    BorderWindow->CornerSize.Y);
  if(ImguiPlainButton(GlobalImguiContext, BorderWindow->BotID, BotBorder, BorderColor))
  {
    v2 MouseDownOffset = SetMouseDownOffset(BorderWindow, BotBorder);
    v2 NewY = UpdateBot(BotBorder, Region, EnclosingRegion, MinWindowSize, MouseDownOffset);
    Region.Y = NewY.X;
    Region.H = NewY.Y - NewY.X;
  }
  BorderWindow->Region = Region;
}

void UpdateBotLeftCorner(imgui_bordered_window* BorderWindow, const rect2f& EnclosingRegion, const v2& MinWindowSize, const imgui_button_color& BorderColor) {  
  
  rect2f Region = BorderWindow->Region;
  rect2f BotLeftCorner = Rect2f(
    Region.X - BorderWindow->CornerSize.X,
    Region.Y - BorderWindow->CornerSize.Y,
    BorderWindow->CornerSize.X,
    BorderWindow->CornerSize.Y);
  if(ImguiPlainButton(GlobalImguiContext, BorderWindow->BotLeftID, BotLeftCorner, BorderColor))
  {
    v2 MouseDownOffset = SetMouseDownOffset(BorderWindow, BotLeftCorner);
    v2 NewX = UpdateLeft(BotLeftCorner, Region, EnclosingRegion, MinWindowSize, MouseDownOffset);
    v2 NewY = UpdateBot(BotLeftCorner, Region, EnclosingRegion, MinWindowSize, MouseDownOffset);
    Region = Rect2f(NewX.X, NewY.X, NewX.Y - NewX.X, NewY.Y - NewY.X);
  }
  BorderWindow->Region = Region;
}

void UpdateBotRightCorner(imgui_bordered_window* BorderWindow, const rect2f& EnclosingRegion, const v2& MinWindowSize, const imgui_button_color& BorderColor) {
  
  rect2f Region = BorderWindow->Region;
  rect2f BotRightCorner = Rect2f(
    Region.X + Region.W,
    Region.Y - BorderWindow->CornerSize.Y,
    BorderWindow->CornerSize.X,
    BorderWindow->CornerSize.Y);
  if(ImguiPlainButton(GlobalImguiContext, BorderWindow->BotRightID, BotRightCorner, BorderColor))
  {
    v2 MouseDownOffset = SetMouseDownOffset(BorderWindow, BotRightCorner);
    v2 NewX = UpdateRight(BotRightCorner, Region, EnclosingRegion, MinWindowSize, MouseDownOffset);
    v2 NewY = UpdateBot(BotRightCorner, Region, EnclosingRegion, MinWindowSize, MouseDownOffset);
    Region = Rect2f(NewX.X, NewY.X, NewX.Y - NewX.X, NewY.Y - NewY.X);
  }
  BorderWindow->Region = Region;
}

void UpdateTopLeftCorner(imgui_bordered_window* BorderWindow, const rect2f& EnclosingRegion, const v2& MinWindowSize, const imgui_button_color& BorderColor) {

  rect2f Region = BorderWindow->Region;
  rect2f TopLeftCorner  = Rect2f(Region.X - BorderWindow->CornerSize.X, Region.Y + Region.H + BorderWindow->HeaderSize, BorderWindow->CornerSize.X, BorderWindow->CornerSize.Y);
  if(ImguiPlainButton(GlobalImguiContext, BorderWindow->TopLeftID, TopLeftCorner, BorderColor))
  {
    v2 MouseDownOffset = SetMouseDownOffset(BorderWindow, TopLeftCorner);
    v2 NewX = UpdateLeft(TopLeftCorner, Region, EnclosingRegion, MinWindowSize, MouseDownOffset);
    v2 NewY = UpdateTop(TopLeftCorner, Region, BorderWindow->HeaderSize, EnclosingRegion, MinWindowSize, MouseDownOffset);
    Region = Rect2f(NewX.X, NewY.X, NewX.Y - NewX.X, NewY.Y - NewY.X);
  }
  BorderWindow->Region = Region;
}

void UpdateTopRightCorner(imgui_bordered_window* BorderWindow, const rect2f& EnclosingRegion, const v2& MinWindowSize, const imgui_button_color& BorderColor) {

  rect2f Region = BorderWindow->Region;
  rect2f TopRightCorner = Rect2f(Region.X + Region.W, Region.Y + Region.H + BorderWindow->HeaderSize, BorderWindow->CornerSize.X, BorderWindow->CornerSize.Y);
  if(ImguiPlainButton(GlobalImguiContext, BorderWindow->TopRightID, TopRightCorner, BorderColor))
  {
    v2 MouseDownOffset = SetMouseDownOffset(BorderWindow, TopRightCorner);
    v2 NewX = UpdateRight(TopRightCorner, Region, EnclosingRegion, MinWindowSize, MouseDownOffset);
    v2 NewY = UpdateTop(TopRightCorner, Region, BorderWindow->HeaderSize, EnclosingRegion, MinWindowSize, MouseDownOffset);
    Region = Rect2f(NewX.X, NewY.X, NewX.Y - NewX.X, NewY.Y - NewY.X);
  }
  BorderWindow->Region = Region;
}

void UpdateHeaderRegion(imgui_bordered_window* BorderWindow, utf8_byte* HeaderText, const rect2f& EnclosingRegion, const v2& MinWindowSize){

  rect2f Region = BorderWindow->Region;
  rect2f HeaderBarRect = Rect2f(Region.X, Region.Y + Region.H, Region.W, BorderWindow->HeaderSize);
  render::PrintText(HeaderBarRect, render::typographic_alignment::CENTERED, GlobalState->ImguiContext.FontSize, HeaderText, V4(1.0,1.0,1.0,1.0));
  render::DrawOverlayQuadCanonicalSpace(CenteredRect(HeaderBarRect), imgui::GetColor(&GlobalState->ColorTable, "seal brown"));
  
  if(ImguiButton(GlobalImguiContext, BorderWindow->HeaderID, HeaderBarRect))
  {
    v2 MouseDownOffset = SetMouseDownOffset(BorderWindow, HeaderBarRect);
    r32 MinimumVisibleHeaderSize = 0.02;
    Region.X = Clamp(GlobalImguiContext->MouseX - MouseDownOffset.X,
      Left(EnclosingRegion) - Minimum(MouseDownOffset.X, HeaderBarRect.W - MinimumVisibleHeaderSize),
      Right(EnclosingRegion) - Maximum(MouseDownOffset.X, MinimumVisibleHeaderSize));
    Region.Y = Clamp(GlobalImguiContext->MouseY - MouseDownOffset.Y - Height(Region),
      Bot(EnclosingRegion) - Height(Region),
      Top(EnclosingRegion) - Height(Region) - BorderWindow->HeaderSize - BorderWindow->CornerSize.Y);

    r32 SnapPadding = 0.01;

    imgui_bordered_window::position PreviousPosition = BorderWindow->Position;
    imgui_bordered_window::position NewPosition = PreviousPosition;
    rect2f NewRegion = {};
    if(GlobalImguiContext->MouseX < Left(EnclosingRegion) +  SnapPadding) {
      v4 Color = imgui::GetColor(&GlobalState->ColorTable, "seal brown");
      Color.W =0.7;
      NewRegion = Rect2f(EnclosingRegion.X, EnclosingRegion.Y, Region.W, EnclosingRegion.H);
      render::DrawOverlayQuadCanonicalSpace(CenteredRect(NewRegion), Color);
      NewPosition = imgui_bordered_window::position::LEFT;
    }else if (GlobalImguiContext->MouseX > Right(EnclosingRegion) -  SnapPadding){
      v4 Color = imgui::GetColor(&GlobalState->ColorTable, "seal brown");
      Color.W =0.7;
      NewRegion = Rect2f(EnclosingRegion.X + EnclosingRegion.W - Region.W, EnclosingRegion.Y, Region.W, EnclosingRegion.H);
      render::DrawOverlayQuadCanonicalSpace(CenteredRect(NewRegion), Color);
      NewPosition = imgui_bordered_window::position::RIGHT;
    }else if (GlobalImguiContext->MouseY > Top(EnclosingRegion) -  SnapPadding){
      v4 Color = imgui::GetColor(&GlobalState->ColorTable, "seal brown");
      Color.W =0.7;
      NewRegion = EnclosingRegion;
      render::DrawOverlayQuadCanonicalSpace(CenteredRect(NewRegion), Color);
      NewPosition = imgui_bordered_window::position::FULL_SCREEN;
    }
  }

  BorderWindow->Region = Region;
}

void DoImguiBorderWindow(
  imgui_bordered_window* BorderWindow,
  rect2f EnclosingRegion,
  const char HeaderText[],
  const imgui_button_color& BorderColor
){
  rect2f Region = BorderWindow->Region;

  v2 MinWindowSize = V2(0.2,0.2);
  UpdateLeftBorder(BorderWindow, EnclosingRegion, MinWindowSize, BorderColor);
  UpdateRightBorder(BorderWindow, EnclosingRegion, MinWindowSize, BorderColor);
  UpdateTopBorder(BorderWindow, EnclosingRegion, MinWindowSize, BorderColor);
  UpdateBotBorder(BorderWindow, EnclosingRegion, MinWindowSize, BorderColor);

  UpdateBotLeftCorner(BorderWindow, EnclosingRegion, MinWindowSize, BorderColor);
  UpdateBotRightCorner(BorderWindow, EnclosingRegion, MinWindowSize, BorderColor);
  UpdateTopLeftCorner(BorderWindow, EnclosingRegion, MinWindowSize, BorderColor);
  UpdateTopRightCorner(BorderWindow, EnclosingRegion, MinWindowSize, BorderColor);

  UpdateHeaderRegion(BorderWindow, (utf8_byte *) HeaderText, EnclosingRegion, MinWindowSize);
  
#if 0
  if(IsReleased(BorderWindow->HeaderID)){
    /*
    switch(BorderWindow->Position){
      case imgui_bordered_window::position::LEFT: {
        BorderWindow->PreviousRegion = Region;
        Region = Rect2f(EnclosingRegion.X, EnclosingRegion.Y, Region.W, EnclosingRegion.H);
      }break;
      case imgui_bordered_window::position::RIGHT: {
        BorderWindow->PreviousRegion = Region;
        Region = Rect2f(EnclosingRegion.X + EnclosingRegion.W - Region.W, EnclosingRegion.Y, Region.W, EnclosingRegion.H);
      }break;
    }
    */
    Platform.DEBUGPrint("ActiveID %d HeaderID %d HeaderEdge %s\n",
      GlobalImguiContext->ActiveID.id,
      BorderWindow->HeaderID.id,
      BorderWindow->HeaderID.idEdge ? "true" : "false");
  }
#endif
  //BorderWindow->Region = Region;
}


} // namespace imgui