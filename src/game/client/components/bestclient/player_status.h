/* Player status marker: draws a gear above players who have the settings menu open.

   Data source is the vanilla PLAYERFLAG_IN_MENU: every client writes its menu state
   into the input PlayerFlags, and the server copies it into the Character snapshot.
   So it works for all players (vanilla clients send it too), no special protocol needed.
   0.7 removed PLAYERFLAG_IN_MENU, so it only shows for 0.6 players. (Ported from ME2) */
#ifndef GAME_CLIENT_COMPONENTS_BESTCLIENT_PLAYER_STATUS_H
#define GAME_CLIENT_COMPONENTS_BESTCLIENT_PLAYER_STATUS_H

#include <game/client/component.h>

class CPlayerStatus : public CComponent
{
public:
	int Sizeof() const override { return sizeof(*this); }
	void OnRender() override;

	bool SettingsOpen(int ClientId) const;

private:
	void RenderGears();
};

#endif
