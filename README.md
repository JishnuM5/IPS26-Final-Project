**Team Members: Jishnu Mehta (jmehta8), Pavan Nathani (pnathan3), Gordon Lee (glee97)** 

## CS220 Final Project: Development Plan

| Task | Difficulty (1-5) | Dependencies | Owner | Due Date | Status |
|---|---|---|---|---|---|
| Set up repo | 1 | N/A | Pavan | 15 April | Done |
| UML diagram | 1 | N/A | Gordon | 19 April | In Progress |
| Implement Board add_piece function | 2 | None | Pavan | 19 April | Not Started |
| Override Board operator() | 2 | None | Jishnu | 20 April | Not Started |
| Implement Board has_valid_kings | 3 | Board operator() (to know which pieces are on the board) | Gordon | 21 April | Not Started |
| A board to_string() helper function | 2 | 21 April | Jishnu | operator() | Not Started
| Board extraction operator (file I/O) | 3 | Board operator() (to know where pieces are) | Jishnu | 22 April | Not Started |
| Implement Board display() function | 3 | Board operator() to know where pieces are | Jishnu | 22 April | Not Started |
| Implement king file | 2 | None | Jishnu | 22 April | Not Started |
| Implement queen file | 3 | None | Jishnu | 22 April | Not Started |
| Implement rook file | 2 | None | Jishnu | 22 April | Not Started |
| Implement knight file | 4 | None | Pavan | 22 April | Not Started |
| Implement bishop file | 3 | None | Gordon | 22 April | Not Started |
| Implement mystery file | 4 | None | Pavan | 23 April | Not Started |
| Implement pawn file and legal_capture_shape | 3 | None | Gordon | 22 April | Not Started |
| Implement is_valid_game | 3 | Board, all pieces | Gordon | 23 April | Not Started |
| Implement pawn promotion in make_move | 2 | Pawn, Board operator() | Gordon | 24 April | Not Started |
| Implement in_check in Game | 5 | Board structure, all pieces and board structure | Jishnu | 24 April | Not Started |
| Implement make_move in Game | 5 | in_check, all pieces and board structure | Gordon | 25 April | Not Started |
| Implement in_mate in Game | 3 | in_check, make_move, board structure (especially operator())| Jishnu | 24 April | Not Started |
| Implement game insertion/extraction operators | 2 | Board structure, other Game functions (especially make move) for simulating game | Gordon | 24 April | Not started
| Implement in_stalemate in Game | 3 | in_check, make_move, board structure (especially operator()) | Jishnu | 25 April | Not Started |
| Implement point_value in Game | 2 | Board operator() | Pavan | 25 April | Not Started |
| Exception handling in main.cpp (L and M commands) | 4 | Game file, all piece pieces, Board file (especially operator>>) | Everybody | 25 April | Not Started |
| Memory leak checks | 2 | All implementation done | Everyone | 26 April | Not Started |
| Test and debug respective functions | 3 | All implementation done | Everyone | 26 April | Not Started |
| README + git log + submission prep | 1 | Everything must be complete for submission prep | 26 April | TBD | Not Started | 

During testing, each function should:
* Successfully run without memory leaks
* Handle all edge cases/errors outlined in the documentation