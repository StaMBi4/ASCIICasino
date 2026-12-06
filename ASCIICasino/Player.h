#pragma once
#include <string>

struct Player
{
    std::string name;            // Название игрока
    int balance = 1000;          // Сумма денег на балансе
    int gamesPlayed = 0;         // Всего сыграно игр
};