/////////////////////////////////
// DO NOT MODIFY THIS FILE!!!! //
/////////////////////////////////
#ifndef CREATE_PIECE_H
#define CREATE_PIECE_H

#include "pieces/Piece.h"

namespace Chess {
// This function returns a pointer to a piece of the specified type
// The piece designator should be one of:
//	'K': white king
//	'k': black king
//	'Q': white queen
//	'q': black queen
//	'B': white bishop
//	'b': black bishop
//	'N': white knight
//	'n': black knight
//	'R': white rook
//	'r': black rook
//	'P': white pawn
//	'p': black pawn
//	'M': white mystery piece
//	'm': black mystery piece
Piece *create_piece(const char &piece_designator);
} // namespace Chess
#endif // CREATE_PIECE_H
