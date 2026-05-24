#include "PlayerController.hpp"

bool PlayerController::Valid() const
{
  const auto pointer = reinterpret_cast<std::uintptr_t>(this);
  return Game::Read<bool>(pointer + offsetof(PlayerController, isCharacterVisible));
}

uint8_t PlayerController::Team() const
{
  const auto pointer = reinterpret_cast<std::uintptr_t>(this);
  return Game::Read<uint8_t>(pointer + offsetof(PlayerController, team));
}

int PlayerController::Health() const
{
  const auto pointer = reinterpret_cast<std::uintptr_t>(this);
  const auto photonPlayer = Game::Read(pointer + offsetof(PlayerController, player));
  if (!photonPlayer) return 0;

  const auto offset = photonPlayer + offsetof(PhotonPlayer, customProperties);
  const auto customProperties = Game::Read<Game::Dictionary<Game::String*, void*>*>(offset);
  if (!customProperties) return 0;

  for (int i = 0; i < customProperties->Count(); i++) {
    const auto entry = customProperties->GetEntryAt(i);
    if (!entry) continue;

    const auto key = entry->Key();
    if (!key) continue;

    if (key->Get() != "health") continue;
    
    const auto value = reinterpret_cast<Game::Dictionary<void*, int>::Entry*>(entry->Value());
    if (!value) return 0;

    return value->Value();
  }

  return 0;
}

bool PlayerController::Visible() const
{
  const auto pointer = reinterpret_cast<std::uintptr_t>(this);
  const auto occlusionController = Game::Read(pointer + offsetof(PlayerController, playerOcclusionController));
  if (!occlusionController) return false;

  return Game::Read<bool>(occlusionController + offsetof(ObjectOccludee, visible));
}

Game::Camera* PlayerController::Camera() const
{
  const auto pointer = reinterpret_cast<std::uintptr_t>(this);
  const auto camera = Game::Read(pointer + offsetof(PlayerController, playerMainCamera));
  if (!camera) return 0;

  return Game::Read<Game::Camera*>(camera + offsetof(PlayerMainCamera, camera));
}

Game::Vector3 PlayerController::Position() const
{
  const auto pointer = reinterpret_cast<std::uintptr_t>(this);
  const auto transform = Game::Read<Game::Transform*>(pointer + offsetof(PlayerController, transform));
  if (!transform) return {};

  return transform->Position();
}