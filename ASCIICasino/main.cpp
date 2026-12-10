#include <iostream>
#include <string>

#include "Player.h"
#include "SaveManager.h"

#include "Roulette.h"
#include "Dice.h"
#include "Blackjack.h"
#include "CoinFlip.h"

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

    // Выводим данные игрока
    cout << "Имя игрока: " << player.name << endl;
    cout << "Баланс: " << player.balance << endl;
    cout << "Всего сыграно игр: " << player.gamesPlayed << endl;

    int choicer = 0;
    while (choicer != 5)
    {
        // Создал для тестирования мини-игр, попробую сделать подругому ещё;
        cout << "1 - Roulette, 2 - Dice, 3 - Blackjack, 4 - Coin Flip, 5 - QUIT" << endl;
        cin >> choicer;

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
                break;
            }
        }
        system("cls");
    }

    // Сохраняем данные игрока в файл
    SaveManager::savePlayerData(saveFile, player);

    return 0;
}
