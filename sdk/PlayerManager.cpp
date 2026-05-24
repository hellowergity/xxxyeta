#include "PlayerManager.hpp"

PlayerManager* PlayerManager::Instance()
{
  const auto gameAssembly = Game::Assembly();
  if (!gameAssembly) return nullptr;

  auto pointer = Game::Read(gameAssembly + PlayerManagerOffset);
  if (!pointer) return nullptr;
  
  pointer = Game::Read(pointer + 0x10);
  if (!pointer) return nullptr;
  
  pointer = Game::Read(pointer + 0x60);
  if (!pointer) return nullptr;
  
  pointer = Game::Read(pointer);
  if (!pointer) return nullptr;
  
  pointer = Game::Read(pointer + 0x50);
  if (!pointer) return nullptr;
  
  return Game::Read<PlayerManager*>(pointer + 0x650);
}

Game::Dictionary<void*, PlayerController*>* PlayerManager::PlayerByID() const
{
  const auto pointer = reinterpret_cast<std::uintptr_t>(this);
  return Game::Read<Game::Dictionary<void*, PlayerController*>*>(pointer + offsetof(PlayerManager, playerByID));
}

PlayerController* PlayerManager::Controller() const
{
  const auto pointer = reinterpret_cast<std::uintptr_t>(this);
  return Game::Read<PlayerController*>(pointer + offsetof(PlayerManager, controller));
}