#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "chessboard.h"
#include "fen.h"
#include "legal_move.h"
#include "perft.h"
#include "render_tui.h"
#include "transposition_table.h"
#include "utils.h"
#include "minmax.h"


#define BUFFER_SIZE 256
#define ENGINE_NAME "aicr-engine version 0.1"
#define AUTHOR_NAME "Ifede Assogba"
#define SKIP_SPACES(ptr)                                                       \
  while (*(ptr) == ' ')                                                        \
  (ptr)++

#define IF_CMD(cmd, str, body)                                                 \
  if (strcmp(cmd, str) == 0) {                                                 \
    body return;                                                               \
  }

#define SHOW_BOARD 1

void read_input(char *buffer, size_t size) {
  if (fgets(buffer, size, stdin) == NULL) {
    fprintf(stderr, "Error reading input\n");
    exit(EXIT_FAILURE);
  }
}

void print_help() {
  printf("Available commands:\n");
  printf("  help - Show this help message\n");
  printf("  quit - Exit the UCI loop\n");
}

void uci_init() {
  printf("id name %s\n", ENGINE_NAME);
  printf("id author %s\n", AUTHOR_NAME);
  // TODO: Add options here
  printf("uciok\n");
  // TODO: Find a way to start initialization of the engine in a separate thread
}

void readiness() { printf("readyok\n"); }

void new_game(ChessBoard *board) {
  init_board(board);
  clear_transposition_table();
}

bool load_position(const char **position, ChessBoard *board) {
  if (strncmp(*position, "startpos", 8) == 0) {
    new_game(board);
    *position += 8; // Move the pointer past "startpos"
    SKIP_SPACES(*position);
  }

  if (**position == '\0' || **position == '\n') {
    return true; // No moves to process
  } else if (strncmp(*position, "moves", 5) == 0) {
    new_game(board);
    char *cursor = (char *)*position + 5; // Move the pointer past "moves"
    SKIP_SPACES(cursor);

    while (*cursor != '\0' && *cursor != '\n') {
      char move_str[6];

      if (sscanf(cursor, "%5s", move_str) != 1) {
        fprintf(stderr, "Invalid move format\n");
        return false;
      }

      Move move = string_to_move(move_str);
      if (!is_legal_move(board, move.src, move.dest)) {
        fprintf(stderr, "Illegal move: %s\n", move_str);
        return false;
      }
      make_move(board, move.src, move.dest);

      cursor += strlen(move_str);
      SKIP_SPACES(cursor);
    }
    return true;
  } else if (strncmp(*position, "fen", 3) == 0) {
    *position += 3; // Move the pointer past "fen"
    SKIP_SPACES(*position);
    /* int fen_length = strlen(*position) - 5; // Length of the FEN string
    if (fen_length <= 0 || fen_length >= BUFFER_SIZE) {
      fprintf(stderr, "Invalid FEN string length\n");
      return false;
    }
    strncpy(fen_str, position + 4, fen_length); 
    fen_str[fen_length] = '\0'; // Null-terminate the FEN string */
    fen_loads_shift(board, position);
    printf("Loaded FEN position: %s\n", *position);
    return true;
  } else {
    fprintf(stderr, "Invalid position command\n");
    return false;
  }
}

void go(ChessBoard *board, char *go_params) {
  if (go_params == NULL || strlen(go_params) == 0) {
    // No parameters, just make a move
    // TODO: Implement the engine's move calculation and make a move
    printf("bestmove e2e4\n"); // Placeholder for the best move
  } else if (strncmp(go_params, "position", 8) == 0) {
    // make load_position and fen permissive about the end of the string
    go_params += 8; // Skip "position"
    SKIP_SPACES(go_params);
    load_position((const char **)&go_params, board);
    printf("Remaining go parameters: %s\n", go_params);
  } else if (strncmp(go_params, "depth", 5) == 0) {
    unsigned int depth;
    char *depth_str = go_params + 5; // Skip "depth"
    SKIP_SPACES(depth_str);
    if (sscanf(depth_str, "%u", &depth) != 1 || depth <= 0) {
      fprintf(stderr, "Invalid depth value\n");
      return;
    }
    Move best_move;
    //! Three fold repetition ignored for now
    minmax_ab(board, board->meta.turn, board->meta.turn, &best_move, depth, -INFINITY, INFINITY, NULL); // add nb_visited_nodes;
    char move_str[6];
    move_to_string(best_move, move_str);
    printf("bestmove %s\n", move_str);
  } else if (strncmp(go_params, "perft", 5) == 0) {
    int depth;
    if (sscanf(go_params, "perft %d", &depth) != 1 || depth <= 0) {
      fprintf(stderr, "Invalid perft depth\n");
      return;
    }
    int nodes = perft(board, depth);
    printf("perft %d: %d nodes\n", depth, nodes);
  } else {
    fprintf(stderr, "Unknown go parameters: %s\n", go_params);
  }
}

void process_command(char *command, bool *is_running, ChessBoard *board) {
  // Quit command
  IF_CMD(command, "quit\n", *is_running = false;)

  // Help command
  IF_CMD(command, "help\n", print_help();)

  // UCI start command
  IF_CMD(command, "uci\n", uci_init();)

  // Ready command
  IF_CMD(command, "isready\n", readiness();)

  // New game command
  IF_CMD(command, "ucinewgame\n", new_game(board);)

  // Load position command
  if (strncmp(command, "position", 8) == 0) {
    const char *position = command + 8; // Skip "position"
    SKIP_SPACES(position);
    load_position(&position, board);
    if (SHOW_BOARD)
      display_board(board); // DEBUG: Display the board after loading a position
    return;
  }

  // Go command
  // TODO: Implement the "go" command to start the engine's move calculation
  if (strncmp(command, "go", 2) == 0) {
    char *go_params = command + 3; // Skip "go "
    go(board, go_params);
    return;
  }
}

void uci_loop() {
  char input[BUFFER_SIZE];
  ChessBoard board;
  bool is_running = true;

  while (is_running) {
    read_input(input, BUFFER_SIZE);
    process_command(input, &is_running, &board);
    if (!is_running) {
      break;
    }
  }
}

int main() {
  srand(time(NULL));
  printf("Starting UCI loop. Type 'quit' to exit.\n");
  uci_loop();
  printf("Exiting UCI loop.\n");

  return EXIT_SUCCESS;
}