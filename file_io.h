#ifndef FILE_IO_H_
#define FILE_IO_H_

#include "game_logic.h"
#include <string>

using namespace std;

// Сохраняет игру в файл
bool SaveGame(const Board& board, const string& filename);

// Загружает игру из файла
bool LoadGame(Board& board, const string& filename);

#endif // FILE_IO_H_