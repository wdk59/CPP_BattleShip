#include "Day0606_Map.h"

#include <iostream>
#include "BattleShip_Common.h"

Map::Map()
{
	// Init Ocean
	for (int i = 0; i < BS_MAP_SIZE; i++)
	{
		for (int j = 0; j < BS_MAP_SIZE; j++)
		{
			Ocean[j][i] = Empty;
			pShips[j][i] = nullptr;
		}
	}

	// Init Size and Direction of Ships
	for (int i = 0; i < BS_DEFAULT_SHIP_COUNT; ++i)
	{
		Ships[i].Size = i + 2;
		Ships[i].bIsHorizontal = rand() % 2;
	}
}

Map::~Map()
{
}

void Map::GenerateShips()
{
	int AvailableSizeX = BS_MAP_SIZE;
	int AvailableSizeY = BS_MAP_SIZE;

	for (int i = 0; i < BS_DEFAULT_SHIP_COUNT; ++i)
	{
		// Available Start Point: Max - Ships' Size
		AvailableSizeX = BS_MAP_SIZE;
		AvailableSizeY = BS_MAP_SIZE;
		if (Ships[i].bIsHorizontal)
		{
			AvailableSizeX -= (Ships[i].Size - 1);
		}
		else
		{
			AvailableSizeY -= (Ships[i].Size - 1);
		}

		// Set Ships' Start Point
		bool bIsPossible = false;	// Check the Ship can be set up
		while (!bIsPossible)
		{
			Ships[i].X = rand() % AvailableSizeX;
			Ships[i].Y = rand() % AvailableSizeY;

			if (Ships[i].bIsHorizontal)
			{
				for (int s = 0; s < Ships[i].Size; ++s)
				{
					// Not empty: Fail -> Set Again
					if (Ocean[Ships[i].Y][Ships[i].X + s] != Empty)
					{
						break;
					}
					// Empty until the End of the Ship: Success
					else if (s == Ships[i].Size - 1)
					{
						bIsPossible = true;
					}
				}
			}
			else
			{
				for (int s = 0; s < Ships[i].Size; ++s)
				{
					// Not empty: Fail -> Set Again
					if (Ocean[Ships[i].Y + s][Ships[i].X] != Empty)
					{
						break;
					}
					// Empty until the End of the Ship: Success
					else if (s == Ships[i].Size - 1)
					{
						bIsPossible = true;
					}
				}
			}
		}

		// Success: Set Ocean State
		// Direction: Horizontal
		if (Ships[i].bIsHorizontal)
		{
			for (int s = 0; s < Ships[i].Size; ++s)
			{
				Ocean[Ships[i].Y][Ships[i].X + s] = ShipExist;
				pShips[Ships[i].Y][Ships[i].X + s] = &Ships[i];
			}
		}
		// Direction: Vertical
		else
		{
			for (int s = 0; s < Ships[i].Size; ++s)
			{
				Ocean[Ships[i].Y + s][Ships[i].X] = ShipExist;
				pShips[Ships[i].Y + s][Ships[i].X] = &Ships[i];
			}
		}
	}
}

void Map::PrintOriginMap()
{
	printf("Enemy ship locations (original map):\n");
	printf("    0  1  2  3  4  5  6  7  8  9\n");
	for (int y = 0; y < BS_MAP_SIZE; ++y)
	{
		printf("%2d ", y);
		for (int x = 0; x < BS_MAP_SIZE; ++x)
		{
			if (Ocean[y][x] % 2 == Empty)
			{
				printf(" . ");
			}
			else
			{
				printf(" S ");
			}
		}
		printf("\n");
	}
}

void Map::PrintCurrentMap()
{
	printf("    0  1  2  3  4  5  6  7  8  9\n");
	for (int y = 0; y < BS_MAP_SIZE; ++y)
	{
		printf("%2d ", y);
		for (int x = 0; x < BS_MAP_SIZE; ++x)
		{
			// Attacked Empty
			if (Ocean[y][x] == AttackedEmpty)
			{
				printf(" O ");
			}
			// Attacked Ship
			else if (Ocean[y][x] == AttackedShip)
			{
				printf(" X ");
			}
			// Not Attacked
			else
			{
				printf(" . ");
			}
		}
		printf("\n");
	}
}

Map::OceanState Map::GetSectionState(int x, int y)
{
	return Ocean[y][x];
}

bool Map::AttackSection(int x, int y)
{
	bool bIsSunk = false;

	switch (Ocean[y][x])
	{
	case Empty :
		Ocean[y][x] = AttackedEmpty;

		printf("Miss...\n");
		break;

	case ShipExist:
		Ocean[y][x] = AttackedShip;
		pShips[y][x]->AttackedCount++;

		if (pShips[y][x]->AttackedCount == pShips[y][x]->Size)
		{
			bIsSunk = true;
			printf("Hit and Sunk!\n");
			printf("격침!\n");
		}
		else
		{
			printf("Hit!\n");
		}
		break;

	default:
		printf("ERROR: Map::AttackSection()!!\n");
		break;
	}

	return bIsSunk;
}
