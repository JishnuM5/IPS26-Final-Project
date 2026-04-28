// Team Members: Jishnu Mehta (jmehta8), Pavan Nathani (pnathan3), Gordon Lee
// (glee97)

#include "Game.h"
#include "Board.h"
#include "Exceptions.h"
#include <cassert>
#include <cstddef>

namespace Chess {
//////////////////////////////////////////
// CONSTRUCTORS, DESTRUCTORS, OPERATORS //
//////////////////////////////////////////
std::istream &operator>>(std::istream &is, Game &game) {
  Board temp;
  // read the board from the top row to the bottom row
  for (char r = '8'; r >= '1'; r--) {
    std::string line;
    is >> line;
    // check if rows are the right size
    if (!is || line.length() != 8) {
      throw Exception("error reading game file");
    }
    // iterate through all the squares in the row
    for (char c = 'A'; c <= 'H'; c++) {
      char piece = line[c - 'A'];
      // if square is not empty, add the piece
      if (piece != '-') {
        temp.add_piece(Position(c, r), piece);
      }
    }
  }
  // get whose turn it is
  char turn;
  is >> turn;
  // ensure the turn we got is valid
  if (!is || (turn != 'w' && turn != 'b')) {
    throw Exception("error reading game file");
  }
  // update the game
  game.board = temp;
  game.is_white_turn = (turn == 'w');
  return is;
}

/////////////////////////////////////
// DO NOT MODIFY THIS FUNCTION!!!! //
/////////////////////////////////////
std::ostream &operator<<(std::ostream &os, const Game &game) {
  // Write the board out and then either the character 'w' or the character
  // 'b', depending on whose turn it is
  return os << game.board << (game.turn_white() ? 'w' : 'b');
}

////////////////////////
// INSTANCE FUNCTIONS //
////////////////////////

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
  // check both positions are on the board
  if (start.first < 'A' || start.first > 'H' || start.second < '1' ||
      start.second > '8') {
    throw Exception("start position is not on board");
  }

