#include "game_logic.h"
#include <vector>
#include <random>
#include <algorithm>
#include <iostream>

// Проверка чётности перестановки (для определения решаемости)
static bool IsSolvable(const vector<int>& tiles) {
    int inversions = 0;
    for (size_t i = 0; i < tiles.size(); ++i) {
        if (tiles[i] == 0) continue;
        for (size_t j = i + 1; j < tiles.size(); ++j) {
            if (tiles[j] != 0 && tiles[i] > tiles[j]) {
                ++inversions;
            }
        }
    }

    // Находим строку пустой ячейки снизу (1–4)
    int empty_row_from_bottom = 0;
    for (int i = kBoardSize - 1; i >= 0; --i) {
        for (int j = 0; j < kBoardSize; ++j) {
            if (tiles[i * kBoardSize + j] == 0) {
                empty_row_from_bottom = kBoardSize - i;
                break;
            }
        }
    }

    // Для доски 4x4: решаемо, если (инверсии + строка_пустой_снизу) — чётно
    return (inversions + empty_row_from_bottom) % 2 == 0;
}

void GenerateValidStart(Board& board) {
    vector<int> tiles = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 0 };
    random_device rd;
    mt19937 g(rd());

    do {
        shuffle(tiles.begin(), tiles.end(), g);
    } while (!IsSolvable(tiles));

    // Заполняем доску
    for (int i = 0; i < kBoardSize; ++i) {
        for (int j = 0; j < kBoardSize; ++j) {
            board[i][j] = tiles[i * kBoardSize + j];
        }
    }
}

bool IsWin(const Board& board) {
    int expected = 1;
    for (int i = 0; i < kBoardSize; ++i) {
        for (int j = 0; j < kBoardSize; ++j) {
            if (i == kBoardSize - 1 && j == kBoardSize - 1) {
                return board[i][j] == 0;
            }
            if (board[i][j] != expected) {
                return false;
            }
            ++expected;
        }
    }
    return true;
}

pair<int, int> FindEmpty(const Board& board) {
    for (int i = 0; i < kBoardSize; ++i) {
        for (int j = 0; j < kBoardSize; ++j) {
            if (board[i][j] == 0) {
                return { i, j };
            }
        }
    }
    return { -1, -1 }; // Не должно происходить
}

bool MoveTile(Board& board, int tile_value) {
    if (tile_value < 1 || tile_value > 15) return false;

    pair<int, int> empty_pos = FindEmpty(board);
    int ei = empty_pos.first, ej = empty_pos.second;

    // Ищем указанную плитку
    int ti = -1, tj = -1;
    for (int i = 0; i < kBoardSize; ++i) {
        for (int j = 0; j < kBoardSize; ++j) {
            if (board[i][j] == tile_value) {
                ti = i;
                tj = j;
                break;
            }
        }
        if (ti != -1) break;
    }

    if (ti == -1) return false; // Плитка не найдена

    // Проверяем, соседствует ли плитка с пустой
    if ((abs(ti - ei) == 1 && tj == ej) || (abs(tj - ej) == 1 && ti == ei)) {
        swap(board[ei][ej], board[ti][tj]);
        return true;
    }
    return false;
}

void PrintBoard(const Board& board) {
    cout << "\nТекущее поле:\n";
    for (int i = 0; i < kBoardSize; ++i) {
        for (int j = 0; j < kBoardSize; ++j) {
            if (board[i][j] == 0) {
                cout << " __ ";
            }
            else {
                cout.width(3);
                cout << board[i][j] << ' ';
            }
        }
        cout << '\n';
    }
    cout << '\n';
}