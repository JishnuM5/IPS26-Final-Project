// Team Members: Jishnu Mehta (jmehta8), Pavan Nathani (pnathan3), Gordon Lee
// (glee97)

#include "Pawn.h"
#include <cmath>

namespace Chess {
bool Pawn::legal_move_shape(const Position &start, const Position &end) const {
  int colDiff = end.first - start.first;
  int rowDiff = end.second - start.second;
  // pawns move straight forward, so column does not change
  if (colDiff != 0) {
    return false;
  }
  // white moves up the board. black moves down the board
  int direction;
  if (is_white()) {
    direction = 1;
  } else {
    direction = -1;
  }
  // move forward one step
  if (rowDiff == direction) {
    return true;
  }
  // move forward two steps from starting row
  if ((is_white() && start.second == '2' && rowDiff == 2 * direction) ||
      (!is_white() && start.second == '7' && rowDiff == 2 * direction)) {
    return true;
  }
  return false;
}

bool Pawn::legal_capture_shape(const Position &start,
                               const Position &end) const {
  int colDiff = end.first - start.first;
  int rowDiff = end.second - start.second;
  // diagonal capture by one square
  if (is_white()) {
    return ((std::abs(colDiff) == 1) && (rowDiff == 1));
  }
  return ((std::abs(colDiff) == 1) && (rowDiff == -1));
}
} // namespace Chess
