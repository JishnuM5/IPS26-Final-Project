#include "Game.h"
#include <cassert>

namespace Chess {
/////////////////////////////////////
// DO NOT MODIFY THIS FUNCTION!!!! //
/////////////////////////////////////
Game::Game() : is_white_turn(true) {
  // Add the pawns
  for (int i = 0; i < 8; i++) {
    board.add_piece(Position('A' + i, '1' + 1), 'P');
    board.add_piece(Position('A' + i, '1' + 6), 'p');
  }

  // Add the rooks
  board.add_piece(Position('A' + 0, '1' + 0), 'R');
  board.add_piece(Position('A' + 7, '1' + 0), 'R');
  board.add_piece(Position('A' + 0, '1' + 7), 'r');
  board.add_piece(Position('A' + 7, '1' + 7), 'r');

  // Add the knights
  board.add_piece(Position('A' + 1, '1' + 0), 'N');
  board.add_piece(Position('A' + 6, '1' + 0), 'N');
  board.add_piece(Position('A' + 1, '1' + 7), 'n');
  board.add_piece(Position('A' + 6, '1' + 7), 'n');

  // Add the bishops
  board.add_piece(Position('A' + 2, '1' + 0), 'B');
  board.add_piece(Position('A' + 5, '1' + 0), 'B');
  board.add_piece(Position('A' + 2, '1' + 7), 'b');
  board.add_piece(Position('A' + 5, '1' + 7), 'b');

  // Add the kings and queens
  board.add_piece(Position('A' + 3, '1' + 0), 'Q');
  board.add_piece(Position('A' + 4, '1' + 0), 'K');
  board.add_piece(Position('A' + 3, '1' + 7), 'q');
  board.add_piece(Position('A' + 4, '1' + 7), 'k');
}

void Game::make_move(const Position &start, const Position &end) {
  if (start.first < 'A' || start.first > 'H' || start.second < '1' || start.second > '8') {
    throw Exception("start position is not on board");
  }
  const Piece *startPiece = board(start);
  if (startPiece == nullptr) {
    throw Exception("no piece at start position");
  }
  if (end.first < 'A' || end.first > 'H' || end.second < '1' || end.second > '8') {
    throw Exception("end position is not on board");
  }
  if (startPiece->is_white() != is_white_turn) {
    throw Exception("piece color and turn do not match");
  }
  const Piece *endPiece = board(end);
  if (endPiece != nullptr && endPiece->is_white() == startPiece->is_white()) {
    throw Exception("cannot capture own piece");
  }
  bool isCap = (endPiece != nullptr);
  if (isCap && !startPiece->legal_capture_shape(start, end)) {
    throw Exception("illegal capture shape");
  }
  if (!isCap && !startPiece->legal_move_shape(start, end)) {
    throw Exception("illegal move shape");
  }
  int colDiff = end.first - start.first;
  int rowDiff = end.second - start.second;
  if (colDiff == 0 || rowDiff == 0 || std::abs(colDiff) == std::abs(rowDiff)) {
    int colStep = 0;
    int rowStep = 0;
    if (colDiff > 0) {
      colStep = 1;
    }
    else if (colDiff < 0) {
      colStep = -1;
    }
    if (rowDiff > 0) {
      rowStep = 1;
    }
    else if (rowDiff < 0) {
      rowStep = -1;
    }
    Position curr = start;
    curr.first += colStep;
    curr.second += rowStep;
    while (curr != end) {
      if (board(curr) != nullptr) {
        throw Exception("path is not clear");
      }
      curr.first += colStep;
      curr.second += rowStep;
    }
  }
  Game temp = *this;
  temp.board.move_piece(start, end);
  if (temp.in_check(is_white_turn)) {
    throw Exception("move exposes check");
  }
  board.move_piece(start, end);
  const Piece *p = board(end);
  if (p->to_ascii() == 'P' && end.second == '8') {
    board.replace_piece(end, 'Q');
  }
  if (p->to_ascii() == 'p' && end.second == '1') {
    board.replace_piece(end, 'q');
  }
  is_white_turn = !is_white_turn;
}

bool Game::in_check(const bool &white) const {
  // check if it is a valid legal move to any piece to move to the board point
  for (Board::iterator it = board.begin(); it != board.end(); board++) {
    Position pos = it->first;
    Piece &pc = it->second;
    if (white) {
      if (!pc.is_white()) {
        // can I use make_move to check whether move will be valid?
      }
    } else {
      if (pc.is_white()) {
        // check whether white pieces can capture
      }
    }
  }

  return false;
}

bool Game::in_mate(const bool &white) const {
  // move king to each square, check if king will be in check
  // check if king currently in check
  return false;
}

bool Game::in_stalemate(const bool &white) const {
  // move kind to each square, check if king will be in check
  // check if king NOT currently in check
}

// Return the total material point value of the designated player
int Game::point_value(const bool &white) const {

  int points = 0;

  for (std::map<Position, Piece *>::const_iterator cit = board.occ.cbegin();
       cit != board.occ.cend(); ++cit) {
    if (white == cit->second->is_white()) {
      char piece = cit->second->to_ascii();

      switch (piece) {
      case 'P':
      case 'p':
        points += 1;
        break;

      case 'N':
      case 'n':
        points += 3;
        break;

      case 'B':
      case 'b':
        points += 3;
        break;

      case 'R':
      case 'r':
        points += 5;
        break;

      case 'Q':
      case 'q':
        points += 9;
        break;
      }
    }
  }
  return points;
}

std::istream &operator>>(std::istream &is, Game &game) {
  Board temp;
  for (char r = '8'; r >= '1'; r--) {
    std::string line;
    is >> line;
    if (!is || line.length() != 8) {
      throw Exception("error reading game file");
    }
    for (char c = 'A'; c <= 'H'; c++) {
      char piece = line[c - 'A'];
      if (piece != '-') {
        temp.add_piece(Position(c, r), piece);
      }
    }
  }
  char turn;
  is >> turn;
  if (!is || (turn != 'w' && turn != 'b')) {
    throw Exception("error reading game file");
  }
  game.board = temp;
  game.is_white_turn = (turn == 'w');
  return is;
}

/////////////////////////////////////
// DO NOT MODIFY THIS FUNCTION!!!! //
/////////////////////////////////////
std::ostream &operator<<(std::ostream &os, const Game &game) {
  // Write the board out and then either the character 'w' or the character 'b',
  // depending on whose turn it is
  return os << game.board << (game.turn_white() ? 'w' : 'b');
}
} // namespace Chess
