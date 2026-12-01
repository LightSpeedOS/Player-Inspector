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

void searchPlayers(vector<Player>& players)
{
	clear();

	cout << "Enter Name: ";
	string name;
	cin >> name;

	if (name.empty())
	{
		clear();
		cout << "[!] Error, Field cannot be empty" << endl;
		pause();
		return;
	}

	Player* found = nullptr;

	for (Player& p : players)
	{
		if (p.getName() == name)
		{
			found = &p;
		}
	}

	if (found == nullptr)
	{
		space();
		cout << "Debug: None" << endl;
		getKey();
		return;
	}

	cout << "Found: " << found->getName() << " | Health: " << found->getHealth() << endl;
	found = nullptr;
	getKey();
}

void comparePlayers(vector<Player>& players)
{
	int slot1 = returnNumber(0, static_cast<int>(players.size() - 1));
	int slot2 = returnNumber(0, static_cast<int>(players.size() - 1));

	if (slot1 == slot2)
	{
		do
		{

			slot2 = returnNumber(0, static_cast<int>(players.size() - 1));

		} while (slot1 == slot2);
	}
}