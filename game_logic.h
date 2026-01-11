#ifndef GAME_LOGIC_H_
#define GAME_LOGIC_H_

#include <array>
#include <utility> // for std::pair

using namespace std;

constexpr int kBoardSize = 4;
using Board = array<array<int, kBoardSize>, kBoardSize>;

// Генерирует решаемую начальную позицию
void GenerateValidStart(Board& board);

// Проверяет, достигнута ли победа
bool IsWin(const Board& board);

// Находит координаты пустой ячейки (значение 0)
pair<int, int> FindEmpty(const Board& board);

// Перемещает указанную плитку, если она соседствует с пустой
bool MoveTile(Board& board, int tile_value);

// Выводит текущее состояние доски
void PrintBoard(const Board& board);

#endif // GAME_LOGIC_H_