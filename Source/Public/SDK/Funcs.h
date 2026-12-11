#pragma once

#include <SDK/TypeInfo.h>
#include <SDK/SDK.h>

#include <Hook/Func.h>

namespace Kyber
{

TL_DECLARE_FUNC(0x1412716D0, void, ServerMapSequencer_LoadNextLevel, NextLevelInfo a1);
TL_DECLARE_FUNC(0x1402025A0, __int64, Settings_LookupObject, __int64 inst, __int64 typeInfo);

TL_DECLARE_FUNC(0x141DF1C20, void, LevelSetup_ctor, LevelSetup* levelSetup);
TL_DECLARE_FUNC(0x14086DAB0, void, LevelSetup_setInclusionOption, LevelSetup*, char* category, char* mode);
TL_DECLARE_FUNC(0x141DF2180, void, LevelSetup_setEqual, LevelSetup* m_setup, LevelSetup* setup_2);
TL_DECLARE_FUNC(0x140A5AC10, void, ServerLoadLevelMessage_post, LevelSetup* levelSetup, bool fadeOut, bool forceReloadResources);

TL_DECLARE_FUNC(0x140A920C0, void, ServerConnection_KickPlayer, __int64 inst, __int64 reason, const std::string& reasonText);
TL_DECLARE_FUNC(0x140AE01C0, __int64, ServerPeer_ConnectionForPlayer, __int64 inst, ServerPlayer* player);

TL_DECLARE_FUNC(0x140AC0290, ServerPlayer*, ServerPlayerManager_createPlayer, ServerPlayerManager* playerManager, uint64_t playerId, uint32_t localPlayerId, uint32_t connectionId, bool isSpectator);
TL_DECLARE_FUNC(0x140ABE090, void, ServerPlayerManager_addPlayer, ServerPlayerManager* playerManager, ServerPlayer* player, const char* nickname);
TL_DECLARE_FUNC(0x140AC12D0, void, ServerPlayerManager_deletePlayer, ServerPlayerManager* playerManager, ServerPlayer* player);

TL_DECLARE_FUNC(0x140A041E0, __int64, GameComponentEntity_externalSetWorldTransform, TypeObject* inst, const LinearTransform& transform, bool external);

} // namespace Kyber
