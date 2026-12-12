#include "Menu.h"

Menu::Menu()
{
    elements.bIsShown = bShowMenu;
    elements.Menu = std::bind(&Menu::Draw, this);
    elements.Shroud = std::bind(&Menu::SHROUD, this);
    elements.Hud = std::bind(&Menu::HUD, this);
}

void Menu::Draw()
{
    if (!bShowMenu)
        return;

    MainMenu();

    if (bShowDemoWindow)
        ImGui::ShowDemoWindow();

    if (bShowStyleEditor)
        ImGui::ShowStyleEditor();
}

void Menu::MainMenu()
{
    auto MenuRect = GetImGuiMenuBounds();
    ImGui::SetNextWindowPos(MenuRect.Min);
    ImGui::SetNextWindowSize(MenuRect.GetSize());
    if (!ImGui::Begin("(DX11) ImGui External Base", &bShowMenu, 96))
    {
        ImGui::End();
        return;
    }            
    
    ImGui::Text("BASE MENU (PREVIEW)");
    ImGui::Text("BUILD VERSION: v1.2.0");

    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Spacing();

    ImGui::Checkbox("ESP", &g_Menu->bESP);

    ImGui::End();
}

void Menu::SHROUD()
{
    const ImRect& wndw = GetOverlayBounds();
    ImGui::SetNextWindowPos(wndw.Min);
    ImGui::SetNextWindowSize(wndw.GetSize());
    ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4());
    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.f);
    const ImGuiWindowFlags flags = ImGuiWindowFlags_NoTitleBar 
        | ImGuiWindowFlags_NoResize 
        | ImGuiWindowFlags_NoMove 
        | ImGuiWindowFlags_NoScrollbar 
        | ImGuiWindowFlags_NoSavedSettings 
        | ImGuiWindowFlags_NoInputs;

    if (!ImGui::Begin("##SHROUDWINDOW", nullptr, flags))
    {
        ImGui::PopStyleColor();
        ImGui::PopStyleVar();
        ImGui::End();
        return;
    }
    ImGui::PopStyleColor();
    ImGui::PopStyleVar();
    ImGui::End();
}

void Menu::HUD()
{
    const ImRect& wndw = GetOverlayBounds();
    ImGui::SetNextWindowPos(wndw.Min);
    ImGui::SetNextWindowSize(wndw.GetSize());
    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);
    ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.00f, 0.00f, 0.00f, 0.00f));
    ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(IM_COL32_RED));
    const ImGuiWindowFlags flags = ImGuiWindowFlags_NoTitleBar 
        | ImGuiWindowFlags_NoResize 
        | ImGuiWindowFlags_NoMove 
        | ImGuiWindowFlags_NoScrollbar 
        | ImGuiWindowFlags_NoSavedSettings 
        | ImGuiWindowFlags_NoInputs;

    if (!ImGui::Begin("##HUDWINDOW", nullptr, flags))
    {
        ImGui::PopStyleColor(2);
        ImGui::PopStyleVar();
        ImGui::End();
        return;
    }
    ImGui::PopStyleColor(2);
    ImGui::PopStyleVar();

    const auto szWndw = ImGui::GetWindowSize();
    const auto center = szWndw * .5f;
    const auto top_center = ImVec2({ szWndw.x * .5f, szWndw.y * 0.0f });
    GUI::DrawTextCentered(top_center, IM_COL32_WHITE, "https://github.com/NightFyre/DX11-ImGui-External-Base", szWndw.x * 0.007f);

    if (g_Menu->bESP)
        g_Menu->ESP();

    ImGui::End();
}

const DxWindow::SOverlay& Menu::GetOverlay() const { return elements; }

ImRect Menu::GetImGuiMenuBounds()
{
    const ImVec2& szClone = g_dxWindow->GetCloneWindowSize();   //  get the size of the cloned application window
    const ImVec2& halfClone = szClone * .5;                     //  half application window size

    //  Get Window Size
    ImVec2 szMenu(halfClone);           //  overlay imgui menu window size
    ImVec2 szMenuMax(800.f, 600.f);     //  max overlay imgui menu window size
    szMenu.x = std::min(szMenu.x, szMenuMax.x);
    szMenu.y = std::min(szMenu.y, szMenuMax.y);

    //  Get Window Position
    ImVec2 posMenu = halfClone - (szMenu * .5);   //  overlay imgui menu window position
    return ImRect(posMenu, posMenu + szMenu);
}

ImRect Menu::GetOverlayBounds()
{
    const ImVec2 size = g_dxWindow->GetCloneWindowSize();

    return ImRect(
        ImVec2(0.0f, 0.0f),
        size
    );
}

