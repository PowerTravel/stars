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


void UpdateLeftBorder(imgui_bordered_window* BorderWindow, imgui_button_color& BorderColor, rect2f* Region) {
  rect2f LeftBorder  = Rect2f(Region->X - BorderWindow->CornerSize.X, Region->Y, BorderWindow->CornerSize.X, Region->H);
  if(ImguiPlainButton(&GlobalState->ImguiContext, BorderWindow->LeftID, LeftBorder, BorderColor))
  {
    if(GlobalState->ImguiContext.ActiveID.idEdge)
    {
      BorderWindow->LeftDiff = GlobalState->ImguiContext.MouseX - LeftBorder.X;
    }
    r32 OldX = Region->X + Region->W;
    Region->X = GlobalState->ImguiContext.MouseX + (LeftBorder.W - BorderWindow->LeftDiff);
    Region->W = OldX - Region->X;
  }  
}
  
void UpdateRightBorder(imgui_bordered_window* BorderWindow, imgui_button_color& BorderColor, rect2f* Region) {
  rect2f RightBorder = Rect2f(Region->X + Region->W, Region->Y, BorderWindow->CornerSize.X, Region->H);
  if(ImguiPlainButton(&GlobalState->ImguiContext, BorderWindow->RightID, RightBorder, BorderColor))
  {
    if(GlobalState->ImguiContext.ActiveID.idEdge)
    {
      BorderWindow->RightDiff = GlobalState->ImguiContext.MouseX - RightBorder.X;
    }
    Region->W = GlobalState->ImguiContext.MouseX - Region->X - BorderWindow->RightDiff;
  }
}

void UpdateTopBorder(imgui_bordered_window* BorderWindow, imgui_button_color& BorderColor, rect2f* Region) {
  rect2f TopBorder   = Rect2f(Region->X, Region->Y + Region->H, Region->W, BorderWindow->CornerSize.Y);
  if(ImguiPlainButton(&GlobalState->ImguiContext, BorderWindow->TopID, TopBorder, BorderColor))
  {
    if(GlobalState->ImguiContext.ActiveID.idEdge)
    {
      BorderWindow->TopDiff = GlobalState->ImguiContext.MouseY - TopBorder.Y;
    }
    Region->H = GlobalState->ImguiContext.MouseY - Region->Y - BorderWindow->TopDiff;
  }
}

void UpdateBotBorder(imgui_bordered_window* BorderWindow, imgui_button_color& BorderColor, rect2f* Region) {
  rect2f BotBorder   = Rect2f(Region->X, Region->Y - BorderWindow->CornerSize.Y, Region->W, BorderWindow->CornerSize.Y);
  if(ImguiPlainButton(&GlobalState->ImguiContext, BorderWindow->BotID, BotBorder, BorderColor))
  {
    if(GlobalState->ImguiContext.ActiveID.idEdge)
    {
      BorderWindow->BotDiff = GlobalState->ImguiContext.MouseY - BotBorder.Y;
    }
    r32 OldY = Region->Y + Region->H;
    Region->Y = GlobalState->ImguiContext.MouseY + (BotBorder.H - BorderWindow->BotDiff);
    Region->H = OldY - Region->Y;
  }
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
  if(ImguiPlainButton(&GlobalState->ImguiContext, BorderWindow->TopRightID, TopRightCorner, BorderColor))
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


void DoImguiBorderWindow(imgui_bordered_window* BorderWindow, rect2f EnclosingRegion, const char Header[])
{
  rect2f Region  = BorderWindow->Region;

  imgui_button_color BorderColor = {};
  BorderColor.InactiveColor = imgui::GetColor(&GlobalState->ColorTable, "taupe");
  BorderColor.ActiveAndHotColor = imgui::GetColor(&GlobalState->ColorTable, "sandy taupe");
  BorderColor.ActiveColor = V4(0.098039, 0.349020, 0.019608, 1.000000);
  BorderColor.HotColor =  imgui::GetColor(&GlobalState->ColorTable, "golden brown");
  
  rect2f HeaderBarRect = Rect2f(Region.X, Region.Y + Region.H - BorderWindow->HeaderSize, Region.W, BorderWindow->HeaderSize);

  UpdateLeftBorder(BorderWindow, BorderColor, &Region);
  UpdateRightBorder(BorderWindow, BorderColor, &Region);
  UpdateTopBorder(BorderWindow, BorderColor, &Region);
  UpdateBotBorder(BorderWindow, BorderColor, &Region);

  UpdateBotLeftCorner(BorderWindow, BorderColor, &Region);
  UpdateBotRightCorner(BorderWindow, BorderColor, &Region);
  UpdateTopLeftCorner(BorderWindow, BorderColor, &Region);
  UpdateTopRightCorner(BorderWindow, BorderColor, &Region);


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
  
#if 1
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
  BorderWindow->Region = Region;
}


} // namespace imgui