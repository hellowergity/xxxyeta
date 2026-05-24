#pragma once

#include "Game.hpp"

struct PlayerMainCamera
{
  Game::UnityObject parent[2];
  Game::Camera* camera;
};

struct PhotonPlayer
{
  Game::UnityObject parent;
  int actorID;
  void* nameField; // string
  void* userId; // string
  bool isLocal;
  bool isInactive;
  Game::Dictionary<Game::String*, void*>* customProperties;
};

struct ObjectOccludee
{
  Game::UnityObject parent[3];
  void* transform;
  bool visible;
};

class PlayerController
{
private:
  Game::Il2CppObject il2cppObject;
  Game::UnityObject unityObject;
  void* mainCameraHolder; // Transform
  void* fpsCameraHolder; // GameObject
  void* characterBiped; // BipedMap
  void* armsBiped; // BipedMap
  void* fpsDirective; // GameObject
  void* pluggableOverrider; // PluggableOverrideController
  void* HFHBFHEAAGCFHBG; // PlayerCharacterView
  bool IBDNKFLDKLG;
  uint8_t team;
  float HEIFAECOANN;
  void* aimController;
  void* weaponryController;
  void* mecanimController;
  void* movementController;
  void* armsAnimationController;
  void* playerHitController;
  ObjectOccludee* playerOcclusionController;
  void* networkController;
  void* armsLodGroup;
  void* NJMCEPNOOID; // BipedMap
  bool isCharacterVisible;
  bool DGMGILDDHBG;
  float NCGOJEDJNFB;
  void* playerSoundController;
  PlayerMainCamera* playerMainCamera;
  void* playerFPSCamera;
  void* playerMarkerTrigger;
  void* transform;
  void* BBPOGAIMKDE; // Controller[]
  void* JDGFEGKAIMD; // Dictionary<Type, Controller>
  void* characterController;
  void* skinnedMeshLodGroup;
  void* characterLodGroup;
  bool DNPHDCNONCA;
  bool MHOCFGLKGJO;
  int viewMode; // HCJIBDPMKMN
  void* MDLHPABBIPM; // Nullable<int>
  void* MABEFNMGFFI; // Nullable<bool>
  void* FODJMINAOGK; // PhotonView
  int JOLCFINKOAK;
  int KDLNJJKAKBH;
  PhotonPlayer* player; // PhotonPlayer

public:
  bool Valid() const;

  uint8_t Team() const;

  int Health() const;

  bool Visible() const;

  Game::Camera* Camera() const;

  Game::Vector3 Position() const;
};