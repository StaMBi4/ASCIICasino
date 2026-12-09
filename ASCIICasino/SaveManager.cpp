#include <iostream>
#include <fstream>

#include "Player.h"
#include "SaveManager.h"

using namespace std;

namespace SaveManager
{
	void savePlayerData(const std::string& filename, const Player& player)
	{
		// Открываем файл для записи
		ofstream file(filename);
		if (!file.is_open())
		{
			cerr << "Не удалось открыть файл для записи: " << filename << endl;
			return;
		}
		// Записываем данные игрока в файл
		file << player.name << endl;
		file << player.balance << endl;
		file << player.gamesPlayed << endl;
		// Закрываем файл
		file.close();
	}
	bool loadPlayerData(const std::string& filename, Player& player)
	{
		// Открываем файл для чтения
		ifstream file(filename);
		if (!file.is_open())
		{
			cerr << "Не удалось открыть файл для чтения: " << filename << endl;
			return false;
		}
		// Читаем данные игрока из файла
		getline(file, player.name);
		file >> player.balance;
		file >> player.gamesPlayed;
		// Закрываем файл
		file.close();

		return !player.name.empty();
	}
}