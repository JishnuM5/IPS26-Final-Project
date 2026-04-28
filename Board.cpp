// Team Members: Jishnu Mehta (jmehta8), Pavan Nathani (pnathan3), Gordon Lee
// (glee97)

#include <iostream>
#include <map>
#include <utility>
#ifndef _WIN32
#endif // !_WIN32
#include "Board.h"
#include "CreatePiece.h"
#include "Exceptions.h"
#include "Terminal.h"

namespace Chess {
/////////////////////////////////////
// DO NOT MODIFY THIS FUNCTION!!!! //
/////////////////////////////////////
Board::Board() {}

//////////////////////////////////////////
// CONSTRUCTORS, DESTRUCTORS, OPERATORS //
//////////////////////////////////////////

const Piece *Board::operator()(const Position &position) const {
  Occ_Const_Itr it = occ.find(position);
  if (it != occ.end()) {
    return it->second;
  }
  return nullptr;
}

/////////////////////////////////////
// DO NOT MODIFY THIS FUNCTION!!!! //
/////////////////////////////////////
std::ostream &operator<<(std::ostream &os, const Board &board) {
  for (char r = '8'; r >= '1'; r--) {
    for (char c = 'A'; c <= 'H'; c++) {
      const Piece *piece = board(Position(c, r));
      if (piece) {
        os << piece->to_ascii();
      } else {
        os << '-';
      }
    }
    os << std::endl;
  }
  return os;
}

Board::Board(const Board &other) {
  for (Occ_Const_Itr it = other.occ.cbegin(); it != other.occ.cend(); ++it) {
    if (it->second != nullptr) {
      occ[it->first] = create_piece(it->second->to_ascii());
    }
  }
}

Board &Board::operator=(const Board &other) {
  if (this != &other) {
    for (Occ_Itr it = occ.begin(); it != occ.end(); ++it) {
      delete it->second;
    }

    occ.clear();

    for (Occ_Const_Itr it = other.occ.cbegin(); it != other.occ.cend(); ++it) {
      // begin collab w/ chatGPT 5.2
      // pavan was struggling identifying the framework to perform a deep copy
      if (it->second != nullptr) {
        occ[it->first] = create_piece(it->second->to_ascii());
        // end collab w/ chatGPT 5.2
      }
    }
  }
  return *this;
}

////////////////////////
// INSTANCE FUNCTIONS //
////////////////////////

// START: add piece
void Board::add_piece(const Position &position, const char &piece_designator) {
  char c = piece_designator;
  char col = position.first;
  char row = position.second;

  // throw invalid designator error
  if (!(c == 'K' || c == 'k' || c == 'Q' || c == 'q' || c == 'B' || c == 'b' ||
        c == 'N' || c == 'n' || c == 'R' || c == 'r' || c == 'P' || c == 'p' ||
        c == 'M' || c == 'm')) {
    throw Exception("invalid designator");
  }

  // throw invalid position error
  if (!pos_on_board(col, row)) {
    throw Exception("invalid position");
  }

  // throw occupied error
  for (Occ_Const_Itr it = occ.cbegin(); it != occ.cend(); ++it) {
    if (col == it->first.first && row == it->first.second) {
      throw Exception("position is occupied");
    }
  }

  occ[position] = create_piece(piece_designator);
}

void Board::move_piece(const Position &fromPos, const Position &toPos) {
  // piece we are moving
  Piece *moving = occ[fromPos];
  // if something is at the destination, remove it
  if (occ.find(toPos) != occ.end()) {
    delete occ[toPos];
    occ.erase(toPos);
  }
  // place the piece at the new position
  occ[toPos] = moving;
  // remove the piece from the old position
  occ.erase(fromPos);
}

void Board::replace_piece(const Position &position,
                          const char &piece_designator) {
  // if there is a piece at the given position, remove it
  Occ_Itr it = occ.find(position);
  if (it != occ.end()) {
    delete it->second;
    occ.erase(it);
  }
  // make the new piece and put it on this square
  Piece *newPiece = create_piece(piece_designator);
  occ[position] = newPiece;
}
// END: add_piece

void Board::display() const {
  // labels at the top of the board
  std::cout << "    A B C D E F G H" << std::endl;
  std::cout << "  +-----------------+" << std::endl;
  // iterate from the top row down
  for (char row = '8'; row >= '1'; row--) {
    std::cout << row << " | ";
    // check each square in this row
    for (char col = 'A'; col <= 'H'; col++) {
      const Piece *p = (*this)(Position(col, row));
      // decide if square is light or dark
      bool light = (row + col - 'A') % 2 == 1;
      Terminal::color_bg(light ? Terminal::WHITE : Terminal::BLUE);
      // print it if the square contains a piece
      if (p != nullptr) {
        std::cout << p->to_unicode() << " ";
        Terminal::set_default();
      } else {
        // leave blank if square is empty
        std::cout << "  ";
        Terminal::set_default();
      }
    }
    // print the row number again on the right
    std::cout << "| " << row << std::endl;
  }
  // bottom border
  std::cout << "  +-----------------+" << std::endl;
  std::cout << "    A B C D E F G H" << std::endl;
}

bool Board::has_valid_kings() const {
  int white_king_count = 0;
  int black_king_count = 0;
  for (std::map<std::pair<char, char>, Piece *>::const_iterator it =
           occ.begin();
       it != occ.end(); ++it) {
    if (it->second) {
      switch (it->second->to_ascii()) {
      case 'K':
        white_king_count++;
        break;
      case 'k':
        black_king_count++;
        break;
      }
    }
  }
  return (white_king_count == 1) && (black_king_count == 1);
}

//////////////////////
// STATIC FUNCTIONS //
//////////////////////

bool Board::pos_on_board(char x, char y) {
  return x >= 'A' && x <= 'H' && y >= '1' && y <= '8';
}

} // namespace Chess
