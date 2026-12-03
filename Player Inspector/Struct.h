#pragma once
#include "Includes.h"

enum mainMenu
{
	DisplayOpt = 1,
	SearchOpt,
	CompareOpt,
	EditOpt,
	StrongestOpt,
	Exit
};

enum class Team
{
	Rebels,
	Thunder
};

class Player
{
private:
	string name;
	int health;
	int armor;
	Team team;
	int damage;

public:

	Player(const string& n, int h, int a, Team t, int d)
	{
		name = n;
		health = h;
		armor = a;
		team = t;
		damage = d;
	}

	string getName() const
	{
		return name;
	}

	int getHealth() const
	{
		return health;
	}

	int getArmor() const
	{
		return armor;
	}

	Team getTeam() const
	{
		return team;
	}

	int getDamage() const
	{
		return damage;
	}

	void setHealth(int h)
	{
		health -= h;
	}
};