#include "xyeta.hpp"

#include <format>
#include "utils/Protection.hpp"
#include "imgui/imgui_internal.h"

#include "sdk/PlayerManager.hpp"
#include "sdk/BoltInventoryService.hpp"

auto xyeta = new xxxyeta;

void xxxyeta::HackLoop()
{
  float best = FLT_MAX;
  Game::Vector3 target{};
  Game::Vector2 screenCenter(Game::ScreenWidth / 2.0f, Game::ScreenHeight / 2.0f);

  const auto draw = ImGui::GetBackgroundDrawList();

  if (aim.showFov) {
    const float w = aim.fovWidth / 2.0f;
    const float h = aim.fovHeight / 2.0f;

    draw->AddRect(
      {screenCenter.x - w, screenCenter.y - h},
      {screenCenter.x + w, screenCenter.y + h},
      ImColor(200, 0, 0, 200)
    );
  }

  const auto manager = PlayerManager::Instance();
  if (!manager) return;

  const auto players = manager->PlayerByID();
  if (!players) return;

  const auto count = players->Count();
  if (!count) return;

  const auto controller = manager->Controller();
  if (!controller) return;

  const auto camera = controller->Camera();
  if (!camera) return;

  for (int i = 0; i < count; i++) {
    const auto entry = players->GetEntryAt(i);
    if (!entry) continue;

    const auto player = entry->Value();
    if (!player) continue;

    if (!player->Valid()) continue;

    const auto enemy = player->Team() != controller->Team();
    if (!esp.friendly && !enemy) continue;

    const auto health = player->Health();
    if (!health) continue;

    auto position = player->Position();
    if (position.Zero()) continue;
  
    const auto foot = camera->WorldToScreen(position);
    if (camera->OutOfScreen(foot)) continue;

    position.y += 1.7f;
    const auto head = camera->WorldToScreen(position);

    const auto height = head.y - foot.y;
    auto width = height / 2.0f;

    auto color = esp.Color(enemy ? esp.enemyColor : esp.allyColor);
    const auto distance = position.Distance(controller->Position());
    
    [&]() -> void
    {
      if (!aim.enable || !enemy) return;
      if (aim.visibilityChecks && !player->Visible()) return;
      if (aim.aimRange > 0 && distance > aim.aimRange) return;

      if (aim.fovWidth && aim.fovHeight) {
        if (head.x > (screenCenter.x + aim.fovWidth)) return;
        if (head.x < (screenCenter.x - aim.fovWidth)) return;
        if (head.y > (screenCenter.y + aim.fovHeight)) return;
        if (head.y < (screenCenter.y - aim.fovHeight)) return;
      }

      float value = aim.targetSelection == 0 ? screenCenter.Distance(head) : distance;
      if (value > best) return; // angle or distance

      best = value;
      target = head;
      target.y -= height / 3.5f;
    }();

    [&]() -> void
    {
      const auto boxSize = width / 2.0f;

      if (esp.boundingBox) {
        draw->AddRect(
          {foot.x - boxSize, foot.y},
          {foot.x + boxSize, foot.y + height},
          ImColor(color)
        );
      }

      if (esp.snaplines) {
        ImVec2 start(screenCenter.x, 0.0f);
        ImVec2 end(foot.x, foot.y);

        if (enemy) {
          end.y += height;
        } else {
          start.y += Game::ScreenHeight;
        }

        draw->AddLine(start, end, ImColor(color));
      }

      if (esp.distance) {
        const auto text = std::format("{:.1f} M", distance);
        const auto textSize = ImGui::CalcTextSize(text.c_str()).x / 2.0f;
        
        const ImVec2 location(foot.x - textSize, foot.y + 1.5f);

        for (int x = -1; x <= 1; x++) {
          for (int y = -1; y <= 1; y++) {
            if (x && y) {
              draw->AddText(ImVec2(location.x + x, location.y + y), ImColor(0, 0, 0), text.c_str());
            }
          }
        }

        draw->AddText(location, color, text.c_str());
      }

      if (esp.healthBar) {
        color = ImColor(0, 255, 0);
        if (health <= 66) color = ImColor(255, 255, 0);
        if (health <= 33) color = ImColor(255, 0, 0);

        ImVec2 start(foot.x - boxSize, foot.y + height - 6.0f);
        ImVec2 end(foot.x + boxSize, foot.y + height - 1.0f);

        draw->AddRectFilled(
          start,
          end,
          ImColor(0, 0, 0)
        );

        start.y += 1.5f;
        end.y -= 1.5f;

        start.x = (end.x - 1.5f) - (width * (health / 100.0f));
        end.x += 1.5f;
        
        draw->AddRectFilled(
          start,
          end,
          color
        );
      }
    }();
  }
  
  if (aim.enable && !showMenu && !target.Zero()) {
    const bool shooting = GetAsyncKeyState(VK_LBUTTON) < 0;
    if (aim.shootingChecks && !shooting) return;

    auto x = static_cast<int>(target.x - screenCenter.x);
    auto y = static_cast<int>(target.y - screenCenter.y);

    if (const int smoothness = aim.smoothness / 10; smoothness) {
      x /= smoothness;
      y /= smoothness;
    }

    mouse_event(MOUSEEVENTF_MOVE, x, y, 0, 0);
  }
}

