#include "Player.h"
#include "SaveManager.h"

#include "Roulette.h"

#include <iostream>
#include <random>
#include <thread>
#include <chrono>
#include <string>
#include <vector>
#include <sstream>
#include <limits>
#include <algorithm>

using namespace std;

const string saveFile = "player_data.txt";

// Проверка на красное число
static bool isRed(int num)
{
	static const int redNumbers[] = { 1, 3, 5, 7, 9, 12, 14, 16, 18, 19, 21, 23, 25, 27, 30, 32, 34, 36 };
	for (int r : redNumbers)
	{
		if (num == r) return true;
	}
	return false;
}

// Безопасное чтение числа: при вводе букв не зацикливается, остаток строки сбрасывается
static bool readInt(int& value)
{
	if (!(cin >> value))
	{
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		return false;
	}
	cin.ignore(numeric_limits<streamsize>::max(), '\n');
	return true;
}

void playRoulette(Player& player)
{
	random_device rd;
	mt19937 gen(rd());
	uniform_int_distribution<int> spinDist(0, 36);

	int choicer = 0;
	while (choicer != 4)
	{
		system("cls");
		cout << "Рулетка (европейская)" << endl;
		cout << "1. Начать игру\n2. Правила\n3. Статистика\n4. Выход" << endl;

		if (!readInt(choicer)) choicer = 0;

		switch (choicer)
		{
		case 1:
		{
			// Начать игру
			system("cls");

			if (player.balance <= 0)
			{
				cout << "У вас закончились фишки!" << endl;
				system("pause");
				break;
			}

			cout << "Ваш баланс: " << player.balance << " фишек." << endl;
			cout << "Введите ставку: ";

			int bet = 0;
			if (!readInt(bet) || bet <= 0 || bet > player.balance)
			{
				cout << "Неверный выбор!" << endl;
				system("pause");
				break;
			}

			cout << "\nНа что ставим?\n";
			cout << "1. На цвет (красный/чёрный) - выплата 1:1\n";
			cout << "2. На числа (от 0 до 36, можно несколько) - выплата 35:1\n";
			cout << "3. На чёт/нечёт - выплата 1:1\n";
			cout << "4. На дюжину (1-12, 13-24, 25-36) - выплата 2:1\n";
			cout << "Ваш выбор: ";

			int betType = 0;
			if (!readInt(betType)) betType = 0;

			vector<int> chosenNumbers;
			int chosenOption = 0;   // цвет / чёт-нечёт / дюжина
			int stake = bet;        // сколько реально спишется
			bool valid = false;
			string error = "Неверный выбор!";

			if (betType == 1)
			{
				cout << "Выберите цвет (1 - красный, 2 - чёрный): ";
				valid = readInt(chosenOption) && (chosenOption == 1 || chosenOption == 2);
			}
			else if (betType == 2)
			{
				cout << "Введите числа от 0 до 36 через пробел (например: 1 5 17): ";
				string line;
				getline(cin, line);

				stringstream ss(line);
				int n;
				while (ss >> n)
				{
					if (n < 0 || n > 36) cout << "Число " << n << " вне диапазона! Пропущено." << endl;
					else chosenNumbers.push_back(n);
				}

				// Убираем повторяющиеся числа
				sort(chosenNumbers.begin(), chosenNumbers.end());
				chosenNumbers.erase(unique(chosenNumbers.begin(), chosenNumbers.end()), chosenNumbers.end());

				if (chosenNumbers.empty())
				{
					error = "Вы не ввели ни одного корректного числа!";
				}
				else if (bet < (int)chosenNumbers.size())
				{
					error = "Ставка слишком мала для такого количества чисел!";
				}
				else
				{
					// Ставка делится поровну между числами, остаток не списывается
					int betPerNumber = bet / (int)chosenNumbers.size();
					stake = betPerNumber * (int)chosenNumbers.size();
					valid = true;
				}
			}
			else if (betType == 3)
			{
				cout << "Выберите (1 - чёт, 2 - нечёт): ";
				valid = readInt(chosenOption) && (chosenOption == 1 || chosenOption == 2);
			}
			else if (betType == 4)
			{
				cout << "Выберите дюжину (1: 1-12, 2: 13-24, 3: 25-36): ";
				valid = readInt(chosenOption) && chosenOption >= 1 && chosenOption <= 3;
			}

			if (!valid)
			{
				cout << error << endl;
				system("pause");
				break;
			}

			player.balance -= stake;
			player.gamesPlayed++;
			cout << "Ставка принята! Списано: " << stake << " фишек." << endl;
			system("pause");
			system("cls");

			cout << "Шарик крутится..." << endl;
			this_thread::sleep_for(chrono::milliseconds(3000));

			int num = spinDist(gen);
			int winColor;       // 0 - зелёный, 1 - красный, 2 - чёрный
			string colorName;

			if (num == 0)
			{
				winColor = 0;
				colorName = "Зелёный";
			}
			else if (isRed(num))
			{
				winColor = 1;
				colorName = "Красный";
			}
			else
			{
				winColor = 2;
				colorName = "Чёрный";
			}

			cout << "Выпало число: " << num << " (" << colorName << ")" << endl;

			// Расчёт выигрыша (ставка уже списана, поэтому выплата включает её возврат)
			int winAmount = 0;

			if (betType == 1)
			{
				if (num != 0 && winColor == chosenOption) winAmount = stake * 2;
			}
			else if (betType == 2)
			{
				int betPerNumber = stake / (int)chosenNumbers.size();
				bool hit = find(chosenNumbers.begin(), chosenNumbers.end(), num) != chosenNumbers.end();
				if (hit) winAmount = betPerNumber * 36;
			}
			else if (betType == 3)
			{
				if (num != 0)
				{
					bool isEven = (num % 2 == 0);
					if ((chosenOption == 1 && isEven) || (chosenOption == 2 && !isEven)) winAmount = stake * 2;
				}
			}
			else if (betType == 4)
			{
				if (num != 0)
				{
					int dozen = (num - 1) / 12 + 1;
					if (dozen == chosenOption) winAmount = stake * 3;
				}
			}

			if (winAmount > 0)
			{
				cout << "Поздравляем! Вы выиграли! Выплата: " << winAmount << " фишек." << endl;
				player.balance += winAmount;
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
			cout << "Правила европейской рулетки:\n";
			cout << "1. Сделайте ставку и выберите, на что ставите.\n";
			cout << "2. Шарик останавливается на числе от 0 до 36.\n";
			cout << "3. Цвет, чёт/нечёт - выплата 1:1; дюжина - 2:1; число - 35:1.\n";
			cout << "4. При выпадении 0 (зелёный) ставки на цвет, чёт/нечёт и дюжину проигрывают.\n";
			cout << "5. Ставка на несколько чисел делится между ними поровну.\n";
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
			cout << "Выход из игры в рулетку." << endl;
			system("pause");
			break;
		}
	}

	SaveManager::savePlayerData(saveFile, player);
	return;
}
