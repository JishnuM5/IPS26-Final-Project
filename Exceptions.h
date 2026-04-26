// Team Members: Jishnu Mehta (jmehta8), Pavan Nathani (pnathan3), Gordon Lee
// (glee97)

#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H

#include <exception>
#include <sstream>
#include <string>
#include <utility>

namespace Chess {
// This class describes the general class of exceptions that can be thrown
// within the Chess program
class Exception : public std::exception {
protected:
  std::string _message;

public:
  Exception(void) : _message("") {}
  Exception(const std::string &message) : _message(message) {}
  const char *what(void) const noexcept { return _message.c_str(); }
};
} // namespace Chess
#endif // EXCEPTIONS_H
