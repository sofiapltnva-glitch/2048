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

int main() {
  board.assign(boardHeight, vector<int>(boardWidth, 0));
  board[0][0] = 2;
  board[1][2] = 2;
  printBoard();
}