  if (end.first < 'A' || end.first > 'H' || end.second < '1' ||
      end.second > '8') {
    throw Exception("end position is not on board");
  }
  // get the piece we are trying to move
  const Piece *startPiece = board(start);
  if (startPiece == nullptr) {
    throw Exception("no piece at start position");
  }
  // ensure it is this player's turn
  if (startPiece->is_white() != is_white_turn) {
    throw Exception("piece color and turn do not match");
  }
  // check what is at the destination
  const Piece *endPiece = board(end);
  // ensure piece is not landing on your own piece
  if (endPiece != nullptr && endPiece->is_white() == startPiece->is_white()) {
    throw Exception("cannot capture own piece");
  }
  // see if the move is a capture
  bool isCap = (endPiece != nullptr);
  if (isCap && !startPiece->legal_capture_shape(start, end)) {
    throw Exception("illegal capture shape");
  }
  if (!isCap && !startPiece->legal_move_shape(start, end)) {
    throw Exception("illegal move shape");
  }
  // check if path is blocked for pieces that move in a straight line
  int colDiff = end.first - start.first;
  int rowDiff = end.second - start.second;
  if (colDiff == 0 || rowDiff == 0 || std::abs(colDiff) == std::abs(rowDiff)) {
    int colStep = 0;
    int rowStep = 0;
    if (colDiff > 0) {
      colStep = 1;
    } else if (colDiff < 0) {
      colStep = -1;
    }
    if (rowDiff > 0) {
      rowStep = 1;
    } else if (rowDiff < 0) {
      rowStep = -1;
    }
    // travel from start to end to ensure path is not blocked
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
  // test the move with a copy
  Game temp = *this;
  temp.board.move_piece(start, end);
  // check if move causes a check
  if (temp.in_check(is_white_turn)) {
    throw Exception("move exposes check");
  }
  // do the move
  board.move_piece(start, end);
  // pawn promotion
  const Piece *p = board(end);
  char type = p->to_ascii();
  if (type == 'P' && end.second == '8') {
    board.replace_piece(end, 'Q');
  }
  if (type == 'p' && end.second == '1') {
    board.replace_piece(end, 'q');
  }
  // players switch turns
  is_white_turn = !is_white_turn;
}

// START: mate functions
bool Game::in_check(const bool &white) const {

  // Get position of king
  const Position king_pos = get_king_pos(white);
  for (Occ_Const_Itr cit = board.occ.cbegin(); cit != board.occ.cend(); ++cit) {
    Position attacker_pos = cit->first;
    Piece *attacker = cit->second;

    // If not an opposing piece, continue to check next piece
    if (attacker == nullptr || attacker->is_white() == white) {
      continue;
    }

    // If the piece's legal move shape doesn't reach the king, continue to check
    // next piece
    if (!(attacker->legal_capture_shape(attacker_pos, king_pos)))
      continue;

    // Check whether the piece moves straight
    int dir_x = king_pos.first - attacker_pos.first;
    int dir_y = king_pos.second - attacker_pos.second;
    bool straight =
        (dir_x == 0) || (dir_y == 0) || (std::abs(dir_x) == std::abs(dir_y));

    // If it doesn't move straight, it can jump over pieces, so return true
    if (!straight) {
      return true;
    } else {
      int step_x = set_step_value(dir_x);
      int step_y = set_step_value(dir_y);
      Position cur = {attacker_pos.first + step_x,
                      attacker_pos.second + step_y};
      bool blocked = false;
      while (cur != king_pos) {
        if (board(cur) != nullptr) {
          blocked = true;
          break;
        }
        cur.first = cur.first + step_x;
        cur.second = cur.second + step_y;
      }
      if (!blocked) {
        return true;
      }
    }
  }

  // bool is_attacker_white = !white;

  // // Check if pawn is in diagonal above
  // int dir_py = is_attacker_white ? -1 : 1;
  // char pawn = is_attacker_white ? 'P' : 'p';
  // for (int dir_px : {-1, 1}) {
  //   if (Board::pos_on_board(king_pos.first + dir_px,
  //                           king_pos.second + dir_py)) {
  //     const Piece *p_pc =
  //         board(Position(king_pos.first + dir_px, king_pos.second + dir_py));
  //     if (p_pc) {
  //       if (p_pc->to_ascii() == pawn) {
  //         return true;
  //       }
  //     }
  //   }
  // }

  // // Check if any opposing knights at knight jump
  // const int knight_moves[8][2] = {{1, 2},   {2, 1},   {2, -1}, {1, -2},
  //                                 {-1, -2}, {-2, -1}, {-2, 1}, {-1, 2}};
  // char knight = is_attacker_white ? 'N' : 'n';
  // for (int i = 0; i < 8; i++) {
  //   int nx = king_pos.first + knight_moves[i][0];
  //   int ny = king_pos.second + knight_moves[i][1];
  //   if (Board::pos_on_board(nx, ny)) {
  //     const Piece *n_pc = board(Position(nx, ny));
  //     if (n_pc) {
  //       if (n_pc->to_ascii() == knight) {
  //         return true;
  //       }
  //     }
  //   }
  // }

  // // Check sliding pieces
  // const int directions[8][2] = {{1, 0}, {-1, 0}, {0, 1},  {0, -1},
  //                               {1, 1}, {1, -1}, {-1, 1}, {-1, -1}};
  // for (int i = 0; i < 8; i++) {
  //   if (is_sliding_check(king_pos, directions[i][0], directions[i][1],
  //                        is_attacker_white)) {
  //     return true;
  //   }
  // }

  // // Check for adjacent king
  // char opp_king = is_attacker_white ? 'K' : 'k';
  // for (int dir_kx : {-1, 0, 1}) {
  //   for (int dir_ky : {-1, 0, 1}) {
  //     if (dir_kx == 0 && dir_ky == 0) {
  //       continue;
  //     }
  //     int kx = king_pos.first + dir_kx;
  //     int ky = king_pos.second + dir_ky;
  //     if (Board::pos_on_board(kx, ky)) {
  //       const Piece *k_pc = board(Position(kx, ky));
  //       if (k_pc) {
  //         if (k_pc->to_ascii() == opp_king) {
  //           return true;
  //         }
  //       }
  //     }
  //   }
  // }

  // return false;
}

int Game::set_step_value(int dir) const {
  if (dir > 0) {
    return 1;
  } else if (dir < 0) {
    return -1;
  } else {
    return 0;
  }
}

Position Game::get_king_pos(const bool &white) const {
  for (Occ_Const_Itr cit = board.occ.cbegin(); cit != board.occ.cend(); ++cit) {
    char pc = cit->second->to_ascii();
    if (pc == 'K' && white) {
      return cit->first;
    } else if (pc == 'k' && !white) {
      return cit->first;
    }
  }

  // Returned when not found, although this should never happen
  return Position('A', '9');
}

bool Game::is_sliding_check(const Position &start, int dir_x, int dir_y,
                            bool is_attacker_white) const {
  char rook = is_attacker_white ? 'R' : 'r';
  char queen = is_attacker_white ? 'Q' : 'q';
  char bishop = is_attacker_white ? 'B' : 'b';

  char x = start.first + dir_x;
  char y = start.second + dir_y;
  while (Board::pos_on_board(x, y)) {
    Piece const *pc = board(Position(x, y));
    if (pc != nullptr) {
      if (pc->is_white() == is_attacker_white) {
        char pc_char = pc->to_ascii();
        if (dir_x == 0 || dir_y == 0) {
          // Must be rook or queen to check, else a block
          return (pc_char == rook || pc_char == queen);
        } else {
          // Must be bishop or queen, else a block
          return (pc_char == bishop || pc_char == queen);
        }
      }
      // Some blocking piece
      return false;
    }
    x += dir_x;
    y += dir_y;
  }
  // Nothing in the way
  return false;
}
// END: make move

// START: mate functions
bool Game::in_mate(const bool &white) const {
  return (in_check(white) && !has_legal_moves(white));
}

bool Game::in_stalemate(const bool &white) const {
  return (!in_check(white) && !has_legal_moves(white));
}

bool Game::has_legal_moves(const bool &white) const {
  for (Occ_Const_Itr cit = board.occ.cbegin(); cit != board.occ.cend(); ++cit) {
    const Position &start = cit->first;
    const Piece *pc = cit->second;

    // Check all possible moves by all pieces belonging to player
    if (pc->is_white() == white) {
      for (Board::iterator bit = board.begin(); bit != board.end(); ++bit) {
        Position end = *bit;
        // Skip start and end being the same
        if (start == end) {
          continue;
        }
        try {
          // See if a move works
          Game temp = *this;
          temp.is_white_turn = white;
          temp.make_move(start, end);

          // Move works!
          return true;
        } catch (const Exception &e) {
          // If it doesn't work, try the next move
          continue;
        }
      }
    }
  }
  return false;
}
// END: mate functions

int Game::point_value(const bool &white) const {

  int points = 0;

  for (Occ_Const_Itr cit = board.occ.cbegin(); cit != board.occ.cend(); ++cit) {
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
} // namespace Chess
