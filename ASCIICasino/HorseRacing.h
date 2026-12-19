#pragma once
#include "Player.h"

struct Horse
{
	std::string name;
	int position = 0;
};

void playHorseRacing(Player& player);