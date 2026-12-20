#include <raylib.h>
#include <stdio.h>
#include <stdlib.h>

#include "chessboard.h"
#include "king_check.h"

#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 800
#define SQUARE_SIZE 75
#define PIECES_IMAGES_DIR "pieces/bases"

// Global variables
static char piece_letters[] = "pbnrqk";
static char color_letters[] = "bw";
static Texture2D piece_textures[2][6];

bool load_piece_textures() {
  char filename[64];
  for (int color = 0; color < 2; color++) {
    for (int name = 0; name < 6; name++) {
      sprintf(filename, "%s/%c%c.png", PIECES_IMAGES_DIR, color_letters[color],
              piece_letters[name]);
      piece_textures[color][name] = LoadTexture(filename);
      // TODO: Check if texture is well loaded
    }
  }
  return true;
}

void unload_piece_textures() {
  for (int color = 0; color < 2; color++) {
    for (int name = 0; name < 6; name++) {
      UnloadTexture(piece_textures[color][name]);
    }
  }
}

void draw_piece_at(Piece piece, float x, float y) {
  Texture2D texture = piece_textures[piece.color][piece.name];
  Rectangle srcrec =
      (Rectangle){0., 0., (float)texture.width, (float)texture.height};
  Rectangle dstrec = (Rectangle){x, y, SQUARE_SIZE, SQUARE_SIZE};
  DrawTexturePro(texture, srcrec, dstrec, (Vector2){0, 0}, 0, WHITE);
}

void DrawChessBoard(ChessBoard *board) {
  float x0 = 100, y0 = 150;
  bool kings_in_check[2];
  kings_in_check[CHESS_BLACK] = is_king_in_check(board, CHESS_BLACK);
  kings_in_check[CHESS_WHITE] = is_king_in_check(board, CHESS_WHITE);

  for (int row = 0; row < BOARD_SIZE; row++) {
    for (int col = 0; col < BOARD_SIZE; col++) {
      float x = x0 + SQUARE_SIZE * col;
      float y = y0 + SQUARE_SIZE * row;
      DrawRectangle(x, y, SQUARE_SIZE, SQUARE_SIZE,
                    ((row + col) % 2 == 0) ? WHITE : GRAY);
      Coords coords = create_coords(row, col);
      if (!is_empty_square(board, coords)) {
        Piece piece = get_piece(board, coords);
        if (piece.name == KING && kings_in_check[piece.color]) {
          DrawRectangle(x, y, SQUARE_SIZE, SQUARE_SIZE, RED);
        }
        draw_piece_at(piece, x, y);
      }
    }
  }
}

int main(void) {
  ChessBoard board;
  init_board(&board);

  InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "ChessGame");
  SetTargetFPS(25);
  if (!load_piece_textures()) {
    CloseWindow();
    return 1;
  }

  while (!WindowShouldClose()) {
    // Drawing
    BeginDrawing();
    ClearBackground(DARKGRAY);
    DrawChessBoard(&board);
    EndDrawing();
  }

  unload_piece_textures();
  CloseWindow();

  return 0;
}