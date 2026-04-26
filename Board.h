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

namespace Chess {

class Board {

public:
  class iterator {

  public:
    iterator(char c, char r) : col(c), row(r) {}

    // Dereference
    Position operator*() const { return Position(col, row); }

    // Prefix overload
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

    // post fix overload
    iterator operator++(int) {
      iterator tmp = *this;
      ++(*this);
      return tmp;
    }

    // overload == for !=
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

  void move_piece(const Position &start, const Position &end);

  void replace_piece(const Position &position, const char &piece_designator);

  // Displays the board by printing it to stdout
  void display() const;

  // Returns true if the board has the right number of kings on it
  bool has_valid_kings() const;

  // so that Game can access private board field
  friend class Game;

  // first square on baord is A1
  iterator begin() const { return iterator('A', '1'); }

  // one past the board is A9
  iterator end() const { return iterator('A', '9'); }

  // Board destructor
  ~Board() {
    for (std::map<Position, Piece *>::iterator it = occ.begin();
         it != occ.end(); ++it) {
      delete it->second;
    }
  }

  // Board copy constructor
  Board(const Board &other);

  // copy assignment overload
  Board &operator=(const Board &other);

private:
  // The sparse map storing the pieces, keyed off locations
  std::map<Position, Piece *> occ;

  // Write the board state to an output stream
  friend std::ostream &operator<<(std::ostream &os, const Board &board);
};
} // namespace Chess
#endif // BOARD_H
