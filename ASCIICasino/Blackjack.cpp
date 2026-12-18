#include "Player.h"
#include "SaveManager.h"

#include "Blackjack.h"

#include <iostream>
#include <random>
#include <thread>
#include <chrono>
#include <array>
#include <algorithm>

using namespace std;

const string saveFile = "player_data.txt";

void playBlackjack(Player& player)
{
    int choicer = 0;
    while (choicer != 4)
    {
        system("cls");
        cout << "Блэкджек" << endl;
        cout << "1. Начать игру\n2. Правила\n3. Статистика\n4. Выход" << endl;

        cin >> choicer;

        switch (choicer)
        {
            case 1:
            {
                // Начать игру
                system("cls");
                cout << "Сделайте ставку: " << endl;

                int bet = 0;
                cin >> bet;

                if (bet > player.balance || bet <= 0)
                {
                    cout << "Неверный выбор!" << endl;
                    system("pause");
                    break;
                }

                player.balance -= bet;
                player.gamesPlayed++;
                cout << "Ставка принята!" << endl;
                system("pause");
                system("cls");

                vector<int> spades{2, 3, 4, 5, 6, 7, 8, 9, 10, 10, 10, 10, 11};
                vector<int> clubs{2, 3, 4, 5, 6, 7, 8, 9, 10, 10, 10, 10, 11};
                vector<int> hearts{2, 3, 4, 5, 6, 7, 8, 9, 10, 10, 10, 10, 11};
                vector<int> diamonds{2, 3, 4, 5, 6, 7, 8, 9, 10, 10, 10, 10, 11};
                array<vector<int>, 4> suits = { spades, clubs, hearts, diamonds };
                random_device rd;
                mt19937 gen(rd());
                uniform_int_distribution<int> suitGen(0, 3);
                int suit;

                vector<int> cards{};
                int card;
                int sum = 0, ace = 0, index = 0;

                vector<int> dealercards{};
                suit = suitGen(gen);
                uniform_int_distribution<int> cardGen(0, static_cast<int>(suits[suit].size()) - 1);
                card = cardGen(gen);
                dealercards.push_back(suits[suit][card]);
                suits[suit].erase(suits[suit].begin() + card);
                int dealersum = dealercards[0];
                cout << "Карта диллера: " << dealercards[0] << endl;

                cout << "Ваши карты: ";
                for (int i = 0; i < 2; i++) {
                    suit = suitGen(gen);
                    uniform_int_distribution<int> cardGen(0, static_cast<int>(suits[suit].size()) - 1);
                    card = cardGen(gen);
                    cards.push_back(suits[suit][card]);
                    for (int i = 0; i < cards.size(); i++) {
                        if (cards[i] == 11) {
                            ace = 1;
                            index = i;
                        }
                    }
                    if (sum > 21 && ace == 1) {
                        cards.erase(cards.begin() + index);
                        cards.push_back(1);
                        sum = sum - 11 + 1;
                    }
                    ace = 0;
                    cout << suits[suit][card] << " ";
                    sum = sum + suits[suit][card];
                    suits[suit].erase(suits[suit].begin() + card);
                }

                if (sum == 21) {
                    cout << "Блэкджек. Вы победили!";
                    player.balance += bet * 2;
                    break;
                }
                
                cout << endl << "Выберите функцию: 1. Взять карту, 2. Оставить" << endl;
                int choicerBJ = 0, choicerHand = 0;
                cin >> choicerBJ;
                while (choicerHand != 1) {
                    switch (choicerBJ)
                    {
                    case 1:
                    {
                        suit = suitGen(gen);
                        uniform_int_distribution<int> cardGen(0, static_cast<int>(suits[suit].size()) - 1);
                        card = cardGen(gen);
                        cards.push_back(suits[suit][card]);
                        sum = sum + suits[suit][card];
                        suits[suit].erase(suits[suit].begin() + card);
                        
                        for (int i = 0; i < cards.size(); i++) {
                            if (cards[i] == 11) {
                                ace = 1;
                                index = i;
                            }
                        }
                        if (sum > 21 && ace == 1) {
                            cards.erase(cards.begin() + index);
                            cards.push_back(1);
                            sum = sum - 11 + 1;
                        }
                        ace = 0;
                        cout << "\x1B[2J\x1B[H" << "Карта диллера: " << dealercards[0] << endl;
                        cout << "Ваши карты: ";
                        for (int i = 0; i < cards.size(); i++) {
                            cout << cards[i] << " ";
                        }
                        if (sum > 21) {
                            cout << endl << "Перебор! Вы проиграли." << endl;
                            choicerHand = 1;
                            system("pause");
                            break;
                        }
                        cout << endl << "Выберите функцию: 1. Взять карту, 2. Оставить" << endl;
                        cin >> choicerBJ;
                        break;
                    }
                    case 2:
                    {
                        choicerHand = 1;
                        break;
                    }
                    default:
                    {
                        cout << "Неверный выбор!";
                        break;
                    }
                    }
                }

                if (sum > 21) {
                    break;
                }

                int dealercheck = 0;
                do {
                    this_thread::sleep_for(chrono::milliseconds(1000));
                    suit = suitGen(gen);
                    uniform_int_distribution<int> cardGen(0, static_cast<int>(suits[suit].size()) - 1);
                    card = cardGen(gen);
                    dealercards.push_back(suits[suit][card]);
                    dealersum = dealersum + suits[suit][card];
                    suits[suit].erase(suits[suit].begin() + card);
                    for (int i = 0; i < dealercards.size(); i++) {
                        if (dealercards[i] == 11) {
                            ace = 1;
                            index = i;
                        }
                    }
                    if (dealersum > 21 && ace == 1) {
                        dealercards.erase(dealercards.begin() + index);
                        dealercards.push_back(1);
                        dealersum = dealersum - 11 + 1;
                    }
                    ace = 0;
                    cout << "\x1B[2J\x1B[H" << "Карты диллера: ";
                    for (int i = 0; i < dealercards.size(); i++) {
                        cout << dealercards[i] << " ";
                    }
                    cout << endl << "Ваши карты: ";
                    for (int i = 0; i < cards.size(); i++) {
                        cout << cards[i] << " ";
                    }
                    if (dealersum > 21) {
                        cout << endl << "У диллера перебор. Вы победили!" << endl;
                        player.balance += bet * 2;
                        break;
                    }
                    if (dealersum == 21) {
                        cout << endl << "Диллер набрал 21. Вы проиграли." << endl;
                        dealercheck = 1;
                        break;
                    }
                    if (dealersum > sum) {
                        cout << endl << "У диллера больше, чем у вас. Вы проиграли." << endl;
                        dealercheck = 1;
                        break;
                    }
                    if (dealersum == sum) {
                        cout << endl << "Диллер набрал столько же, сколько и вы. Вы проиграли." << endl;
                        dealercheck = 1;
                        break;
                    }
                } while (dealercheck != 1);

                SaveManager::savePlayerData(saveFile, player);
                system("pause");
                break;
            }
            case 2:
                // Правила
                system("cls");
                cout << "Правила игры в блэкджек:\n";
                cout << "1. Выберите ставку.\n";
                cout << "2. Получите две карты.\n";
                cout << "3. Выберите, взять карту или оставить.\n";
                cout << "4. Победа в случае блэкджека, перебора у диллера или большего количества очков, чем у диллера.\n";
                cout << "5. Проигрыш в случае перебора (кол-во очков > 21).\n";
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
                cout << "Выход из игры в блэкджек." << endl;
                system("pause");
                break;
            }
    }

    SaveManager::savePlayerData(saveFile, player);
    return;
	system("pause");
	return;
}