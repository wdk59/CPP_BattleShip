#pragma once
#include "BattleShip_Common.h"

class Map
{
public :
	enum OceanState
	{
		Empty,
		ShipExist,
		AttackedEmpty,
		AttackedShip
	};

private :
	struct Ship
	{
		int X = 0;
		int Y = 0;
		int Size = 0;
		bool bIsHorizontal;

		int AttackedCount = 0;
	};
	Ship Ships[BS_DEFAULT_SHIP_COUNT];

	// Ocean State
	// (Even: Empty, Odd: Ship)
	OceanState Ocean[BS_MAP_SIZE][BS_MAP_SIZE];
	// Ship State
	Ship* pShips[BS_MAP_SIZE][BS_MAP_SIZE];


public :
	Map();
	~Map();

	void GenerateShips();
	void PrintOriginMap();
	void PrintCurrentMap();

	OceanState GetSectionState(int x, int y);

	// Return is ship sunk
	bool AttackSection(int x, int y);
};

