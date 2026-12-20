#ifndef UCI_H
#define UCI_H

#include <stdint.h>
#include "chessboard.h"

typedef struct GoParams {
  int64_t wtime;       // White's remaining time in milliseconds
  int64_t btime;       // Black's remaining time in milliseconds
  int64_t winc;        // White's increment per move in milliseconds
  int64_t binc;        // Black's increment per move in milliseconds
  int     movestogo;   // Number of moves until the next time control
  int64_t movetime;    // Time to spend on this move in milliseconds
  int depth;           // Search depth
  uint64_t nodes;      // Maximum number of nodes to search
  int     mate;        // Search for a mate in 'mate' moves
  bool     infinite;   // Search indefinitely until stopped
} GoParams;

#endif // UCI_H