#include<iostream>
#include<string>
#include<vector>
using namespace std;

// Problem Statement
//
// Create a Tic-Tac-Toe game class. It must follow these rules:
// Requirements
//
//     Board Setup:
//         The board size is M x N. It might not be a square.
//         A player needs K marks in a row to win. K can be any number.
//
//     Main Functions:
//         Create a TicTacToe class. The constructor takes the board size and the winning number K.
//         Create a move(i, j) method. This method should:
//             Put the current player's mark at row i and column j.
//             Print the board.
//             Print "Player X won" if someone wins.
//             Return the winner (1 for Player 1, 2 for Player 2, or 0 if the game is still going).
//
//     Rules:
//         Player 1 and Player 2 take turns.
//         Assume all moves are valid (you do not need to check for errors).
//         Check if someone won after every move.
//         A player wins by connecting K marks in:
//             A row
//             A column
//             The main diagonal (top-left to bottom-right)
//             The anti-diagonal (bottom-left to top-right)
//


class Game {
public:
  Game(int m, int n, int k)
      : board(m, vector<int>(n, 0)), rows(m), cols(n), k(k),
        current_player(1), moves_played(0), game_over(false) {}

  // Places the current player's mark, prints the board, then reports the
  // outcome: 1 or 2 for a win, -1 for a draw, 0 if the game continues.
  int move(int i, int j) {
    if (game_over) {
      cout << "Game is already over!" << endl;
      return 0;
    }
    if (board[i][j] != 0) {
      cout << "Cell already taken!" << endl;
      return 0;
    }

    board[i][j] = current_player;
    ++moves_played;

    print();

    if (check_win(i, j)) {
      game_over = true;
      cout << "Player " + std::to_string(current_player) + " won" << endl;
      return current_player;
    }

    if (moves_played == rows * cols) {
      game_over = true;
      cout << "Draw" << endl;
      return -1;
    }

    current_player = 3 - current_player;
    return 0;
  }

private:
  // Four axes, each walked in both directions. The mark just placed at (i, j)
  // is counted once, so a line completed from its middle is found too.
  bool check_win(int i, int j) const {
    static const int dirs[4][2] = {
      {0, 1},  // horizontal
      {1, 0},  // vertical
      {1, 1},  // main diagonal
      {1, -1}  // anti-diagonal
    };

    int player = board[i][j];

    for (int d = 0; d < 4; ++d) {
      int di = dirs[d][0];
      int dj = dirs[d][1];
      int count = 1 + count_consecutive(i, j, di, dj, player)
                    + count_consecutive(i, j, -di, -dj, player);
      if (count >= k) { return true; }
    }

    return false;
  }

  // Walks away from (i, j) along (di, dj), counting matching marks. Does not
  // count the starting cell.
  int count_consecutive(int i, int j, int di, int dj, int player) const {
    int count = 0;
    int r = i + di;
    int c = j + dj;

    while (r >= 0 && r < rows && c >= 0 && c < cols && board[r][c] == player) {
      ++count;
      r += di;
      c += dj;
    }

    return count;
  }

  void print() const {
    cout << board_string();
  }

  string board_string() const {
    static const char symbols[3] = {' ', 'X', 'O'};

    string out;
    out.reserve(rows * (cols * 6 + 2) + 8);

    out += "\nBoard:\n";
    for (int i = 0; i < rows; ++i) {
      out += '|';
      for (int j = 0; j < cols; ++j) {
        out += "  ";
        out += symbols[board[i][j]];
        out += "  |";
      }
      out += '\n';
    }

    return out;
  }

  vector<vector<int>> board;
  int rows;
  int cols;
  int k;
  int current_player;
  int moves_played;
  bool game_over;
};


int main() {
  cout << "=== spec example ===" << endl;
  Game game(3, 4, 3);  // 3x4 board, need 3 to win

  game.move(0, 0);  // Player 1
  game.move(0, 1);  // Player 2
  game.move(1, 0);  // Player 1
  game.move(1, 1);  // Player 2
  cout << "returned: " << game.move(2, 0) << endl;  // Player 1 wins

  // A line completed from its middle. The old one-ray-per-direction check
  // missed this, since neither ray alone holds K marks.
  cout << "\n=== center completion ===" << endl;
  Game mid(2, 3, 3);
  mid.move(0, 0);  // P1
  mid.move(1, 0);  // P2
  mid.move(0, 2);  // P1
  mid.move(1, 1);  // P2
  cout << "returned: " << mid.move(0, 1) << endl;  // P1 fills the gap, wins

  // Player 2 must report as 2, not 1.
  cout << "\n=== player 2 wins ===" << endl;
  Game p2(2, 3, 2);
  p2.move(0, 0);  // P1
  p2.move(1, 0);  // P2
  p2.move(0, 2);  // P1
  cout << "returned: " << p2.move(1, 1) << endl;  // P2 gets 2 in a row

  cout << "\n=== draw ===" << endl;
  Game drawn(2, 2, 3);  // K longer than any line, nobody can win
  drawn.move(0, 0);
  drawn.move(0, 1);
  drawn.move(1, 0);
  cout << "returned: " << drawn.move(1, 1) << endl;

  return 0;
}


//
// TicTacToe game = new TicTacToe(3, 4, 3); // 3x4 board, need 3 to win
//
// game.move(0, 0); // Player 1
// Board:
// |  X  |     |     |     |
// |     |     |     |     |
// |     |     |     |     |
//
// game.move(0, 1); // Player 2
// Board:
// |  X  |  O  |     |     |
// |     |     |     |     |
// |     |     |     |     |
//
// game.move(1, 0); // Player 1
// Board:
// |  X  |  O  |     |     |
// |  X  |     |     |     |
// |     |     |     |     |
//
// game.move(1, 1); // Player 2
// Board:
// |  X  |  O  |     |     |
// |  X  |  O  |     |     |
// |     |     |     |     |
//
// game.move(2, 0); // Player 1
// Board:
// |  X  |  O  |     |     |
// |  X  |  O  |     |     |
// |  X  |     |     |     |
// Player 1 won
//
// Input Limits
//
//     M and N are between 2 and 100.
//     K is at least 2 and cannot be bigger than the board size.
//     Players are defined as 1 and 2.
//     i and j are valid coordinates inside the board.
//     Speed is not the main goal.
//
