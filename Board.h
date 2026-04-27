// Team Members: Jishnu Mehta (jmehta8), Pavan Nathani (pnathan3), Gordon Lee
// (glee97)

#ifndef BOARD_H
#define BOARD_H

#include "Bishop.h"
#include "King.h"
#include "Knight.h"
#include "Mystery.h"
#include "Pawn.h"
#include "Piece.h"
#include "Queen.h"
#include "Rook.h"
#include <iostream>
#include <map>
#include <stdexcept>

namespace Chess {
// Defining iterator aliases to be used throughout the program
using Occ_Itr = std::map<Position, Piece *>::iterator;
using Occ_Const_Itr = std::map<Position, Piece *>::const_iterator;

class Board {

public:
  // Iterator that goes over every square in the board
  class iterator {

  public:
    // Constructor
    iterator(char c, char r) : col(c), row(r) {}

    // Dereference
    Position operator*() const { return Position(col, row); }

    // Preincrement overload
    iterator &operator++() {
      if (col < 'H') {
        col++;
      }

      else {
        col = 'A';
        row++;
      }
      return *this;
    }

    // Postincrement overload
    iterator operator++(int) {
      iterator tmp = *this;
      ++(*this);
      return tmp;
    }

    
    // Overload == for !=
    bool operator==(const iterator &other) const {
      bool verdict = (col == other.col) && (row == other.row);
      return verdict;
    }

    //!+ overload
    bool operator!=(const iterator &other) const { return !(*this == other); }

  private:
    char col;
    char row;
  };

  // Throughout, we will be accessing board positions using Position defined in
  // Piece.h. The assumption is that the first value is the column with values
  // in
  // {'A','B','C','D','E','F','G','H'} (all caps)
  // and the second is the row, with values in {'1','2','3','4','5','6','7','8'}
  // Default constructor
  Board();

  // Returns a const pointer to the piece at a prescribed location if it exists,
  // or nullptr if there is nothing there.
  const Piece *operator()(const Position &position) const;

  // Attempts to add a new piece with the specified designator, at the given
  // position. Throw exception for the following cases:
  // -- the designator is invalid, throw exception with error message "invalid
  // designator"
  // -- the specified position is not on the board, throw exception with error
  // message "invalid position"
  // -- if the specified position is occupied, throw exception with error
  // message "position is occupied"
  void add_piece(const Position &position, const char &piece_designator);

  // add_piece: helper function to move pieces
  void move_piece(const Position &start, const Position &end);

  // add_piece: helper function to replace piece
  void replace_piece(const Position &position, const char &piece_designator);

  // Displays the board by printing it to stdout
  void display() const;

  // Returns true if the board has the right number of kings on it
  bool has_valid_kings() const;

  // so that Game can access private board field
  friend class Game;

  // First square on board is A1
  iterator begin() const { return iterator('A', '1'); }

  // One past the board is A9
  iterator end() const { return iterator('A', '9'); }

  // Board destructor
  ~Board() {
    for (Occ_Itr it = occ.begin(); it != occ.end(); ++it) {
      delete it->second;
    }
  }

  // Board copy constructor
  Board(const Board &other);

  // Copy assignment overload
  Board &operator=(const Board &other);

private:
  // The sparse map storing the pieces, keyed off locations
  std::map<Position, Piece *> occ;

  // General helper that checks whether a piece is on the board
  static bool pos_on_board(char x, char y);

  // Write the board state to an output stream
  friend std::ostream &operator<<(std::ostream &os, const Board &board);
};
} // namespace Chess
#endif // BOARD_H
