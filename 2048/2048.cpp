#include <iostream>
#include <vector>

using namespace std;

int boardHeight = 4;
int boardWidth = 4;
int score = 0;
vector<vector<int>> board;

void printBoard() {
  cout << "\nScore: " << score << "\n";
  for (const auto& row : board) {
    for (int value : row) {
      cout.width(5);
      if (value == 0) cout << ".";
      else cout << value;
    }
    cout << "\n";
  }
}

bool slideLineLeft(vector<int>& line) {
  vector<int> originalLine = line;
  vector<int> nonZeroTiles;
  vector<int> resultLine;

  for (int value : line) {
    if (value != 0) nonZeroTiles.push_back(value);
  }

  for (size_t index = 0; index < nonZeroTiles.size(); index++) {
    bool canMerge = index + 1 < nonZeroTiles.size()
      && nonZeroTiles[index] == nonZeroTiles[index + 1];
    if (canMerge) {
      int mergedValue = nonZeroTiles[index] * 2;
      resultLine.push_back(mergedValue);
      score += mergedValue;
      index++;
    }
    else {
      resultLine.push_back(nonZeroTiles[index]);
    }
  }

  resultLine.resize(line.size(), 0);
  line = resultLine;
  return line != originalLine;
}

int main() {
  board.assign(boardHeight, vector<int>(boardWidth, 0));
  board[0] = { 2, 2, 2, 2 };
  board[1] = { 2, 2, 4, 0 };
  board[2] = { 0, 2, 0, 2 };
  board[3] = { 4, 4, 8, 8 };

  printBoard();

  for (auto& row : board) {
    slideLineLeft(row);
  }

  printBoard();
}