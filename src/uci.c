#define _POSIX_C_SOURCE 200809L

#include "uci.h"
#include "fen.h"
#include "legal_move.h"
#include "minmax.h"
#include "perft.h"
#include "render_tui.h"
#include "transposition_table.h"
#include "utils.h"
#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DEFAULT_MOVES_TO_GO 40
#define MAX_DEPTH 6
#define ENGINE_NAME "aicr-engine version 0.1"
#define AUTHOR_NAME "Ifede Assogba"
#define SKIP_SPACES(ptr)                                                       \
  while (isspace((unsigned char)*(ptr)))                                       \
  (ptr)++

#define SKIP_DIGITS(ptr)                                                       \
  while (*(ptr) >= '0' && *(ptr) <= '9')                                       \
  (ptr)++

#define IF_CMD(cmd, str, body)                                                 \
  if (strcmp(cmd, str) == 0) {                                                 \
    body return;                                                               \
  }

#define SHOW_BOARD 0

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

bool load_position(const char *position, ChessBoard *board) {
  if (strncmp(position, "startpos", 8) == 0) {
    new_game(board);
    position += 8; // Move the pointer past "startpos"
  } else if (strncmp(position, "fen", 3) == 0) {
    position += 3; // Move the pointer past "fen"
    SKIP_SPACES(position);
    if (!fen_loads_shift(board, &position)) {
      fprintf(stderr, "Invalid FEN string\n");
      return false;
    }
  }

  SKIP_SPACES(position);
  if (*position == '\0' || *position == '\n') {
    return true; // No moves to process
  }

  /* GPT-5.6 Luna: validate move tokens before conversion to avoid assertions.
   */

  if (strncmp(position, "moves", 5) == 0) {
    char *cursor = (char *)position + 5; // Move the pointer past "moves"
    SKIP_SPACES(cursor);

    while (*cursor != '\0') {
      char move_str[6];
      size_t move_length;

      while (isspace((unsigned char)*cursor)) {
        cursor++;
      }
      if (*cursor == '\0') {
        break;
      }

      char *move_start = cursor;
      while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
        cursor++;
      }
      move_length = (size_t)(cursor - move_start);
      if ((move_length != 4 && move_length != 5) ||
          move_length >= sizeof(move_str)) {
        fprintf(stderr, "Invalid move format\n");
        return false;
      }

      memcpy(move_str, move_start, move_length);
      move_str[move_length] = '\0';
      for (size_t i = 0; i < 4; i += 2) {
        if (move_str[i] < 'a' || move_str[i] > 'h' || move_str[i + 1] < '1' ||
            move_str[i + 1] > '8') {
          fprintf(stderr, "Invalid move format: %s\n", move_str);
          return false;
        }
      }
      if (move_length == 5 && move_str[4] != 'q' && move_str[4] != 'r' &&
          move_str[4] != 'b' && move_str[4] != 'n' && move_str[4] != 'Q' &&
          move_str[4] != 'R' && move_str[4] != 'B' && move_str[4] != 'N') {
        fprintf(stderr, "Invalid move format: %s\n", move_str);
        return false;
      }

      Move move = string_to_move(move_str);
      if (!is_legal_move(board, move.src, move.dest)) {
        fprintf(stderr, "Illegal move: %s\n", move_str);
        return false;
      }
      make_move(board, move.src, move.dest);
    }
    return true;
  } else {
    fprintf(stderr, "Invalid position command\n");
    return false;
  }
}

void init_go_params(GoParams *params) {
  params->wtime = -1;
  params->btime = -1;
  params->winc = 0;
  params->binc = 0;
  params->movestogo = -1;
  params->movetime = -1;
  params->depth = -1;
  params->nodes = -1;
  params->mate = -1;
  params->infinite = false;
}

bool parse_go_params(const char *go_params_str, GoParams *params) {
  init_go_params(params);
  const char *cursor = go_params_str;
  while (*cursor != '\0' && *cursor != '\n') {
    if (strncmp(cursor, "wtime", 5) == 0) {
      cursor += 5; // Skip "wtime"
      SKIP_SPACES(cursor);
      if (sscanf(cursor, "%lu", &params->wtime) != 1) {
        return false;
      }
      SKIP_DIGITS(cursor);
    } else if (strncmp(cursor, "btime", 5) == 0) {
      cursor += 5; // Skip "btime"
      SKIP_SPACES(cursor);
      if (sscanf(cursor, "%lu", &params->btime) != 1) {
        return false;
      }
      SKIP_DIGITS(cursor);
    } else if (strncmp(cursor, "winc", 4) == 0) {
      cursor += 4; // Skip "winc"
      SKIP_SPACES(cursor);
      if (sscanf(cursor, "%lu", &params->winc) != 1) {
        return false;
      }
      SKIP_DIGITS(cursor);
    } else if (strncmp(cursor, "binc", 4) == 0) {
      cursor += 4; // Skip "binc"
      SKIP_SPACES(cursor);
      if (sscanf(cursor, "%lu", &params->binc) != 1) {
        return false;
      }
      SKIP_DIGITS(cursor);
    } else if (strncmp(cursor, "movestogo", 9) == 0) {
      cursor += 9; // Skip "movestogo"
      SKIP_SPACES(cursor);
      if (sscanf(cursor, "%u", &params->movestogo) != 1) {
        return false;
      }
      SKIP_DIGITS(cursor);
    } else if (strncmp(cursor, "movetime", 8) == 0) {
      cursor += 8; // Skip "movetime"
      SKIP_SPACES(cursor);
      if (sscanf(cursor, "%lu", &params->movetime) != 1) {
        return false;
      }
      SKIP_DIGITS(cursor);
    } else if (strncmp(cursor, "depth", 5) == 0) {
      cursor += 5; // Skip "depth"
      SKIP_SPACES(cursor);
      if (sscanf(cursor, "%u", &params->depth) != 1) {
        return false;
      }
      SKIP_DIGITS(cursor);
    } else if (strncmp(cursor, "nodes", 5) == 0) {
      cursor += 5; // Skip "nodes"
      SKIP_SPACES(cursor);
      if (sscanf(cursor, "%lu", &params->nodes) != 1) {
        return false;
      }
      SKIP_DIGITS(cursor);
    } else if (strncmp(cursor, "mate", 4) == 0) {
      cursor += 4; // Skip "mate"
      SKIP_SPACES(cursor);
      if (sscanf(cursor, "%u", &params->mate) != 1) {
        return false;
      }
      SKIP_DIGITS(cursor);
    } else if (strncmp(cursor, "infinite", 8) == 0) {
      cursor += 8; // Skip "infinite"
      params->infinite = true;
    } else {
      //! Unknown parameter => Ignore
      cursor++; // Move to the next char to avoid infinite loop
    }
    SKIP_SPACES(cursor);
  }
  return true;
}

