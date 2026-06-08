#include "BattleShipGame.h"

#include <iostream>
using namespace std;

BattleShipGame::BattleShipGame()
{
}

BattleShipGame::~BattleShipGame()
{

}

void BattleShipGame::GameRun()
{
	GameReady();
	GamePlay();
}

void BattleShipGame::GameReady()
{
	// Set Ships
	map.GenerateShips();
}

void BattleShipGame::GamePlay()
{
	printf("Battle Ship game started! Sink all enemy ships within %d turns.\n", LeftTurn);

	// Game Running
	while (LeftTurn > 0 && AliveShipCount > 0)
	{
		AttackInput();
	}

	// Make Result of the Game
	DetermineGameResult();
}

void BattleShipGame::PrintState()
{
	//map.PrintOriginMap();
	map.PrintCurrentMap();
	printf("Turns left: %d\n", LeftTurn);
	printf("Enemy ships remaining: %d\n", AliveShipCount);
}

void BattleShipGame::AttackInput()
{
	int InX = 0, InY = 0;
	bool bIsAttackable = false;
	while (!bIsAttackable)
	{
		PrintState();
		printf("Enter attack coordinates (x y): ");
		cin >> InX >> InY;
		// warning: when get invalid coordinates
		if (InX < 0 || InX >= BS_MAP_SIZE || InY < 0 || InY >= BS_MAP_SIZE)
		{
			printf("Invalid coordinates.\n");
			continue;
		}

		// valid coordinates
		if (map.GetSectionState(InX, InY) == map.Empty || map.GetSectionState(InX, InY) == map.ShipExist)
		{
			bIsAttackable = true;
			--LeftTurn;
			AliveShipCount -= map.AttackSection(InX, InY);
		}
		else
		{
			printf("Already attacked coordinates.\n");
		}
	}
}

void BattleShipGame::DetermineGameResult()
{
	for (int i = 0; i < 5; i++)
	{
		printf(".\n");
	}

	if (LeftTurn >= 0 && AliveShipCount == 0)
	{
		PrintVictory();
	}
	else
	{
		PrintDefeat();
	}

	map.PrintOriginMap();
}

void BattleShipGame::PrintVictory()
{
	printf("Victory!!\n\n");
}

void BattleShipGame::PrintDefeat()
{
	printf("Defaet!!\n\n");
}
