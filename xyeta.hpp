#pragma once

#include "imgui/imgui.h"

class xxxyeta
{
private:
  struct AIM
  {
    bool enable;
    int smoothness;
    bool showFov;
    int fovWidth;
    int fovHeight;
    bool visibilityChecks;
    bool shootingChecks;
    int aimRange;
    int targetSelection;
  };

  struct ESP
  {
    bool friendly;
    bool boundingBox;
    bool snaplines;
    bool distance;
    bool healthBar;
    int allyColor = 6;
    int enemyColor = 2;

    ImColor Color(int index)
    {
      switch (index)
      {
        case 0: return ImColor(255, 255, 255);
        case 1: return ImColor(0, 0, 0);
        case 2: return ImColor(255, 0, 0);
        case 3: return ImColor(255, 255, 0);
        case 4: return ImColor(0, 255, 0);
        case 5: return ImColor(0, 255, 255);
        case 6: return ImColor(0, 0, 255);
        case 7: return ImColor(255, 0, 255);
        default: return ImColor(0, 0, 0, 0);
      }
    }
  };

  AIM aim{};
  ESP esp{};

  void HackLoop();

  void DrawGUI();

  void AimMenu();
  
  void VisualsMenu();
  
  void InventoryMenu();

public:
  bool showMenu = true;

  void HackMain();
};

extern xxxyeta* xyeta;