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
  /////////////////////////
  // [REPLACE THIS STUB] //
  /////////////////////////

  // When checking piece movement validity:
  // if it moves ONLY vertical and/or horizontal (e.g. rook) and/or diagonal
  // // (e.g. bishop), path MUST BE CLEAR
  // if it moves in any other way, assume piece can jump (e.g. knight,
  // //  potentially mystery piece)
}

bool Game::in_check(const bool &white) const {
  /////////////////////////
  // [REPLACE THIS STUB] //
  /////////////////////////
  return false;
}

bool Game::in_mate(const bool &white) const {
  /////////////////////////
  // [REPLACE THIS STUB] //
  /////////////////////////
  return false;
}

bool Game::in_stalemate(const bool &white) const {
  /////////////////////////
  // [REPLACE THIS STUB] //
  /////////////////////////
  return false;
}

// Return the total material point value of the designated player
int Game::point_value(const bool &white) const {
  
  int points = 0;

  for (std::map<Position, Piece *>::const_iterator cit = board.occ.cbegin(); cit != board.occ.cend(); ++cit) {
    if (white == cit->second->is_white()) {
      char piece = cit->second->to_ascii();

      switch(piece) {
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
  /////////////////////////
  // [REPLACE THIS STUB] //
  /////////////////////////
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
