// Copyright Nuuby. All Rights Reserved

#include <SDK/SDK.h>
#include <SDK/TypeInfo.h>

#include <Base/Log.h>
#include <SDK/Funcs.h>

namespace Kyber
{
TL_DECLARE_FUNC(0x1444EEDD0, bool, ForceCard_IncreaseChargeCount, ForceCardSlot* slot, int numCharges)
TL_DECLARE_FUNC(0x144500E80, uint64_t, ForceCard_SyncChargeCount, void* a, int unk)
TL_DECLARE_FUNC(0x14444B100, void, OnlinePlayerExtent_SetPartner, void* inst, uint64_t id, bool unk)
TL_DECLARE_FUNC(0x145565500, __int64, ClientPersistenceExtentUpdatedMessage_ctor, void* msgArena);

PlayerExtentRegistration* ForceCardServerPlayerExtent::s_registration = reinterpret_cast<PlayerExtentRegistration*>(0x1427C3F38);
PlayerExtentRegistration* OnlineServerPlayerExtent::s_registration = reinterpret_cast<PlayerExtentRegistration*>(0x1427C3B48);
PlayerExtentRegistration* PersistenceServerPlayerExtent::s_registration = reinterpret_cast<PlayerExtentRegistration*>(0x1427C3C18);

PlayerExtentRegistration* PersistenceClientPlayerExtent::s_registration = reinterpret_cast<PlayerExtentRegistration*>(0x1427C3BE0);

void ForceCardServerPlayerExtent::IncreaseChargeCount(int numCharges)
{
    ForceCardSlot* slot = &m_slots[1];
    if (slot->m_asset && ForceCard_IncreaseChargeCount(slot, numCharges))
    {
        ForceCard_SyncChargeCount(reinterpret_cast<uint8_t*>(this) + 0x38, 1);
    }
}

void OnlineServerPlayerExtent::SetPartner(ServerPlayer* newPartner)
{
    if (newPartner == nullptr)
    {
        OnlinePlayerExtent_SetPartner(this, 0, 0);
        return;
    }
    
    if (m_currentPartner != 0)
    {

        if (ServerPlayer* currentPartner = ServerGameContext::Get()->GetPlayerManager()->GetPlayer(m_currentPartner))
        {
            currentPartner->GetOnlineServerPlayerExtent()->SetPartner(nullptr);
        }
    }

    OnlinePlayerExtent_SetPartner(this, newPartner->m_id, 0);
    OnlinePlayerExtent_SetPartner(newPartner->GetOnlineServerPlayerExtent(), GetPlayer()->m_id, 0);
}

void ClientPlayer::LogExtents()
{
    KYBER_LOG(LogLevel::Info, "----BEGIN CLIENT PLAYER EXTENT DEBUG----");
    PlayerExtentRegistration* reg = *(PlayerExtentRegistration**)0x142AEA880;
    while (reg)
    {
        if (reg->typeName != nullptr)
        {
            KYBER_LOG(LogLevel::Info, reg->typeName << " offset: " << std::hex << reg->offset);
            reg = reg->next;
        }
    }
    KYBER_LOG(LogLevel::Info, "----END CLIENT PLAYER EXTENT DEBUG----");
}


void ServerPlayer::LogExtents()
{
    KYBER_LOG(LogLevel::Info, "----BEGIN SERVER PLAYER EXTENT DEBUG----");
    PlayerExtentRegistration* reg = *(PlayerExtentRegistration**)0x142C24110;
    while (reg)
    {
        if (reg->typeName != nullptr)
        {
            KYBER_LOG(LogLevel::Info, reg->typeName << " offset: " << std::hex << reg->offset);
            reg = reg->next;
        }
    }
    KYBER_LOG(LogLevel::Info, "----END SERVER PLAYER EXTENT DEBUG----");
}

TypeObject* ServerPlayer::GetExtent(const char* name)
{
    PlayerExtentRegistration* reg = (PlayerExtentRegistration*)0x142AEA880;
    while (reg)
    {
        TypeObject* extent = (TypeObject*)((__int64)this + reg->offset);
        const char* typeName = reg->typeName;
        reg = reg->next;

        if (typeName && strcmp(name, typeName) == 0)
        {
            return extent;
        }
    }

    return nullptr;
}

bool ServerPlayer::IsAI()
{
    return *(reinterpret_cast<uint8_t*>(this) + 0x2BA8) != 0;
}

uint32_t ServerPlayer::GetTeam()
{
    return *reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(this) + 0x2BAC);
}

