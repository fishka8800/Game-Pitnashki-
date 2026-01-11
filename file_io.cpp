#include "file_io.h"
#include <fstream>
#include <iostream>

bool SaveGame(const Board& board, const string& filename) {
    ofstream out(filename);
    if (!out.is_open()) {
        cerr << "Ошибка: не удалось открыть файл для записи: " << filename << '\n';
        return false;
    }

    for (int i = 0; i < kBoardSize; ++i) {
        for (int j = 0; j < kBoardSize; ++j) {
            out << board[i][j];
            if (j < kBoardSize - 1) out << ' ';
        }
        out << '\n';
    }
    out.close();
    cout << "Игра сохранена в файл: " << filename << '\n';
    return true;
}

bool LoadGame(Board& board, const string& filename) {
    ifstream in(filename);
    if (!in.is_open()) {
        cerr << "Ошибка: не удалось открыть файл для чтения: " << filename << '\n';
        return false;
    }

    for (int i = 0; i < kBoardSize; ++i) {
        for (int j = 0; j < kBoardSize; ++j) {
            if (!(in >> board[i][j])) {
                cerr << "Ошибка: повреждённый файл сохранения.\n";
                in.close();
                return false;
            }
            if (board[i][j] < 0 || board[i][j] > 15) {
                cerr << "Ошибка: недопустимое значение в файле.\n";
                in.close();
                return false;
            }
        }
    }
    in.close();

    // Проверка: ровно одна нулевая ячейка
    int zero_count = 0;
    for (int i = 0; i < kBoardSize; ++i) {
        for (int j = 0; j < kBoardSize; ++j) {
            if (board[i][j] == 0) ++zero_count;
        }
    }
    if (zero_count != 1) {
        cerr << "Ошибка: в сохранении должно быть ровно одно пустое место.\n";
        return false;
    }

    cout << "Игра загружена из файла: " << filename << '\n';
    return true;
}