/* Spectator selector: friends shown as their own group first (ported from ME2, based on QmClient).
   Stable partition: friends keep their relative order at the front, everyone else follows in order.
   No allocation, two linear scans; safe to call every frame. */
#ifndef GAME_CLIENT_COMPONENTS_BESTCLIENT_SPECTATOR_FRIENDS_H
#define GAME_CLIENT_COMPONENTS_BESTCLIENT_SPECTATOR_FRIENDS_H

#include <algorithm>

namespace bc_spectator_friends
{
	inline int BuildFriendFirstOrder(const bool *pIsFriend, int Count, int *pOrder, bool Enabled = true)
	{
		if(Count <= 0)
			return 0;
		if(!Enabled)
		{
			for(int Index = 0; Index < Count; ++Index)
				pOrder[Index] = Index;
			return 0;
		}

		int Friends = 0;
		for(int Index = 0; Index < Count; ++Index)
		{
			if(pIsFriend[Index])
				pOrder[Friends++] = Index;
		}

		int Write = Friends;
		for(int Index = 0; Index < Count; ++Index)
		{
			if(!pIsFriend[Index])
				pOrder[Write++] = Index;
		}

		return Friends;
	}

	inline float SplitColumnHeight(int PlayerCount, int FriendCount, int PlayersPerColumn, float RowHeight, float TitleHeight)
	{
		if(PlayerCount <= 0 || PlayersPerColumn <= 0)
			return 0.0f;
		const int Friends = std::clamp(FriendCount, 0, PlayerCount);
		const int Others = PlayerCount - Friends;
		float Height = 0.0f;
		if(Friends > 0)
			Height = std::max(Height, TitleHeight + std::min(PlayersPerColumn, Friends) * RowHeight);
		if(Others > 0)
			Height = std::max(Height, (Friends > 0 ? TitleHeight : 0.0f) + std::min(PlayersPerColumn, Others) * RowHeight);
		return Height;
	}

	inline float BaseMaxColumnHeight(int PlayerCount, int PlayersPerColumn, float RowHeight)
	{
		if(PlayerCount <= 0 || PlayersPerColumn <= 0)
			return 0.0f;

		float Height = 0.0f;
		for(int First = 0; First < PlayerCount; First += PlayersPerColumn)
			Height = std::max(Height, std::min(PlayersPerColumn, PlayerCount - First) * (float)RowHeight);
		return Height;
	}
}

#endif
