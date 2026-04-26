// Team Members: Jishnu Mehta (jmehta8), Pavan Nathani (pnathan3), Gordon Lee
// (glee97)

#include "King.h"
#include <cmath>

namespace Chess {
bool King::legal_move_shape(const Position &start, const Position &end) const {
  int x_diff = std::abs(start.first - end.first);
  int y_diff = std::abs(start.second - end.second);
  if (x_diff <= 1 && y_diff <= 1) {
    return true;
  }
  return false;
}
} // namespace Chess
