// Team Members: Jishnu Mehta (jmehta8), Pavan Nathani (pnathan3), Gordon Lee
// (glee97)

#include "Rook.h"

namespace Chess {
bool Rook::legal_move_shape(const Position &start, const Position &end) const {
  int x_diff = start.first - end.first;
  int y_diff = start.second - end.second;
  if (x_diff != 0 && y_diff != 0) {
    return false;
  }
  return true;
}
} // namespace Chess
