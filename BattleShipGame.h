#pragma once

#include "BattleShip_Common.h"
#include "Day0606_Map.h"

class BattleShipGame
{
private :
	Map map;

	int LeftTurn = BS_MAX_TRY_COUNT;
	int AliveShipCount = BS_DEFAULT_SHIP_COUNT;

public :
	BattleShipGame();
	~BattleShipGame();

	void GameRun();
	void GameReady();
	void GamePlay();

	void PrintState();
	void AttackInput();


	void DetermineGameResult();
	void PrintVictory();
	void PrintDefeat();
};
