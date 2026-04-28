// Team Members: Jishnu Mehta (jmehta8), Pavan Nathani (pnathan3), Gordon Lee
// (glee97)

#ifndef GAME_H
#define GAME_H

#include "Board.h"
#include "Exceptions.h"
#include "Piece.h"
#include <iostream>

namespace Chess {

class Game {

public:
  // This default constructor initializes a board with the standard
  // piece positions, and sets the state to white's turn
  Game();

  // Returns true if it is white's turn
  /////////////////////////////////////
  // DO NOT MODIFY THIS FUNCTION!!!! //
  /////////////////////////////////////
  bool turn_white() const { return is_white_turn; }

  /////////////////////////////////////
  // DO NOT MODIFY THIS FUNCTION!!!! //
  /////////////////////////////////////
  // Displays the game by printing it to stdout
  void display() const { board.display(); }

  /////////////////////////////////////
  // DO NOT MODIFY THIS FUNCTION!!!! //
  /////////////////////////////////////
  // Checks if the game is valid
  bool is_valid_game() const { return board.has_valid_kings(); }

  // Attempts to make a move. If successful, the move is made and
  // the turn is switched white <-> black. Otherwise, an exception is thrown
  void make_move(const Position &start, const Position &end);

  // Returns true if the designated player is in check
  bool in_check(const bool &white) const;

  // Returns true if the designated player is in mate
  bool in_mate(const bool &white) const;

  // Returns true if the designated player is in mate
  bool in_stalemate(const bool &white) const;

  // Return the total material point value of the designated player
  int point_value(const bool &white) const;

private:
  // The board
  Board board;

  // Is it white's turn?
  bool is_white_turn;

  int set_step_value(int dir) const;

  // in_check: helper that gets the position of the king
  Position get_king_pos(const bool &white) const;

  // in_check: helper that checks whether a sliding piece is checking the king
  // in a given direction
  bool is_sliding_check(const Position &start, int dir_x, int dir_y,
                        bool white_attack) const;

  // in_mate/in_stalemate: helper that checks whether the player has any legal
  // moves left
  bool has_legal_moves(const bool &white) const;

  // Writes the board out to a stream
  friend std::ostream &operator<<(std::ostream &os, const Game &game);

  // Reads the board in from a stream
  friend std::istream &operator>>(std::istream &is, Game &game);
};
} // namespace Chess
#endif // GAME_H