int64_t now_ms() {
  struct timespec ts;
  clock_gettime(CLOCK_MONOTONIC, &ts);
  return (int64_t)(ts.tv_sec * 1000 + ts.tv_nsec / 1000000);
}

void go(ChessBoard *board, char *go_params_str) {
  // Handle the "perft" command separately
  if (strncmp(go_params_str, "perft", 5) == 0) {
    int depth;
    go_params_str += 5; // Skip "perft"
    SKIP_SPACES(go_params_str);
    if (sscanf(go_params_str, "%d", &depth) != 1 || depth <= 0) {
      fprintf(stderr, "Invalid perft depth\n");
      return;
    }
    int nodes = perft(board, depth);
    printf("perft %d: %d nodes\n", depth, nodes);
    return;
  }

  // Move generation
  GoParams go_params;
  if (!parse_go_params(go_params_str, &go_params)) {
    fprintf(stderr, "Invalid go parameters\n");
    return;
  }

  int depth = (go_params.depth > 0) ? go_params.depth : MAX_DEPTH;
  int64_t time_budget = -1;
  int safety_margin = 100;

  if (go_params.movetime >= 0) {
    time_budget = go_params.movetime - safety_margin;
  } else if (go_params.wtime >= 0 || go_params.btime >= 0) {
    int64_t remaining_time =
        (board->meta.turn == CHESS_WHITE) ? go_params.wtime : go_params.btime;
    int64_t increment =
        (board->meta.turn == CHESS_WHITE) ? go_params.winc : go_params.binc;
    int moves_to_go =
        (go_params.movestogo > 0) ? go_params.movestogo : DEFAULT_MOVES_TO_GO;
    time_budget = remaining_time / moves_to_go + (increment * 3) / 4;
    int max_time_budget = max(remaining_time - safety_margin, 10);
    time_budget = min(time_budget, max_time_budget);
    if (time_budget < 10 && remaining_time < 20) {
      time_budget = 10;
    }
  }

  int64_t end_time = (int64_t)(now_ms() + time_budget);
  Move best_move;

  int cur_depth = 1;
  while (cur_depth <= depth && (time_budget <= 0 || now_ms() < end_time)) {
    minmax_ab(board, board->meta.turn, board->meta.turn, &best_move,
              (unsigned int)cur_depth, -MATE_SCORE, MATE_SCORE, NULL);
    cur_depth++;
    printf("info depth %d\n", cur_depth - 1);
  }
  char move_str[6];
  move_to_string(best_move, move_str);
  printf("bestmove %s\n", move_str);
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
    load_position(position, board);
    if (SHOW_BOARD)
      display_board(board); // DEBUG: Display the board after loading a position
    return;
  }

  // Go command
  // TODO: Implement the "go" command to start the engine's move calculation
  if (strncmp(command, "go", 2) == 0) {
    char *go_params_str = command + 2; // Skip "go"
    SKIP_SPACES(go_params_str);
    go(board, go_params_str);
    return;
  }
}

void uci_loop() {
  char *input = NULL;
  size_t input_capacity = 0;
  ChessBoard board;
  bool is_running = true;

  while (is_running) {
    /* GPT-5.6 Luna: read full UCI commands; move histories may be long. */
    ssize_t input_length = getline(&input, &input_capacity, stdin);
    if (input_length == -1) {
      if (ferror(stdin)) {
        perror("Error reading UCI input");
      }
      break;
    }
    if (input_length >= 2 && input[input_length - 2] == '\r' &&
        input[input_length - 1] == '\n') {
      input[input_length - 2] = '\n';
      input[input_length - 1] = '\0';
    }
    process_command(input, &is_running, &board);
    if (!is_running) {
      break;
    }
    fflush(stdout); // Ensure all output is printed before the next input
  }
  free(input);
}

int main() {
  srand(time(NULL));
  // printf("Starting UCI loop. Type 'quit' to exit.\n");
  uci_loop();
  // printf("Exiting UCI loop.\n");

  return EXIT_SUCCESS;
}