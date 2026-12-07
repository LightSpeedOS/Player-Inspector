#pragma once
#include "Struct.h"
#include "Functions.h"
#include <vector>

Team assignTeam(const vector<Player>& players)
{
	int team0 = 0;
	int team1 = 0;

	for (const Player& p : players)
	{
		if (p.getTeam() == Team::Rebels)
		{
			team0++;
		}
		else
		{
			team1++;
		}
	}

	if (team0 > team1) return Team::Thunder;
	else if (team1 > team0) return Team::Rebels;
	else return static_cast<Team>(returnNumber(0, 1));
}


void setUpPlayer(vector<Player>& players)
{
	const size_t nameCount = availableNames.size();

	for (int i = 0; i < nameCount; i++) // i didnt hard code, just incase i add more names, so itll loop until its gone through every name
	{
		const string name = returnName();
		const int health = returnNumber(1, 100);
		const int armor = returnNumber(1, 50);
		const Team team = assignTeam(players);
		const int damage = returnNumber(1, 25);

		players.emplace_back(Player(name, health, armor, team, damage));
	}
}

void displayAll(const vector<Player>& players)
{
	clear();

	cout << left
		<< setw(20) << "Name"
		<< setw(10) << "Health"
		<< setw(10) << "Armor"
		<< setw(10) << "Team"
		<< setw(10) << "Damage"
		<< endl;

	cout << string(60, '-') << endl;

	for (const Player& p : players)
	{
		cout << left
			<< setw(20) << p.getName()
			<< ((p.getHealth() >= 50) ? green : red) << setw(10) << p.getHealth() << reset
			<< setw(10) << p.getArmor()
			<< setw(10) << printTeam(p)
			<< setw(10) << p.getDamage()
			<< endl;
	}

	getKey();
}

string nameSearch()
{
	clear();
	string name;

	cout << "Name: ";
	cin >> name;

	return name;
}

Player* findPlayer(vector<Player>& players, const string& name)
{
	for (Player& p : players)
	{
		if (p.getName() == name)
		{
			return &p;
		}
	}
	return nullptr;
}

void printPlayer(vector<Player>& players)
{
	clear();

	Player* found = findPlayer(players, nameSearch());

	if (found == nullptr)
	{
		cout << "[!] Failed to locate player" << endl;
		pause();
		return;
	}

	cout << "[+] Found -> " << found->getName() << endl;
	space();

	printStats(found);
}

void invalidCheck(Player& player1, Player*& player2, vector<Player>& players)
{
	int slot2 = 0;

	if (&player1 == player2 || player1.getTeam() == player2->getTeam())
	{
		do
		{
			slot2 = returnNumber(0, static_cast<int>(players.size() - 1));

			player2 = &players[slot2];

		} while (&player1 == player2 || player1.getTeam() == player2->getTeam());
	}
}

pair<const Player*, const Player*> selectPlayers(vector<Player>& players)
{
	const int slot1 = returnNumber(0, static_cast<int>(players.size() - 1));
	const int slot2 = returnNumber(0, static_cast<int>(players.size() - 1));

	Player* pPlayer2 = &players[slot2];

	invalidCheck(players[slot1], pPlayer2, players);

	 const Player* player1 = &players[slot1];
	 const Player* player2 = pPlayer2;

	return { player1, player2 };
}

void comparePlayers(vector<Player>& players)
{
	const auto pPlayer = selectPlayers(players);
	int scoreA = 0;
	int scoreB = 0;

	clear();

	cout << "================ PLAYER COMPARISON =================" << endl;
	space();

	cout << left
		<< setw(23) << pPlayer.first->getName()
		<< setw(6) << "VS"
		<< setw(23) << pPlayer.second->getName()
		<< endl;

	cout << setw(23) << printTeam(*pPlayer.first)
		<< setw(6) << ""
		<< setw(23) << printTeam(*pPlayer.second)
		<< endl;

	space();

	cout << string(52, '-') << endl;

	cout << setw(16) << "STAT"
		<< setw(12) << pPlayer.first->getName()
		<< setw(12) << pPlayer.second->getName()
		<< setw(12) << "Winner"
		<< endl;

	cout << string(52, '-') << endl;

	cout << setw(16) << "Health"
		<< setw(12) << pPlayer.first->getHealth()
		<< setw(12) << pPlayer.second->getHealth()
		<< setw(12) << getStatWinner(pPlayer.first, pPlayer.second, pPlayer.first->getHealth(), pPlayer.second->getHealth(), scoreA, scoreB)
		<< endl;

	cout << setw(16) << "Armor"
		<< setw(12) << pPlayer.first->getArmor()
		<< setw(12) << pPlayer.second->getArmor()
		<< setw(12) << getStatWinner(pPlayer.first, pPlayer.second, pPlayer.first->getArmor(), pPlayer.second->getArmor(), scoreA, scoreB)
		<< endl;

	cout << setw(16) << "Damage"
		<< setw(12) << pPlayer.first->getDamage()
		<< setw(12) << pPlayer.second->getDamage()
		<< setw(12) << getStatWinner(pPlayer.first, pPlayer.second, pPlayer.first->getDamage(), pPlayer.second->getDamage(), scoreA, scoreB)
		<< endl;

	cout << string(52, '-') << endl;

	cout << setw(16) << "Score"
		<< setw(12) << scoreA
		<< setw(12) << scoreB
		<< endl;

	space();

	cout << setw(16) << "OVERALL WINNER: "
		<< ((scoreA == scoreB) ? "Draw" : (scoreA > scoreB) ? pPlayer.first->getName() : pPlayer.second->getName())
		<< endl;

	cout << string(52, '=') << endl;

	space();
	getKey();
}

void editPlayer(vector<Player>& players)
{
	Player* player = findPlayer(players, nameSearch());

	clear();

	if (player == nullptr)
	{
		cout << "[!] Error, player not found" << endl;
		pause();
		return;
	}

	const int healthBefore = player->getHealth();

	int health = healthInput(player);

	handleHealth(player, health);

	health = player->getHealth();

	const int healthChange = health - healthBefore;

	printHealthChange(healthBefore, health, healthChange);
}

const Player* findStrongest(const vector<Player>& players)
{

	int maxDamage = INT_MIN;
	const Player* strongest = nullptr;

	for (const Player& p : players)
	{
		if (p.getDamage() > maxDamage)
		{
			maxDamage = p.getDamage();
			strongest = &p;
		}
	}
	return strongest;
}

void printStrongest(vector<Player>& players)
{
	clear();

	const Player* strongest = findStrongest(players);

	if (strongest == nullptr)
	{
		cout << "[!] No players found" << endl;
		getKey();
		return;
	}

	cout << "========== STRONGEST PLAYER ==========" << endl;
	space();

	cout << "Name:   " << strongest->getName() << endl;
	cout << "Team:   " << printTeam(*strongest) << endl;
	cout << "Health: " << strongest->getHealth() << endl;
	cout << "Armor:  " << strongest->getArmor() << endl;
	cout << "Damage: " << green << strongest->getDamage() << reset << endl;

	space();
	cout << "======================================" << endl;
	space();

	getKey();
}