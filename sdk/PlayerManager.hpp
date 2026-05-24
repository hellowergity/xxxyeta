#pragma once

#include "PlayerController.hpp"

class PlayerController;

#define PlayerManagerOffset 0x41857C0

class PlayerManager
{
private:
  Game::Il2CppObject parent;
  void* IKMNODJGOOB; // GELEAFJFFGO
  int LILLAPGFNBF;
  void* playerByID; // readonly Dictionary<int, PlayerController>
  void* BBPOGAIMKDE; // readonly HashSet<PlayerController>
  void* IEINNCLBAGO; // readonly Dictionary<string, Material>
  void* EEGNDJNCBAI; // readonly HashSet<KMFMHFINHNF>
  void* KMLPKAKEJCJ; // PlayerManager.GMAANEIKCMP
  void* DKCKCBLLFAO; // PlayerManager.GMAANEIKCMP
  void* MLIIOMLDBFG; // Action<PlayerController, HOLPFNBFOJI>
  void* OGIJAHAOFLF; // readonly List<Type>
  bool HMKCHFNEDPH;
  void* JJCDKLHPIKB; // PlayerController
  void* controller; // PlayerController
  void* Pools; // Dictionary<string, DIBDCKLFAKL>

public:
  static std::uintptr_t Offset();

  static PlayerManager* Instance();

  Game::Dictionary<void*, PlayerController*>* PlayerByID() const;

  PlayerController* Controller() const;
};