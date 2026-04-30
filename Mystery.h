///////////////////////////////////
// IT IS OK TO MODIFY THIS FILE, //
// YOU WON'T HAND IT IN!!!!!     //
///////////////////////////////////
#ifndef MYSTERY_H
#define MYSTERY_H
#include <cstdlib>

#include "Piece.h"

namespace Chess {
class Mystery : public Piece {

public:
  bool legal_move_shape(const Position &start,
                        const Position &end) const override {
    int dc = std::abs(end.first - start.first);
    int dr = std::abs(end.second - start.second);
    return (dc == 3 && dr == 2) || (dc == 2 && dr == 3);
  }

  char to_ascii() const override { return is_white() ? 'M' : 'm'; }

  std::string to_unicode() const override {
    return is_white() ? "\u2687" : "\u2689";
  }

private:
  Mystery(bool is_white) : Piece(is_white) {}

  friend Piece *create_piece(const char &piece_designator);
};
} // namespace Chess
#endif // MYSTERY_H
