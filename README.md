**Team Members: Jishnu Mehta (jmehta8), Pavan Nathani (pnathan3), Gordon Lee (glee97)** 

## CS220 Final Project: Development Plan

| Task | Difficulty (1-5) | Dependencies | Owner | Due Date | Status |
|---|---|---|---|---|---|
| Set up repo | 1 | N/A | Pavan | 15 April | Done |
| UML diagram | 1 | N/A | Gordon | 19 April | Done |
| Implement Board add_piece function | 2 | None | Pavan | 19 April | Done |
| Override Board operator() | 2 | None | Jishnu | 20 April | Done |
| Implement Board display() function | 3 | None | Jishnu | 22 April | Done |
| Implement Board iterator | 4 | None | Pavan | 22 April | Done |
| Implement king file | 2 | None | Jishnu | 22 April | Done |
| Implement queen file | 3 | None | Jishnu | 22 April | Done |
| Implement rook file | 2 | None | Jishnu | 22 April | Done |
| Implement knight file | 4 | None | Pavan | 22 April | Done |
| Implement bishop file | 3 | None | Jishnu | 22 April | Done |
| Implement pawn file and legal_capture_shape | 3 | None | Gordon | 22 April | Done |
| Implement pawn promotion in make_move | 2 | Pawn, Board operator() | Gordon | 24 April | Done |
| Implement in_check in Game | 5 | Board structure, all pieces and board structure | Jishnu | 24 April | Done |
| Implement make_move in Game | 5 | in_check, all pieces and board structure | Gordon | 25 April | Done |
| Implement in_mate in Game | 3 | in_check, make_move, board structure (especially operator())| Jishnu | 24 April | Done |
| Implement game insertion/extraction operators | 2 | Board structure, other Game functions (especially make move) for simulating game | Gordon | 24 April | Done |
| Implement in_stalemate in Game | 3 | in_check, make_move, board structure (especially operator()) | Jishnu | 25 April | Done |
| Implement point_value in Game | 2 | Board operator() | Pavan | 25 April | Done |
| Exception handling in main.cpp (L and M commands) | 4 | Game file, all piece pieces, Board file (especially operator>>) | Everybody | 25 April | Done |
| Memory leak checks | 2 | All implementation done | Everyone | 26 April | Done |
| Test and debug respective functions | 3 | All implementation done | Everyone | 26 April | Done |
| README + git log + submission prep | 1 | Everything must be complete for submission prep | Jishnu | 26 April | Done | 

During testing, each function should:
* Successfully run without memory leaks
* Handle all edge cases/errors outlined in the documentation

### Note
There are commits, according to `git log`, that are by from a `users.noreply.github.com`. These may have less than 6 commits. If you look at commits that actually come from our accounts, you shall see that all users have more than 6 commits (in fact, we all have about 20 each).