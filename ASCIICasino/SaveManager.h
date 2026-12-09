#pragma once

#include <string>

#include "Player.h"

namespace SaveManager
{
	void savePlayerData(const std::string& filename, const Player& player);
	bool loadPlayerData(const std::string& filename, Player& player);
}
