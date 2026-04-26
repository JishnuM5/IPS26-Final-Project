// Team Members: Jishnu Mehta (jmehta8), Pavan Nathani (pnathan3), Gordon Lee
// (glee97)

#include "Queen.h"
#include <cmath>

namespace Chess {
bool Queen::legal_move_shape(const Position &start, const Position &end) const {
  int x_diff = std::abs(start.first - end.first);
  int y_diff = std::abs(start.second - end.second);

  if (x_diff != 0) {
    if (y_diff != 0 && y_diff != x_diff) {
      return false;
    }
  }
  return true;
}
} // namespace Chess
