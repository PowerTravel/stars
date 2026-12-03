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

inline file_local void UpdateLeftBorder(imgui_bordered_window* BorderWindow, const rect2f& EnclosingRegion, const v2& MinWindowSize, const imgui_button_color& BorderColor) {
  
  rect2f Region = BorderWindow->Region;
  rect2f LeftBorder = Rect2f(Region.X - BorderWindow->CornerSize.X, Region.Y, BorderWindow->CornerSize.X, Region.H);
  if(ImguiPlainButton(GlobalImguiContext, BorderWindow->LeftID, LeftBorder, BorderColor))
  {
    v2 MouseDownOffset = SetMouseDownOffset(BorderWindow, LeftBorder);

    r32 RegionLeft = GlobalImguiContext->MouseX + (Width(LeftBorder) - MouseDownOffset.X);
    r32 NewRegionLeft = Clamp(RegionLeft, Left(EnclosingRegion) + Width(LeftBorder), Right(Region)-MinWindowSize.X);

    r32 OldRegionRight = Right(Region);
    Region.X = NewRegionLeft;
    Region.W = OldRegionRight - Left(Region);
  }
  BorderWindow->Region = Region;
}

void UpdateRightBorder(imgui_bordered_window* BorderWindow, const rect2f& EnclosingRegion, const v2& MinWindowSize, const imgui_button_color& BorderColor) {
  rect2f Region = BorderWindow->Region;
  rect2f RightBorder = Rect2f(Region.X + Region.W, Region.Y, BorderWindow->CornerSize.X, Region.H);
  if(ImguiPlainButton(GlobalImguiContext, BorderWindow->RightID, RightBorder, BorderColor))
  {
    v2 MouseDownOffset = SetMouseDownOffset(BorderWindow, RightBorder);

    r32 RegionRight = GlobalImguiContext->MouseX - MouseDownOffset.X;
    r32 NewRegionRight = Clamp(RegionRight, Left(Region) + MinWindowSize.X, Right(EnclosingRegion) - Width(RightBorder));

    Region.W = NewRegionRight - Left(Region);
  }
  BorderWindow->Region = Region;
}

void UpdateTopBorder(imgui_bordered_window* BorderWindow, const rect2f& EnclosingRegion, const v2& MinWindowSize, const imgui_button_color& BorderColor) {
  rect2f Region = BorderWindow->Region;
  rect2f TopBorder = Rect2f(Region.X, Region.Y + Region.H, Region.W, BorderWindow->CornerSize.Y);
  if(ImguiPlainButton(GlobalImguiContext, BorderWindow->TopID, TopBorder, BorderColor))
  {
    v2 MouseDownOffset = SetMouseDownOffset(BorderWindow, TopBorder);

    r32 RegionTop = GlobalImguiContext->MouseY - BorderWindow->MouseDownOffset.Y;
    r32 NewRegionTop = Clamp(RegionTop, Bot(Region) + MinWindowSize.Y, Top(EnclosingRegion) - Height(TopBorder));
    
    Region.H = NewRegionTop - Bot(Region);
  }
  BorderWindow->Region = Region;
}

void UpdateBotBorder(imgui_bordered_window* BorderWindow, const rect2f& EnclosingRegion, const v2& MinWindowSize, const imgui_button_color& BorderColor) {
  rect2f Region = BorderWindow->Region;
  rect2f BotBorder = Rect2f(Region.X, Region.Y - BorderWindow->CornerSize.Y, Region.W, BorderWindow->CornerSize.Y);
  if(ImguiPlainButton(GlobalImguiContext, BorderWindow->BotID, BotBorder, BorderColor))
  {
    v2 MouseDonwOffset = SetMouseDownOffset(BorderWindow, BotBorder);

    r32 RegionBot = GlobalImguiContext->MouseY + (Height(BotBorder) - BorderWindow->MouseDownOffset.Y);
    r32 NewRegionBot = Clamp(RegionBot, Bot(EnclosingRegion) + Height(BotBorder), Top(Region) - MinWindowSize.Y);
    
    r32 OldRegionTop = Top(Region);
    Region.Y = NewRegionBot;
    Region.H = OldRegionTop - Region.Y;
  }
  BorderWindow->Region = Region;
}

