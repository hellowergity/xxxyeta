#include "BoltInventoryService.hpp"

#include <chrono>
#include <format>

BoltInventoryService* BoltInventoryService::Instance()
{
  const auto gameAssembly = Game::Assembly();
  if (!gameAssembly) return nullptr;

  auto pointer = Game::Read(gameAssembly + BoltInventoryServiceOffset);
  if (!pointer) return nullptr;

  pointer = Game::Read(pointer + 0x80);
  if (!pointer) return nullptr;

  pointer = Game::Read(pointer + 0xA50);
  if (!pointer) return nullptr;

  pointer = Game::Read(pointer + 0xB0);
  if (!pointer) return nullptr;

  return Game::Read<BoltInventoryService*>(pointer + 0x90);
}

const char* BoltInventoryService::InventoryName(int itemId)
{
  for (const auto& it : InventoryId) {
    if (it.second == itemId) return it.first;
  }

  return "";
}

Game::Dictionary<int, BoltInventoryItem*>* BoltInventoryService::InventoryItems() const
{
  const auto pointer = reinterpret_cast<std::uintptr_t>(this);
  
  const auto offset = pointer + offsetof(BoltInventoryService, inventoryItems);
  return Game::Read<Game::Dictionary<int, BoltInventoryItem*>*>(offset);
}

int BoltInventoryItem::Id() const
{
  const auto pointer = reinterpret_cast<std::uintptr_t>(this);
  return Game::Read<int>(pointer + offsetof(BoltInventoryItem, id));
}

void BoltInventoryItem::SetSkinId(int id) const
{
  const auto pointer = reinterpret_cast<std::uintptr_t>(this);
  Game::Write<int>(pointer + offsetof(BoltInventoryItem, id), id);
}