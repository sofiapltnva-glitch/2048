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
  vector<int> originalLine = line;
  vector<int> nonZeroTiles;
  vector<int> resultLine;

  for (int value : line) {
    if (value != 0) nonZeroTiles.push_back(value);
  }

  for (size_t index = 0; index < nonZeroTiles.size(); ++index) {
    bool canMerge = index + 1 < nonZeroTiles.size()
      && nonZeroTiles[index] == nonZeroTiles[index + 1];
    if (canMerge) {
      int mergedValue = nonZeroTiles[index] * 2;
      resultLine.push_back(mergedValue);
      score += mergedValue;
      ++index;
    }
    else {
      resultLine.push_back(nonZeroTiles[index]);
    }
  }

  resultLine.resize(line.size(), 0);
  line = resultLine;
  return line != originalLine;
}

bool makeMove(char direction) {
  bool boardChanged = false;
  bool isHorizontal = (direction == 'a' || direction == 'd');
  bool needReverse = (direction == 'd' || direction == 's');

  int lineCount = isHorizontal ? boardHeight : boardWidth;
  int lineLength = isHorizontal ? boardWidth : boardHeight;

  for (int lineIndex = 0; lineIndex < lineCount; ++lineIndex) {
    vector<int> line(lineLength);

    for (int position = 0; position < lineLength; ++position) {
      line[position] = isHorizontal ? board[lineIndex][position]
        : board[position][lineIndex];
    }

    if (needReverse) reverse(line.begin(), line.end());
    if (slideLineLeft(line)) boardChanged = true;
    if (needReverse) reverse(line.begin(), line.end());

    for (int position = 0; position < lineLength; ++position) {
      if (isHorizontal) board[lineIndex][position] = line[position];
      else board[position][lineIndex] = line[position];
    }
  }
  return boardChanged;
}

void addRandomTile() {
  vector<pair<int, int>> emptyCells;
  for (int row = 0; row < boardHeight; ++row) {
    for (int column = 0; column < boardWidth; ++column) {
      if (board[row][column] == 0) emptyCells.push_back({ row, column });
    }
  }

  if (emptyCells.empty()) return;

  pair<int, int> chosenCell = emptyCells[rand() % emptyCells.size()];
  board[chosenCell.first][chosenCell.second] = 2;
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
  bool moveFound = false;

  for (char direction : string("adws")) {
    if (makeMove(direction)) moveFound = true;
    board = savedBoard;
    score = savedScore;
    if (moveFound) break;
  }
  return moveFound;
}

void readBoardSize() {
  while (true) {
    cout << "Board height and width (2-10): ";
    cin >> boardHeight >> boardWidth;

    if (!cin) {
      cin.clear();
      cin.ignore(1000, '\n');
    }
    else if (boardHeight >= 2 && boardHeight <= 10
      && boardWidth >= 2 && boardWidth <= 10) {
      return;
    }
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
    if (command == 'a' || command == 'd' || command == 'w' || command == 's') {
      if (makeMove(command)) addRandomTile();
    }
  }
}