void UpdateBotLeftCorner(imgui_bordered_window* BorderWindow, const imgui_button_color & BorderColor, rect2f* Region) {
  rect2f BotLeftCorner = Rect2f(Region->X - BorderWindow->CornerSize.X, Region->Y - BorderWindow->CornerSize.Y, BorderWindow->CornerSize.X, BorderWindow->CornerSize.Y);
  if(ImguiPlainButton(&GlobalState->ImguiContext, BorderWindow->BotLeftID, BotLeftCorner, BorderColor))
  {
    if(GlobalState->ImguiContext.ActiveID.idEdge)
    {
      BorderWindow->BotLeftDiff.X = GlobalState->ImguiContext.MouseX - BotLeftCorner.X;
      BorderWindow->BotLeftDiff.Y = GlobalState->ImguiContext.MouseY - BotLeftCorner.Y;
    }

    r32 OldY = Region->Y + Region->H;
    Region->Y = GlobalState->ImguiContext.MouseY + (BorderWindow->CornerSize.Y - BorderWindow->BotLeftDiff.Y);
    Region->H = OldY - Region->Y;

    r32 OldX = Region->X + Region->W;
    Region->X = GlobalState->ImguiContext.MouseX + (BorderWindow->CornerSize.X - BorderWindow->BotLeftDiff.X);
    Region->W = OldX - Region->X;
  }
}

void UpdateBotRightCorner(imgui_bordered_window* BorderWindow, const imgui_button_color & BorderColor, rect2f* Region) {

  rect2f BotRightCorner = Rect2f(Region->X + Region->W, Region->Y - BorderWindow->CornerSize.Y, BorderWindow->CornerSize.X, BorderWindow->CornerSize.Y);
  if(ImguiPlainButton(&GlobalState->ImguiContext, BorderWindow->BotRightID, BotRightCorner, BorderColor))
  {
    if(GlobalState->ImguiContext.ActiveID.idEdge)
    {
      BorderWindow->BotRightDiff.X = GlobalState->ImguiContext.MouseX - BotRightCorner.X;
      BorderWindow->BotRightDiff.Y = GlobalState->ImguiContext.MouseY - BotRightCorner.Y;
    }

    r32 OldY = Region->Y + Region->H;
    Region->Y = GlobalState->ImguiContext.MouseY + (BorderWindow->CornerSize.Y - BorderWindow->BotRightDiff.Y);
    Region->H = OldY - Region->Y;

    Region->W = GlobalState->ImguiContext.MouseX - Region->X - BorderWindow->BotRightDiff.X;
  }
}

void UpdateTopLeftCorner(imgui_bordered_window* BorderWindow, const imgui_button_color & BorderColor, rect2f* Region) {

  rect2f TopLeftCorner  = Rect2f(Region->X - BorderWindow->CornerSize.X, Region->Y + Region->H, BorderWindow->CornerSize.X, BorderWindow->CornerSize.Y);
  if(ImguiPlainButton(&GlobalState->ImguiContext, BorderWindow->TopLeftID, TopLeftCorner, BorderColor))
  {
    if(GlobalState->ImguiContext.ActiveID.idEdge)
    {
      BorderWindow->TopLeftDiff.X = GlobalState->ImguiContext.MouseX - TopLeftCorner.X;
      BorderWindow->TopLeftDiff.Y = GlobalState->ImguiContext.MouseY - TopLeftCorner.Y;
    }

    Region->H = GlobalState->ImguiContext.MouseY - Region->Y - BorderWindow->TopLeftDiff.Y;

    r32 OldX = Region->X + Region->W;
    Region->X = GlobalState->ImguiContext.MouseX + (BorderWindow->CornerSize.X - BorderWindow->TopLeftDiff.X);
    Region->W = OldX - Region->X;
  }
}

void UpdateTopRightCorner(imgui_bordered_window* BorderWindow, const imgui_button_color & BorderColor, rect2f* Region) {

  rect2f TopRightCorner = Rect2f(Region->X + Region->W, Region->Y + Region->H, BorderWindow->CornerSize.X, BorderWindow->CornerSize.Y);
  if(ImguiPlainButton(GlobalImguiContext, BorderWindow->TopRightID, TopRightCorner, BorderColor))
  {
    if(GlobalState->ImguiContext.ActiveID.idEdge)
    {
      BorderWindow->TopRightDiff.X = GlobalState->ImguiContext.MouseX - TopRightCorner.X;
      BorderWindow->TopRightDiff.Y = GlobalState->ImguiContext.MouseY - TopRightCorner.Y;
    }
    Region->H = GlobalState->ImguiContext.MouseY - Region->Y - BorderWindow->TopRightDiff.Y;
    Region->W = GlobalState->ImguiContext.MouseX - Region->X - BorderWindow->TopRightDiff.X;
  }
}

