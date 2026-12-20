#include <stdio.h>
#include <stdlib.h>

#include "chessboard.h"
#include "play_chess.h"
#include "transposition_table.h"
#include "utils.h"

int main(void) {
  ChessColor winner;
  bool draw;
  int config;

  init_zobrist_hashes();
  clear_transposition_table();

  printf("Choose a game configuration:\n");
  printf("1. AI vs Human\n");
  printf("2. Human vs Human\n");
  printf("3. AI vs AI\n");
  printf("Enter your choice (1-3): ");

  if (scanf("%d", &config) != 1) {
    fprintf(stderr, "Invalid choice\n");
    return EXIT_FAILURE;
  }

  switch (config) {
  case 1:
    play_chess(&winner, &draw, get_ai_move, get_human_move);
    break;
  case 2:
    play_chess(&winner, &draw, get_human_move, get_human_move);
    break;
  case 3:
    play_chess(&winner, &draw, get_ai_move, get_ai_move);
    break;
  default:
    fprintf(stderr, "Invalid choice\n");
    return EXIT_FAILURE;
  }

  if (!draw) {
    printf("The winner is %s\n",
           (winner == CHESS_BLACK) ? "CHESS_BLACK" : "CHESS_WHITE");
  } else {
    printf("It's a draw");
  }
  return EXIT_SUCCESS;
}
