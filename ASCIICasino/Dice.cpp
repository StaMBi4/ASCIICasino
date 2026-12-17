#include "Player.h"
#include "SaveManager.h"

#include "Dice.h"

#include <iostream>
#include <random>
#include <thread>
#include <chrono>

using namespace std;

const string saveFile = "player_data.txt";

void playDice(Player& player)
{
	random_device rd;
	mt19937 gen(rd());
	uniform_int_distribution<int> stepDist(1, 6);

	int choicer = 0;
	while (choicer != 4)
	{
		system("cls");
		cout << "[Кости]" << endl;
		cout << "1. Начать игру\n2. Правила\n3. Статистика\n4. Выход" << endl;

		cin >> choicer;

		switch (choicer)
		{
			case 1:
			{
				// Начать игру
				system("cls");
				cout << "Выбери цвет кости(1 - красный, 2 - синий) + ставку: " << endl;

				int choicerDice = 0, bet = 0;
				cin >> choicerDice >> bet;

				if (choicerDice < 1 || choicerDice > 2 || bet > player.balance || bet <= 0)
				{
					cout << "Неверный выбор!" << endl;
					system("pause");
					break;
				}

				player.balance -= bet;
				player.gamesPlayed++;
				cout << "Цвет кости и ставка приняты!" << endl;
				system("pause");
				system("cls");


				int firstDice = stepDist(gen);
				int secondDice = stepDist(gen);
				cout << "Красный кубик : ";
				this_thread::sleep_for(chrono::milliseconds(3000));
				cout << firstDice << endl;
				
				cout << "Синий кубик: ";
				this_thread::sleep_for(chrono::milliseconds(3000));
				cout << secondDice << endl;

				if (firstDice > secondDice)
				{
					if (choicerDice == 1)
					{
						cout << "Ты победил" << endl;
						player.balance += bet * 2;
					}
					else
					{
						cout << "Ты проиграл" << endl;
					}
				}
				else if (firstDice < secondDice)
				{
					if (choicerDice == 2)
					{
						cout << "Ты победил" << endl;
						player.balance += bet * 2;
					}
					else
					{
						cout << "Ты проиграл" << endl;
					}
				}
				else
				{
					cout << "Ничья!" << endl;
					player.balance += bet;
				}
				SaveManager::savePlayerData(saveFile, player);
				system("pause");
				break;
			}
			case 2:
				// Правила
				system("cls");
				cout << "Правила игры в кости:\n";
				cout << "1. Выберите цвет кости и сделайте ставку.\n";
				cout << "2. Кости бросаются случайным образом.\n";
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
				cout << "Выход из игры в кости." << endl;
				system("pause");
				break;
			}
	}

	SaveManager::savePlayerData(saveFile, player);
	return;
}