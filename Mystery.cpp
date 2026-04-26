#include "Mystery.h"
#include <cmath>

// do not include as part of final submission
namespace Chess {
bool Mystery::legal_move_shape(const Position &start,
                               const Position &end) const {
  int dc = std::abs(end.first - start.first);
  int dr = std::abs(end.second - start.second);

  return (dc == 3 && dr == 2) || (dc == 2 && dr == 3);
}
} // namespace Chess
