#include <iostream>
#include <map>
#include <utility>
#ifndef _WIN32
#include "Terminal.h"
#endif // !_WIN32
#include "Board.h"
#include "CreatePiece.h"
#include "Exceptions.h"

namespace Chess {
/////////////////////////////////////
// DO NOT MODIFY THIS FUNCTION!!!! //
/////////////////////////////////////
Board::Board() {}

const Piece *Board::operator()(const Position &position) const {
  std::map<Position, Piece *>::const_iterator it = occ.find(position);
  if (it != occ.end()) {
    return it->second;
  }
  return nullptr;
}

void Board::add_piece(const Position &position, const char &piece_designator) {
  /////////////////////////
  // [REPLACE THIS STUB] //
  /////////////////////////

  //claim piece's identity
  char c = piece_designator.to_ascii();
  
  //throw invalid designator error
  if (!(c == 'K' || c == 'k' || c == 'Q' || c == 'q' || c == 'B' || c == 'b' || c == 'N' || 
    c == 'n' || c == 'R' || c == 'r' || c == 'P' || c == 'p' || c == 'M' || c == 'm')) {
      throw Chess::Exception("invalid designator");
    }
  
  //throw invalid position error

  char col = position->first;
  char row = position->second;

if (!(col >= 'A' && col <= 'H' && row >= '1' && row <= '8')) {
    throw Chess::Exception("invalid position");
}
  
  //throw occupied error

  for(std::map<Position, Piece*>::iterator it = occ.begin(); it != occ.end(); ++it) {
    if (col == it->first.first && row == it->first.second) {
      throw Chess::Exception("position is occupied");
    }
  }



  occ[position] = create_piece(piece_designator);

}

// Helper function to move piece
void Board::move_piece(const Position &fromPos, const Position &toPos) {
  Piece *moving = occ[fromPos];
  if (occ.find(toPos) != occ.end()) {
    delete occ[toPos];
    occ.erase(toPos);
  }
  occ[toPos] = moving;
  occ.erase(fromPos);
}

// Helper function to replace piece
void Board::replace_piece(const Position &position, const char &piece_designator) {
  std::map<Position, Piece *>::iterator it = occ.find(position);
  if (it != occ.end()) {
    delete it->second;
    occ.erase(it);
  }
  Piece *newPiece = create_piece(piece_designator);
  occ[position] = newPiece;
}

void Board::display() const { std::cout << *this; }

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
} // namespace Chess
