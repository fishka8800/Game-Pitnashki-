#include "game_logic.h"
#include "file_io.h"
#include <iostream>
#include <string>
#include <limits>

using namespace std;

// Безопасный ввод целого числа с проверкой
bool GetIntInput(int& value) {
    if (!(cin >> value)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return false;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Очистка остатка строки
    return true;
}

int main() {

    setlocale(LC_ALL, "Rus");

    Board board;
    bool game_running = true;

    while (game_running) {
        cout << "\n=== Меню игры «Пятнашки» ===\n";
        cout << "1. Начать новую игру\n";
        cout << "2. Загрузить игру из файла\n";
        cout << "3. Выйти\n";
        cout << "Выберите пункт: ";

        int choice;
        if (!GetIntInput(choice)) {
            cout << "Некорректный ввод. Пожалуйста, введите число.\n";
            continue;
        }

        if (choice == 1) {
            GenerateValidStart(board);
            cout << "Новая игра начата!\n";
        }
        else if (choice == 2) {
            cout << "Введите имя файла для загрузки: ";
            string filename;
            getline(cin, filename);
            if (!LoadGame(board, filename)) {
                cout << "Не удалось загрузить игру. Вернитесь в меню.\n";
                continue;
            }
        }
        else if (choice == 3) {
            cout << "Выход из игры.\n";
            break;
        }
        else {
            cout << "Неверный выбор. Попробуйте снова.\n";
            continue;
        }

        // Игровой цикл
        while (true) {
            PrintBoard(board);
            if (IsWin(board)) {
                cout << "Поздравляем! Вы выиграли!\n";
                break;
            }

            cout << "Действия:\n";
            cout << "  - Введите номер плитки (1–15), чтобы переместить её в пустое место.\n";
            cout << "  - Или введите 0 для сохранения и возврата в главное меню.\n";
            cout << "Ваш ход: ";

            int input;
            if (!GetIntInput(input)) {
                cout << "Некорректный ввод. Введите число от 0 до 15.\n";
                continue;
            }

            if (input == 0) {
                cout << "Введите имя файла для сохранения: ";
                string filename;
                getline(cin, filename);
                SaveGame(board, filename);
                break; // Возврат в главное меню
            }

            if (input < 1 || input > 15) {
                cout << "Введите число от 1 до 15.\n";
                continue;
            }

            if (!MoveTile(board, input)) {
                cout << "Невозможно переместить плитку " << input << ".\n";
            }
        }
    }

    return 0;
}