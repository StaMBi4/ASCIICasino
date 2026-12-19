#include "Player.h"
#include "SaveManager.h"

#include "CoinFlip.h"

#include <iostream>
#include <random>
#include <thread>
#include <chrono>

using namespace std;

const string saveFile = "player_data.txt";

void playCoinFlip(Player& player)
{
	random_device rd;
	mt19937 gen(rd());
	uniform_int_distribution<int> stepDist(1, 2);

	int choicer = 0;
	while (choicer != 4)
	{
		system("cls");
		cout << "Орёл или решка" << endl;
		cout << "1. Начать игру\n2. Правила\n3. Статистика\n4. Выход" << endl;

		cin >> choicer;

		switch (choicer)
		{
			case 1:
			{
				// Начать игру
				system("cls");
				cout << "Выберите сторону монетки(1 - орёл, 2 - решка) + ставку: " << endl;

				int choicerCoin = 0, bet = 0;
				cin >> choicerCoin >> bet;

				if (choicerCoin < 1 || choicerCoin > 2 || bet > player.balance || bet <= 0)
				{
					cout << "Неверный выбор!" << endl;
					system("pause");
					break;
				}

				player.balance -= bet;
				player.gamesPlayed++;
				cout << "Сторона и ставка приняты!" << endl;
				system("pause");
				system("cls");

				cout << "Сторона монеты: ";
				this_thread::sleep_for(chrono::milliseconds(3000));
				int win = stepDist(gen);
				if (win == 1) cout << "Орёл" << endl;
				else cout << "Решка" << endl;
				
				if (choicerCoin == win)
				{
					cout << "Поздравляем! Вы выиграли!" << endl;
					player.balance += bet * 2;
				}
				else
				{
					cout << "Вы проиграли." << endl;
				}

				SaveManager::savePlayerData(saveFile, player);
				system("pause");
				break;
			}
			case 2:
				// Правила
				system("cls");
				cout << "Правила игры в орёл или решка:\n";
				cout << "1. Выберите сторону монеты и сделайте ставку.\n";
				cout << "2. Сторона выпадет случайным образом.\n";
				cout << "3. Выйграете, если угадаете!.\n";
				system("pause");
				break;
			case 3:
				// Статистика
				system("cls");
				cout << "Имя игрока: " << player.name << endl;
				cout << "Баланс: " << player.balance << endl;
				cout << "Всего сыграно игр: " << player.gamesPlayed << endl;
				system("pause");
				break;
			case 4:
				// Выход
				system("cls");
				cout << "Выход из игры в орёл или решка." << endl;
				system("pause");
				break;
			}
	}

	SaveManager::savePlayerData(saveFile, player);
	return;
}