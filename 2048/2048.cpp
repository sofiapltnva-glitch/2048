#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <cstdlib>
#include <ctime>

using namespace std;

int boardHeight = 4;
int boardWidth = 4;
int targetValue = 2048;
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
  vector<int> oldLine = line;
  vector<int> tiles;

  for (int value : line) {
    if (value != 0) tiles.push_back(value);
  }

  for (int i = 0; i + 1 < (int)tiles.size(); ++i) {
    if (tiles[i] == tiles[i + 1]) {
      tiles[i] *= 2;
      score += tiles[i];
      tiles.erase(tiles.begin() + i + 1);
    }
  }

  tiles.resize(line.size(), 0);
  line = tiles;
  return line != oldLine;
}

int& cell(bool horizontal, int lineIndex, int position) {
  return horizontal ? board[lineIndex][position] : board[position][lineIndex];
}

bool makeMove(char direction) {
  bool horizontal = (direction == 'a' || direction == 'd');
  bool needReverse = (direction == 'd' || direction == 's');
  int lineCount = horizontal ? boardHeight : boardWidth;
  int lineLength = horizontal ? boardWidth : boardHeight;
  bool changed = false;

  for (int lineIndex = 0; lineIndex < lineCount; ++lineIndex) {
    vector<int> line(lineLength);
    for (int pos = 0; pos < lineLength; ++pos) {
      line[pos] = cell(horizontal, lineIndex, pos);
    }

    if (needReverse) reverse(line.begin(), line.end());
    if (slideLineLeft(line)) changed = true;
    if (needReverse) reverse(line.begin(), line.end());

    for (int pos = 0; pos < lineLength; ++pos) {
      cell(horizontal, lineIndex, pos) = line[pos];
    }
  }
  return changed;
}

void addRandomTile() {
  vector<pair<int, int>> emptyCells;
  for (int row = 0; row < boardHeight; ++row) {
    for (int col = 0; col < boardWidth; ++col) {
      if (board[row][col] == 0) emptyCells.push_back({ row, col });
    }
  }
  if (emptyCells.empty()) return;

  pair<int, int> chosen = emptyCells[rand() % emptyCells.size()];
  board[chosen.first][chosen.second] = 2;
}

bool hasPlayerWon() {
  for (const auto& row : board) {
    for (int value : row) {
      if (value >= targetValue) return true;
    }
  }
  return false;
}

bool hasAvailableMove() {
  vector<vector<int>> savedBoard = board;
  int savedScore = score;
  bool found = false;

  for (char direction : string("adws")) {
    if (makeMove(direction)) found = true;
    board = savedBoard;
  }
  score = savedScore;
  return found;
}

void readBoardSize() {
  while (true) {
    cout << "Board height and width (2-10): ";
    cin >> boardHeight >> boardWidth;

    if (cin && boardHeight >= 2 && boardHeight <= 10
      && boardWidth >= 2 && boardWidth <= 10) {
      return;
    }
    cin.clear();
    cin.ignore(1000, '\n');
    cout << "Invalid size, try again.\n";
  }
}

int main() {
  srand(time(0));
  readBoardSize();

  board.assign(boardHeight, vector<int>(boardWidth, 0));
  addRandomTile();
  addRandomTile();

  while (true) {
    printBoard();

    if (hasPlayerWon()) {
      cout << "You won!\n";
      break;
    }
    if (!hasAvailableMove()) {
      cout << "No moves left. You lost.\n";
      break;
    }

    cout << "a/d/w/s - move, q - quit: ";
    char command;
    cin >> command;

    if (command == 'q') break;
    if (string("adws").find(command) != string::npos) {
      if (makeMove(command)) addRandomTile();
    }
  }
}
