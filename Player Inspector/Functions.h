#pragma once
#include "Includes.h"

static vector<string> availableNames = // using static so the vector isnt recreated every time return name is called, that would lead to dupes. EDIT: no longed in a function
{
	"John",
	"Max",
	"Steve",
	"Kate",
	"Ana",
	"Olivia",
	"Mo",
	"Noah",
	"Luca",
	"Jamaal",
};

int returnNumber(int min, int max)
{
	random_device rd;
	mt19937 gen(rd());
	uniform_int_distribution<> dis(min, max);

	return dis(gen);
}

string returnName()
{
	if (availableNames.empty())
	{
		return ""; // return "" so we can check if the name is empty, EDIT: not sure if this is needed since im just looping 10 times for everyone
	}

	const int number = returnNumber(0, availableNames.size() - 1); // vector starts from 0, when u call vector.size() it stars from 1, thats why im doing -1
	const string name = availableNames[number];            // cosnt as i will not reassign the name onece it has been assigned.

	availableNames.erase(availableNames.begin() + number); // removing the used name from the vector.

	return name; // returning the chosen name
}

void printMenu()
{
	clear();
	
	cout << "========== PLAYER INSPECTOR ==========" << endl;
	space();

	cout << "[1] Display all players" << endl;
	cout << "[2] Search for a player" << endl;
	cout << "[3] Compare two players" << endl;
	cout << "[4] Edit player health" << endl;
	cout << "[5] Display strongest player" << endl;
	cout << "[6] Exit" << endl;
	space();

	cout << "> ";
}

string printTeam(const Player& p)
{
	switch (p.getTeam())
	{
	case Team::Rebels:
		return "Rebels";

	case Team::Thunder:
		return "Thunder";

	default:
		return "Unknown";
	}
}

string getStatWinner(const Player* pPlayerA, const Player* pPlayerB, const auto statA, const auto statB, int& scoreA, int& scoreB)
{
	const string nameA = pPlayerA->getName();
	const string nameB = pPlayerB->getName();

	string winner = (statA == statB) ? "draw" : (statA > statB) ? nameA : nameB;

	if (statA > statB)
	{
		scoreA++;
	}
	else if (statB > statA)
	{
		scoreB++;
	}

	return winner;
 }

const char* getStatColor(const int variable, const int threshold, const char* color1, const char* color2)
{
	return ((variable >= threshold) ? color1 : color2);
}

void printStats(const Player* p)
{
	cout << "Name: " << p->getName() << endl;
	cout << "Health: " << getStatColor(p->getHealth(), 50, green, red) << p->getHealth() << reset << endl;
	cout << "Armor: " << getStatColor(p->getArmor(), 20, blue, grey) << p->getArmor() << reset << endl;
	cout << "Damage: " << p->getDamage() << endl;
	
	getKey();
}

void handleHealth(Player* p, const int& health)
{

	if (health > 100)
	{
		p->setHealth(100);
		return;
	}

	else if (health < 0)
	{
		p->setHealth(0);
		return;
	}

	p->setHealth(health);
}

int healthInput(const Player* player)
{

	int health = 0;

	while (true)
	{

		clear();

		cout << "What would you like to set " << player->getName() << "'s health to?" << endl;
		cout << "Health: ";
		cin >> health;

		if (input())
		{
			continue;
		}

		return health;
	}
}

void printHealthChange(const int& healthBefore, const int& health, const int& healthLoss)
{
	space();
	if (health > healthBefore)
	{
		cout << "[+] Successfully set Health to " << healthBefore << " -> " << health << " (" << green << "+" << healthLoss << reset << ")" << endl;
	}

	else if (healthBefore > health)
	{
		cout << "[+] Successfully set Health to " << healthBefore << " -> " << health << " (" << red << healthLoss << reset << ")" << endl;
	}

	else
	{
		cout << "[+] Health unchanged: " << health << endl;
	}

	getKey();
}