void DoImguiBorderWindow(
  imgui_bordered_window* BorderWindow,
  rect2f EnclosingRegion,
  const char Header[],
  const imgui_button_color& BorderColor
){
  rect2f Region = BorderWindow->Region;

  rect2f HeaderBarRect = Rect2f(Region.X, Region.Y + Region.H - BorderWindow->HeaderSize, Region.W, BorderWindow->HeaderSize);

  v2 MinWindowSize = V2(0.2,0.2);
  UpdateLeftBorder(BorderWindow, EnclosingRegion, MinWindowSize, BorderColor);
  UpdateRightBorder(BorderWindow, EnclosingRegion, MinWindowSize, BorderColor);
  UpdateTopBorder(BorderWindow, EnclosingRegion, MinWindowSize, BorderColor);
  UpdateBotBorder(BorderWindow, EnclosingRegion, MinWindowSize, BorderColor);

  UpdateBotLeftCorner(BorderWindow, BorderColor, &Region);
  UpdateBotRightCorner(BorderWindow, BorderColor, &Region);
  UpdateTopLeftCorner(BorderWindow, BorderColor, &Region);
  UpdateTopRightCorner(BorderWindow, BorderColor, &Region);

  rect2f ActiveEnclosingRegion = Shrink(EnclosingRegion, BorderWindow->CornerSize);

  r32 DescentOffset = GlobalRenderer->Font.GetCanonicalFontDescenOffset(GlobalState->ImguiContext.FontSize);
  r32 TextWidth = GlobalRenderer->Font.GetTextSizeCanonicalSpace(GlobalState->ImguiContext.FontSize, (utf8_byte*) Header).X;
  v2 TextOrigin = V2(HeaderBarRect.X + (HeaderBarRect.W - TextWidth) * 0.5f, HeaderBarRect.Y + DescentOffset);
  render::DrawTextCanonicalSpace(TextOrigin, HeaderBarRect, GlobalState->ImguiContext.FontSize, (utf8_byte *) Header, V4(1.0,1.0,1.0,1.0));  
  render::DrawOverlayQuadCanonicalSpace(CenteredRect(HeaderBarRect), imgui::GetColor(&GlobalState->ColorTable, "seal brown"));

  if(ImguiButton(&GlobalState->ImguiContext, BorderWindow->HeaderID, HeaderBarRect))
  {
    if(GlobalState->ImguiContext.ActiveID.idEdge)
    {
      BorderWindow->HeaderDiff = V2(GlobalState->ImguiContext.MouseX - Region.X, GlobalState->ImguiContext.MouseY - Region.Y);
    }

    Region.X = Clamp(GlobalState->ImguiContext.MouseX - BorderWindow->HeaderDiff.X,
      Left(EnclosingRegion) - BorderWindow->HeaderDiff.X,
      Right(EnclosingRegion)- BorderWindow->HeaderDiff.X);
    Region.Y = Clamp(GlobalState->ImguiContext.MouseY - BorderWindow->HeaderDiff.Y,
      Bot(EnclosingRegion) - BorderWindow->HeaderDiff.Y,
      Top(EnclosingRegion) - Region.H);

    r32 SnapPadding = 0.01;

    imgui_bordered_window::position PreviousPosition = BorderWindow->Position;
    imgui_bordered_window::position NewPosition = PreviousPosition;
    rect2f NewRegion = {};
    if(GlobalState->ImguiContext.MouseX < Left(EnclosingRegion) +  SnapPadding) {
      v4 Color = imgui::GetColor(&GlobalState->ColorTable, "seal brown");
      Color.W =0.7;
      NewRegion = Rect2f(EnclosingRegion.X, EnclosingRegion.Y, Region.W, EnclosingRegion.H);
      render::DrawOverlayQuadCanonicalSpace(CenteredRect(NewRegion), Color);
      NewPosition = imgui_bordered_window::position::LEFT;
    }else if (GlobalState->ImguiContext.MouseX > Right(EnclosingRegion) -  SnapPadding){
      v4 Color = imgui::GetColor(&GlobalState->ColorTable, "seal brown");
      Color.W =0.7;
      NewRegion = Rect2f(EnclosingRegion.X + EnclosingRegion.W - Region.W, EnclosingRegion.Y, Region.W, EnclosingRegion.H);
      render::DrawOverlayQuadCanonicalSpace(CenteredRect(NewRegion), Color);
      NewPosition = imgui_bordered_window::position::RIGHT;
    }else if (GlobalState->ImguiContext.MouseY > Top(EnclosingRegion) -  SnapPadding){
      v4 Color = imgui::GetColor(&GlobalState->ColorTable, "seal brown");
      Color.W =0.7;
      NewRegion = EnclosingRegion;
      render::DrawOverlayQuadCanonicalSpace(CenteredRect(NewRegion), Color);
      NewPosition = imgui_bordered_window::position::FULL_SCREEN;
    }
  }
  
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
      GlobalState->ImguiContext.ActiveID.id,
      BorderWindow->HeaderID.id,
      BorderWindow->HeaderID.idEdge ? "true" : "false");
  }
#endif
  //BorderWindow->Region = Region;
}


} // namespace imgui