void Menu::SetVisible(bool visible)
{
    bShowMenu = visible;
    elements.bIsShown = visible;
}

void GUI::TextCentered(const char* pText)
{
    ImVec2 textSize = ImGui::CalcTextSize(pText);
    ImVec2 windowSize = ImGui::GetWindowSize();
    ImVec2 textPos = ImVec2((windowSize.x - textSize.x) * 0.5f, (windowSize.y - textSize.y) * 0.5f);
    ImGui::SetCursorPos(textPos);
    ImGui::Text("%s", pText);
}

//  @ATTN: max buffer is 256chars
void GUI::TextCenteredf(const char* pText, ...)
{
    va_list args;
    va_start(args, pText);
    char buffer[256];
    vsnprintf(buffer, sizeof(buffer), pText, args);
    va_end(args);

    TextCentered(buffer);
}

void GUI::DrawText_(ImVec2 pos, ImColor color, const char* pText, float fontSize)
{
    ImGui::GetWindowDrawList()->AddText(ImGui::GetFont(), fontSize, pos, color, pText, pText + strlen(pText), 800, 0);
}

//  @ATTN: max buffer is 256chars
void GUI::DrawTextf(ImVec2 pos, ImColor color, const char* pText, float fontSize, ...)
{
    va_list args;
    va_start(args, fontSize);
    char buffer[256];
    vsnprintf(buffer, sizeof(buffer), pText, args);
    va_end(args);

    DrawText_(pos, color, buffer, fontSize);
}

void GUI::DrawTextCentered(ImVec2 pos, ImColor color, const char* pText, float fontSize)
{
    float textSize = ImGui::CalcTextSize(pText).x;
    ImVec2 textPosition = ImVec2(pos.x - (textSize * 0.5f), pos.y);
    DrawText_(textPosition, color, pText, fontSize);
}

//  void GUI::DrawTextCentered(ImVec2 pos, ImColor color, const char* pText, float fontSize)
//  {
//      std::string txt(pText);
//  
//      ImVec2 textSize = ImGui::CalcTextSize(pText);
//  
//      const char* start = txt.c_str();
//      const char* end = start + txt.size();
//  
//      ImVec2 textPos(pos.x - (textSize.x * .5f), pos.y);
//      DrawText_(textPos, color, pText, fontSize);
//  }

//  @ATTN: max buffer is 256chars
void GUI::DrawTextCenteredf(ImVec2 pos, ImColor color, const char* pText, float fontSize, ...)
{
    va_list args;
    va_start(args, fontSize);
    char buffer[256];
    vsnprintf(buffer, sizeof(buffer), pText, args);
    va_end(args);

    DrawTextCentered(pos, color, pText, fontSize);
}

// debug implementation meant for proof of concept purposes
void ERMenu::ESP()
{
    ImVec2 WindowPos = g_dxWindow->GetCloneWindowPos();
    ImVec2 WindowSize = g_dxWindow->GetCloneWindowSize();
    ImVec2 AbsoluteCenter = { ((WindowSize.x / 2) + WindowPos.x), ((WindowSize.y / 2) + WindowPos.y) };
    ImDrawList* pDraw = ImGui::GetWindowDrawList();

    auto pLocalCharacter = ELDENRING::GetLocalPlayerIns(); // local character pointer
    if (!pLocalCharacter)
        return;

    __int64 first, last;
    int size;
    if (ELDENRING::GetCharacterArray(first, last, size))
    {
        for (int i = 0; i < size; i++)
        {
            __int64 character = g_Memory.Read<__int64>(first + i * sizeof(__int64));
            if (character == pLocalCharacter)
                continue; // skip local player

		    ELDENRING::structs::Vector3 position;
		    ELDENRING::classes::CSCharData char_data;
            if (!ELDENRING::GetCharacterInfo(character, char_data) 
                || !ELDENRING::GetCharacterPosition(character, position)
                || char_data.health.value <= 0)
                continue;

            ELDENRING::structs::Vector4 viewport;
	        ELDENRING::structs::Matrix4x4 viewProj;
	        if (!ELDENRING::GetViewProjectionMatrix(viewProj, viewport))
                continue; // skip if view projection matrix is not available

		    ELDENRING::structs::Vector2 screen;
		    if (!ELDENRING::WorldToScreen(position, viewProj, viewport, screen))
                continue; // skip if world to screen conversion fails

            pDraw->AddLine(ImGui::GetWindowSize() * .5, ImVec2(screen.x, screen.y), IM_COL32_WHITE, 1.0f);
        }
    }
}