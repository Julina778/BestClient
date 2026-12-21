#include "player_status.h"

#include <engine/font_icons.h>
#include <engine/graphics.h>
#include <engine/shared/config.h>
#include <engine/textrender.h>

#include <generated/protocol.h>

#include <game/client/gameclient.h>

bool CPlayerStatus::SettingsOpen(int ClientId) const
{
	if(ClientId < 0 || ClientId >= MAX_CLIENTS)
		return false;
	const CGameClient::CSnapState::CCharacterInfo &Character = GameClient()->m_Snap.m_aCharacters[ClientId];
	if(!Character.m_Active)
		return false;
	return (Character.m_Cur.m_PlayerFlags & PLAYERFLAG_IN_MENU) != 0;
}

void CPlayerStatus::OnRender()
{
	if(!g_Config.m_ClShowSettingsGear)
		return;
	if(Client()->State() != IClient::STATE_ONLINE && Client()->State() != IClient::STATE_DEMOPLAYBACK)
		return;
	RenderGears();
}

void CPlayerStatus::RenderGears()
{
	// Our own menu/chat/console covers the view anyway
	if(GameClient()->m_Menus.IsActive() || GameClient()->m_Chat.IsActive() || GameClient()->m_GameConsole.IsActive())
		return;

	// World-space projection, restored afterwards
	const vec2 Center = GameClient()->m_Camera.m_Center;
	const CScreenRect WorldRect = Graphics()->MapScreenToWorld(Center.x, Center.y, 100.0f, 100.0f, 100.0f, 0, 0, Graphics()->ScreenAspect(), GameClient()->m_Camera.m_Zoom);
	const CScreenRect PrevRect = Graphics()->GetScreen();

	bool Any = false;
	for(int i = 0; i < MAX_CLIENTS; i++)
	{
		const CNetObj_PlayerInfo *pInfo = GameClient()->m_Snap.m_apPlayerInfos[i];
		if(!pInfo || pInfo->m_Local)
			continue;
		// Our own inactive tee (main or dummy) keeps the flags it last sent, so IN_MENU there is stale
		if(Client()->State() != IClient::STATE_DEMOPLAYBACK && (i == GameClient()->m_aLocalIds[0] || i == GameClient()->m_aLocalIds[1]))
			continue;
		if(!SettingsOpen(i))
			continue;
		const vec2 Pos = GameClient()->m_aClients[i].m_RenderPos + vec2(0.0f, -46.0f);
		// Only draw players on screen
		if(!WorldRect.Inside(Pos))
			continue;
		if(!Any)
		{
			Graphics()->MapScreen(WorldRect);
			Any = true;
		}
		// Translucent dark circle + gear, readable on any background
		Graphics()->TextureClear();
		Graphics()->QuadsBegin();
		Graphics()->SetColor(0.0f, 0.0f, 0.0f, 0.45f);
		Graphics()->DrawCircle(Pos.x, Pos.y, 13.0f, 24);
		Graphics()->QuadsEnd();

		const float Size = 20.0f;
		TextRender()->SetFontPreset(EFontPreset::ICON_FONT);
		const float Width = TextRender()->TextWidth(Size, FontIcon::GEAR, -1, -1.0f);
		TextRender()->TextColor(1.0f, 0.85f, 0.35f, 1.0f);
		TextRender()->Text(Pos.x - Width / 2.0f, Pos.y - Size / 2.0f, Size, FontIcon::GEAR, -1.0f);
		TextRender()->TextColor(1.0f, 1.0f, 1.0f, 1.0f);
		TextRender()->SetFontPreset(EFontPreset::DEFAULT_FONT);
	}
	if(Any)
		Graphics()->MapScreen(PrevRect);
}
