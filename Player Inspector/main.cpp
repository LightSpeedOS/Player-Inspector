#include "Struct.h"
#include "Functions.h"
#include "Player.h"

int main()
{
	vector<Player> players;
	setUpPlayer(players);

	while (true)
	{
		printMenu();
		int mainOption;
		cin >> mainOption;

		if (input())
		{
			continue;
		}

		switch (mainOption)
		{
		case DisplayOpt:
			displayAll(players);
			break;

		case SearchOpt:
			searchPlayers(players);
			break;

		case CompareOpt:
			comparePlayers(players);
			break;

		case EditOpt:

			break;

		case StrongestOpt:

			break;

		case Exit:
			return 0;

		}
	}
}
