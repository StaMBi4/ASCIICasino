#include "Player.h"
#include "SaveManager.h"

#include "HorseRacing.h"

#include <iostream>
#include <algorithm>
#include <random>
#include <vector>
#include <thread>
#include <chrono>

using namespace std;

const string saveFile = "player_data.txt";

const int FINISH = 50;

void playHorseRacing(Player& player)
{
	random_device rd;
	mt19937 gen(rd());
	uniform_int_distribution<int> stepDist(1, 4);

	Horse horse1{ "Horse1" };
	Horse horse2{ "Horse2" };
	Horse horse3{ "Horse3" };
	Horse horse4{ "Horse4" };

	int choicer = 0;
	while (choicer != 4)
	{
		system("cls");
		cout << "[Скачки]" << endl;
		cout << "1. Начать игру\n2. Правила\n3. Статистика\n4. Выход" << endl;

		cin >> choicer;

		switch (choicer)
		{
		case 1:
		{
			// Начать игру
			system("cls");
			cout << "Выберите лошадь (1-4) + ставку: " << endl;

			int choicerHorse = 0, bet = 0;
			cin >> choicerHorse >> bet;

			if (choicerHorse < 1 || choicerHorse > 4 || bet > player.balance || bet <= 0)
			{
				cout << "Неверный выбор!" << endl;
				system("pause");
				break;
			}

			player.balance -= bet;
			player.gamesPlayed++;
			cout << "Лошадь и ставка приняты!" << endl;
			system("pause");
			system("cls");

			cout << "\033[?25l";

			while (true)
			{
				for (int i = 1; i <= FINISH; i++)
				{
					if (horse1.position >= i) cout << "\033[31m𓃗\033[0m "; // Красный цвет для лошади 1
					else cout << "O ";
				}
				cout << endl;
				for (int i = 1; i <= FINISH; i++)
				{
					if (horse2.position >= i) cout << "\033[32m𓃗\033[0m "; // Зеленый цвет для лошади 2
					else cout << "O ";
				}
				cout << endl;
				for (int i = 1; i <= FINISH; i++)
				{
					if (horse3.position >= i) cout << "\033[33m𓃗\033[0m "; // Желтый цвет для лошади 3
					else cout << "O ";
				}
				cout << endl;
				for (int i = 1; i <= FINISH; i++)
				{
					if (horse4.position >= i) cout << "\033[34m𓃗\033[0m "; // Синий цвет для лошади 4
					else cout << "O ";
				}
				cout << endl;


				this_thread::sleep_for(chrono::milliseconds(400)); // Пауза для анимации

				if (horse1.position >= FINISH || horse2.position >= FINISH || horse3.position >= FINISH || horse4.position >= FINISH)
				{
					break;
				}


				cout << "\033[H"; // Очистка экрана (ANSI escape code)"

				horse1.position += stepDist(gen);
				horse2.position += stepDist(gen);
				horse3.position += stepDist(gen);
				horse4.position += stepDist(gen);
			}

			cout << "\033[?25h";

			int maxPos = max({ horse1.position, horse2.position, horse3.position, horse4.position });
			vector <int> leaders;
			if (horse1.position == maxPos) leaders.push_back(1);
			if (horse2.position == maxPos) leaders.push_back(2);
			if (horse3.position == maxPos) leaders.push_back(3);
			if (horse4.position == maxPos) leaders.push_back(4);

			uniform_int_distribution<int> dist(0, leaders.size() - 1);
			int winner = leaders[dist(gen)]; // Случайный выбор победителя среди лидеров
			if (choicerHorse == winner)
			{
				cout << "Поздравляем! Вы выиграли!" << endl;
				player.balance += bet * 3;
			}
			else
			{
				cout << "Вы проиграли. Победила лошадь номер: " << winner << endl;
			}
			horse1.position = 0;
			horse2.position = 0;
			horse3.position = 0;
			horse4.position = 0;
			SaveManager::savePlayerData(saveFile, player);

			system("pause");
			break;
		}
		case 2:
			// Правила
			system("cls");
			cout << "Правила игры в скачки:\n";
			cout << "1. Выберите лошадь (1-4) и сделайте ставку.\n";
			cout << "2. Лошади будут двигаться случайным образом.\n";
			cout << "3. Побеждает лошадь, которая первой достигнет финиша.\n";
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
			cout << "Выход из игры в скачки." << endl;
			system("pause");
			break;
		}
	}
	SaveManager::savePlayerData(saveFile, player);
	return;
}