void xxxyeta::DrawGUI()
{
  static int selected = 0;
  const int count = 3;
  const float width = Game::ScreenWidth / count;
  const float height = 60.0f;

  auto drawList = ImGui::GetWindowDrawList();

  drawList->AddRectFilled(
    {0.0f, 0.0f},
    {Game::ScreenWidth, height},
    ImColor(0, 0, 0, 255)
  );

  drawList->AddLine(
    {0.0f, height},
    {Game::ScreenWidth, height},
    ImColor(200, 200, 200, 100),
    1.0
  );

  float spacing = selected * width;

  drawList->AddLine(
    {spacing, height},
    {spacing + width, height},
    ImColor(205, 0, 0),
    2.0f
  );

  auto addTab = [&](const char* name, int index) -> void
  {
    auto id = ImGui::GetID(name);
    
    const ImRect bb(
      {width * index, 0.0f}, 
      {width * (index + 1), height}
    );
    
    if (!ImGui::ItemAdd(bb, id)) return;
    
    bool hovered, held;
    bool pressed = ImGui::ButtonBehavior(bb, id, &hovered, &held);

    const auto textSize = ImGui::CalcTextSize(name);
    const float x = (width - textSize.x) / 2.0f;
    const float y = (height - textSize.y) / 2.0f;
  
    drawList->AddText(
      ImGui::GetFont(), 20,
      {bb.Min.x + x, bb.Min.y + y},
      selected == index ? ImColor(205, 0, 0) : ImColor(242, 242, 242),
      name
    );

    if (pressed) selected = index;
  };

  addTab("AIM", 0);
  addTab("VISUALS", 1);
  addTab("INVENTORY", 2);

  ImGui::Dummy({0, 55});
  ImGui::BeginChild("##MENU", ImGui::GetContentRegionAvail(), ImGuiChildFlags_AlwaysUseWindowPadding);
  switch (selected) {
    case 0: AimMenu(); break;
    case 1: VisualsMenu(); break;
    case 2: InventoryMenu(); break;
    default: break;
  }
  ImGui::EndChild();
}

void xxxyeta::AimMenu()
{
  static int fovWidth = 0;
  static int fovHeight = 0;

  ImGui::Switch("Aimbot", &aim.enable);
  ImGui::Text("Enable Auto Aiming.");
  ImGui::Separator();

  ImGui::Slider("Smoothness: %d", "Smoothness: Off", &aim.smoothness, 0, 100);
  ImGui::Text("Adjust the smoothness percentage.");
  ImGui::Separator();

  ImGui::Switch("Show FOV", &aim.showFov);
  ImGui::Slider("AimFov Width: %d%%", "AimFov Width: Off", &fovWidth, 0, 100);
  ImGui::Slider("AimFov Height: %d%%", "AimFov Height: Off", &fovHeight, 0, 100);
  ImGui::Text("Limit aimbot to work within FOV range on screen");
  ImGui::Separator();

  ImGui::Switch("Visibility Checks", &aim.visibilityChecks);
  ImGui::Text("Add visibility checks to the aimbot.");
  ImGui::Separator();

  ImGui::Switch("Shooting Checks", &aim.shootingChecks);
  ImGui::Text("Add shooting checks to the aimbot.");
  ImGui::Separator();

  ImGui::Slider("Aim Range: %d", "Aim Range: Off", &aim.aimRange, 0, 300);
  ImGui::Text("Limit aimbot within a range.");
  ImGui::Separator();

  static const char* items[] = {
    "Closest in angle",
    "Closest in distance"
  };

  ImGui::Combo("Target Selection", &aim.targetSelection, items, IM_ARRAYSIZE(items));
  ImGui::Text("Set target selection whether closest in distance or angle.");
  ImGui::Separator();

  aim.fovWidth = fovWidth * 10;
  aim.fovHeight = fovHeight * 10;
}

