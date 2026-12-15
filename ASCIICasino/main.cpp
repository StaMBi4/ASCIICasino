#include <iostream>
#include <string>

#include "Player.h"
#include "SaveManager.h"

#include "Roulette.h"
#include "Dice.h"
#include "Blackjack.h"
#include "CoinFlip.h"
#include "HorseRacing.h"

using namespace std;

int main()
{
    setlocale(LC_ALL, ".UTF-8");

    Player player;
    const string saveFile = "player_data.txt";

    // Пытаемся загрузить данные. Если не вышло — просим ввести имя
    if (!SaveManager::loadPlayerData(saveFile, player))
    {
        cout << "Сохранение не найдено. Введите имя нового игрока: ";
        getline(cin, player.name);
    }

    cout << "Добро пожаловать в казино!" << endl;
    system("pause");
    system("cls");

    // Выводим данные игрока
    

    int choicer = 0;
    while (choicer != 7)
    {
        cout << "Меню казино:\n";
        cout << " 1 - Рулетка\n 2 - Кости\n 3 - Блэкджек\n 4 - Орёл или решка\n 5 - Скачки\n\n6 - Статистика\n7 - Выход из игры" << endl;
        cin >> choicer;

        system("cls");
        switch (choicer)
        {
            case 1:
            {
                playRoulette(player);
                break;
            }
            case 2:
            {
                playDice(player);
                break;
            }
            case 3:
            {
                playBlackjack(player);
                break;
            }
            case 4:
            {
                playCoinFlip(player);
                break;
            }
            case 5:
            {
				playHorseRacing(player);
                break;
            }
            case 6:
            {
                cout << "Имя игрока: " << player.name << endl;
                cout << "Баланс: " << player.balance << endl;
                cout << "Всего сыграно игр: " << player.gamesPlayed << endl;
                system("pause");
                break;
            }
            case 7:
            {
                break;
            }
        }
        system("cls");
    }
    cout << "Спасибо, за посещения нашего замечательного честного казино(казино всегда в плюсе)." << endl;

    // Сохраняем данные игрока в файл
    SaveManager::savePlayerData(saveFile, player);

    return 0;
}