ServerCharacterEntity* ServerPlayer::GetCharacterEntity()
{
    return *reinterpret_cast<ServerCharacterEntity**>(reinterpret_cast<uintptr_t>(this) + 0x2C88);
}

ServerVehicleEntity* ServerPlayer::GetVehicleEntity()
{
    return reinterpret_cast<ServerVehicleEntity*>(GetVehicle());
}

bool ServerPlayer::Teleport(const LinearTransform& transform)
{
    if (IsInVehicle())
    {
        if (ServerVehicleEntity* vehicle = GetVehicleEntity())
        {
            vehicle->Teleport(transform);
        }
    }
    else if (ServerCharacterEntity* character = GetCharacterEntity())
    {
        character->Teleport(transform, 0);
    }
    else
    {
        return false;
    }

    return true;
}

void ServerVehicleEntity::Teleport(const LinearTransform& transform)
{
    GameComponentEntity_externalSetWorldTransform(this, transform, false);
}

const char* TypeInfo::getName() const
{ 
	return typeInfoData->name; 
}

TypeCodeEnum TypeInfo::getBasicType() const
{ 
	return TypeCodeEnum((typeInfoData->flags >> 5) & 31); 
}

ServerPlayer* ServerPlayerManager::GetPlayerOrSpectator(uint64_t id)
{
    ServerPlayer* player = GetPlayer(id);
    if (player != nullptr)
    {
        return player;
    }

    player = GetSpectator(id);
    if (player != nullptr)
    {
        return player;
    }

    return nullptr;
}

ServerPlayer* ServerPlayerManager::GetPlayerOrSpectator(const char* name)
{
    ServerPlayer* player = GetPlayer(name);
    if (player != nullptr)
    {
        return player;
    }

    player = GetSpectator(name);
    if (player != nullptr)
    {
        return player;
    }

    return nullptr;
}

ServerPlayer* ServerPlayerManager::GetPlayer(const char* name)
{
    for (const auto& player : m_players)
    {
        if (player->IsAI())
        {
            continue;
        }

        if (strcmp(player->m_name, name) != 0)
        {
            continue;
        }

        return player;
    }

    return nullptr;
}

ServerPlayer* ServerPlayerManager::GetSpectator(const char* name)
{
    for (const auto& player : m_spectators)
    {
        if (player->IsAI())
        {
            continue;
        }

        if (strcmp(player->m_name, name) != 0)
        {
            continue;
        }

        return player;
    }

    return nullptr;
}

ServerPlayer* ServerPlayerManager::GetPlayer(uint64_t id, bool includeAI)
{
    for (const auto& player : m_players)
    {
        if (!includeAI && player->IsAI())
        {
            continue;
        }

        if (player->m_id != id)
        {
            continue;
        }

        return player;
    }

    return nullptr;
}

ServerPlayer* ServerPlayerManager::GetSpectator(uint64_t id)
{
    for (const auto& player : m_spectators)
    {
        if (player->IsAI())
        {
            continue;
        }

        if (player->m_id != id)
        {
            continue;
        }

        return player;
    }

    return nullptr;
}

void* EntityBase::GetEntityBus() const
{
    //if (IsSpatial())
    //{
        //return reinterpret_cast<const SpatialEntity*>(this)->m_entityBus;
    //}

    return reinterpret_cast<const NativeEntity*>(this)->m_entityBus;
}

const GameObjectData* EntityBase::GetData() const
{
    //if (IsSpatial())
    //{
        //return reinterpret_cast<const SpatialEntity*>(this)->m_data;
    //}

    return reinterpret_cast<const NativeEntity*>(this)->m_data;
}

}