void xxxyeta::VisualsMenu()
{
  ImGui::Switch("Friendly ESP", &esp.friendly);
  ImGui::Text("Enable ESP functions for team mates as well.");
  ImGui::Separator();

  ImGui::Switch("Bounding Box", &esp.boundingBox);
  ImGui::Text("Display bounding boxes on players.");
  ImGui::Separator();

  ImGui::Switch("Snaplines", &esp.snaplines);
  ImGui::Text("Display lines to players.");
  ImGui::Separator();

  ImGui::Switch("Distance", &esp.distance);
  ImGui::Text("Display players distance.");
  ImGui::Separator();

  ImGui::Switch("Health Bar", &esp.healthBar);
  ImGui::Text("Display players health.");
  ImGui::Separator();

  static const char* items[] = {
    "White",
    "Black",
    "Red",
    "Yellow",
    "Green",
    "Cyan",
    "Blue",
    "Purple"
  };

  ImGui::Combo("Ally Color", &esp.allyColor, items, IM_ARRAYSIZE(items));
  ImGui::Combo("Enemy Color", &esp.enemyColor, items, IM_ARRAYSIZE(items));
  ImGui::Separator();
}

void xxxyeta::InventoryMenu()
{
  const auto service = BoltInventoryService::Instance();
  if (!service) return;

  const auto items = service->InventoryItems();
  if (!items) return;

  static const BoltInventoryItem* selectedItem = nullptr;
  static char sourceBuffer[256] = "";
  static char targetBuffer[256] = "";

  const float totalWidth = ImGui::GetContentRegionAvail().x;
  const float spacing = ImGui::GetStyle().ItemInnerSpacing.x;
  const float childWidth = (totalWidth - spacing) / 2.0f;
  const ImVec2 childSize(childWidth, ImGui::GetContentRegionAvail().y);

  if (ImGui::BeginChild("##LEFT", childSize, ImGuiChildFlags_Borders)) {
    ImGui::InputText("[ Search Skin ]##Source", sourceBuffer, sizeof(sourceBuffer));
      
    for (int i = 0; i < items->Count(); i++) {
      const auto entry = items->GetEntryAt(i);
      if (!entry) continue;

      const auto inventoryItem = entry->Value();
      if (!inventoryItem) continue;

      const auto id = inventoryItem->Id();
      if (!id) continue;
        
      std::string itemName = BoltInventoryService::InventoryName(id);
      if (strlen(sourceBuffer) > 0 && !strstr(itemName.c_str(), sourceBuffer)) continue;

      if (selectedItem == inventoryItem) {
        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.8f, 0.0f, 0.0f, 1.0f));
      }
  
      if (ImGui::Button(std::format("[{}] {}", i, itemName).c_str(), ImVec2(ImGui::GetContentRegionAvail().x, 0))) {
        selectedItem = inventoryItem;
      }

      if (selectedItem == inventoryItem) {
        ImGui::PopStyleColor(1);
      }
    }

    ImGui::EndChild();
  }
  
  ImGui::SameLine();

  if (ImGui::BeginChild("Target Skins", childSize, ImGuiChildFlags_Borders)) {
    ImGui::InputText("[ Search Skin ]##Target", targetBuffer, sizeof(targetBuffer));

    for (const auto& it : InventoryId) {
      const char* name = it.first;
      if (strlen(targetBuffer) > 0 && !strstr(name, targetBuffer)) continue;

      if (ImGui::Button(name, ImVec2(ImGui::GetContentRegionAvail().x, 0))) {
        if (selectedItem) {
          selectedItem->SetSkinId(it.second);
          selectedItem = nullptr;
        }

        sourceBuffer[0] = '\0';
        targetBuffer[0] = '\0';
      }
    }
  }
  
  ImGui::EndChild();
}

void xxxyeta::HackMain()
{
  ImGuiIO& io = ImGui::GetIO();
  Game::ScreenWidth  = io.DisplaySize.x;
  Game::ScreenHeight = io.DisplaySize.y;

  HackLoop();
  
  if (showMenu) {
    ImGui::SetNextWindowPos({0, 0}, ImGuiCond_Once);
    ImGui::SetNextWindowSize({Game::ScreenWidth, Game::ScreenHeight}, ImGuiCond_Once);
    ImGui::Begin(Protection::WindowName().c_str(), NULL, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove);
    DrawGUI();
    ImGui::End();
  }
}