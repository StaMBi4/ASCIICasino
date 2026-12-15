#include "Player.h"
#include "SaveManager.h"

#include "HorseRacing.h"

#include <iostream>
#include <random>

using namespace std;

const string saveFile = "player_data.txt";

random_device rd;
mt19937 gen(rd());
uniform_int_distribution<int> dis(1, 4);

Horse horse1{ "Horse1" };
Horse horse2{ "Horse2" };
Horse horse3{ "Horse3" };
Horse horse4{ "Horse4" };

const int FINISH = 25;

void playHorseRacing(Player& player)
{
	int choicer = 0, bet = 0;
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

				while (true)
				{
					for (int i = 1; i <= FINISH; i++)
					{
						if (horse1.position >= i) cout << "\033[31m1\033[0m "; // Красный цвет для лошади 1
						else cout << "O ";

						if (horse2.position >= i) cout << "\033[32m2\033[0m "; // Зеленый цвет для лошади 2
						else cout << "O ";

						if (horse3.position >= i) cout << "\033[33m3\033[0m "; // Желтый цвет для лошади 3
						else cout << "O ";

						if (horse4.position >= i) cout << "\033[34m4\033[0m "; // Синий цвет для лошади 4
						else cout << "O ";

						cout << endl;
					}

					system("pause");

					if (horse1.position >= FINISH || horse2.position >= FINISH || horse3.position >= FINISH || horse4.position >= FINISH)
					{
						break;
					}

					
					system("cls");

					horse1.position += dis(gen);
					horse2.position += dis(gen);
					horse3.position += dis(gen);
					horse4.position += dis(gen);
				}

				int winner = 0;
				if (horse1.position >= FINISH) winner = 1;
				else if (horse2.position >= FINISH) winner = 2;
				else if (horse3.position >= FINISH) winner = 3;
				else if (horse4.position >= FINISH) winner = 4;
				if (choicerHorse == winner)
				{
					cout << "Поздравляем! Вы выиграли!" << endl;
					player.balance += bet * 2; // Выигрыш удваивается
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