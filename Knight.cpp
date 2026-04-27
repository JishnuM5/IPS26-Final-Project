// Team Members: Jishnu Mehta (jmehta8), Pavan Nathani (pnathan3), Gordon Lee
// (glee97)

#include "Knight.h"

namespace Chess {
bool Knight::legal_move_shape(const Position &start,
                              const Position &end) const {
  char sc = start.first;
  char sr = start.second;
  char ec = end.first;
  char er = end.second;

  // check +2 in either direction and +1 in the remaining direction (legal
  // knight move)
  if ( (((ec - sc == 2) || (ec - sc == -2)) &&
          ((er - sr == 1) || (er - sr == -1))) ||
      (((er - sr == 2) || (er - sr == -2)) &&
          ((ec - sc == 1) || (ec - sc == -1))) ) {
    return true;
  }
  return false;
}
} // namespace Chess
