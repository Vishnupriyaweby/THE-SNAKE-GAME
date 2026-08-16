#include <SDL2/SDL.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 20
#define CELL_SIZE 30
#define WINDOW_SIZE (GRID_SIZE * CELL_SIZE)
#define MOVE_DELAY_MS 120
#define SNAKE_MAX_LENGTH (GRID_SIZE * GRID_SIZE)

typedef struct {
  int x;
  int y;
} Point;

typedef enum {
  DIR_UP,
  DIR_DOWN,
  DIR_LEFT,
  DIR_RIGHT
} Direction;

static bool is_snake_cell(const Point snake[], int snake_length, Point p) {
  for (int i = 0; i < snake_length; i++) {
    if (snake[i].x == p.x && snake[i].y == p.y) {
      return true;
    }
  }
  return false;
}

static Point random_fruit_position(const Point snake[], int snake_length) {
  Point fruit;
  do {
    fruit.x = rand() % GRID_SIZE;
    fruit.y = rand() % GRID_SIZE;
  } while (is_snake_cell(snake, snake_length, fruit));
  return fruit;
}

static void reset_game(Point snake[], int *snake_length, Direction *direction,
                       Point *fruit, int *score, bool *game_over) {
  *snake_length = 3;
  snake[0] = (Point){GRID_SIZE / 2, GRID_SIZE / 2};
  snake[1] = (Point){(GRID_SIZE / 2) - 1, GRID_SIZE / 2};
  snake[2] = (Point){(GRID_SIZE / 2) - 2, GRID_SIZE / 2};
  *direction = DIR_RIGHT;
  *fruit = random_fruit_position(snake, *snake_length);
  *score = 0;
  *game_over = false;
}

static void update_window_title(SDL_Window *window, int score, bool game_over) {
  char title[128];
  if (game_over) {
    snprintf(title, sizeof(title),
             "Snake Game - Score: %d - Game Over (Press R to restart)", score);
  } else {
    snprintf(title, sizeof(title), "Snake Game - Score: %d", score);
  }
  SDL_SetWindowTitle(window, title);
}

static bool step_game(Point snake[], int *snake_length, Direction direction,
                      Point *fruit, int *score) {
  Point head = snake[0];

  if (direction == DIR_UP) {
    head.y--;
  } else if (direction == DIR_DOWN) {
    head.y++;
  } else if (direction == DIR_LEFT) {
    head.x--;
  } else if (direction == DIR_RIGHT) {
    head.x++;
  }

  if (head.x < 0 || head.x >= GRID_SIZE || head.y < 0 || head.y >= GRID_SIZE) {
    return false;
  }

  for (int i = 0; i < *snake_length; i++) {
    if (snake[i].x == head.x && snake[i].y == head.y) {
      return false;
    }
  }

  for (int i = *snake_length; i > 0; i--) {
    snake[i] = snake[i - 1];
  }
  snake[0] = head;

  if (head.x == fruit->x && head.y == fruit->y) {
    if (*snake_length < SNAKE_MAX_LENGTH - 1) {
      (*snake_length)++;
    }
    (*score)++;
    *fruit = random_fruit_position(snake, *snake_length);
  }

  return true;
}

static void render(SDL_Renderer *renderer, const Point snake[], int snake_length,
                   Point fruit, bool game_over) {
  SDL_SetRenderDrawColor(renderer, 18, 18, 18, 255);
  SDL_RenderClear(renderer);

  SDL_SetRenderDrawColor(renderer, 45, 45, 45, 255);
  for (int i = 0; i <= GRID_SIZE; i++) {
    SDL_RenderDrawLine(renderer, i * CELL_SIZE, 0, i * CELL_SIZE, WINDOW_SIZE);
    SDL_RenderDrawLine(renderer, 0, i * CELL_SIZE, WINDOW_SIZE, i * CELL_SIZE);
  }

  SDL_Rect fruit_rect = {fruit.x * CELL_SIZE + 4, fruit.y * CELL_SIZE + 4,
                         CELL_SIZE - 8, CELL_SIZE - 8};
  SDL_SetRenderDrawColor(renderer, 220, 20, 60, 255);
  SDL_RenderFillRect(renderer, &fruit_rect);

  for (int i = 0; i < snake_length; i++) {
    SDL_Rect segment = {snake[i].x * CELL_SIZE + 3, snake[i].y * CELL_SIZE + 3,
                        CELL_SIZE - 6, CELL_SIZE - 6};
    if (i == 0) {
      SDL_SetRenderDrawColor(renderer, 60, 200, 120, 255);
    } else {
      SDL_SetRenderDrawColor(renderer, 35, 150, 90, 255);
    }
    SDL_RenderFillRect(renderer, &segment);
  }

  if (game_over) {
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 140);
    SDL_Rect overlay = {0, 0, WINDOW_SIZE, WINDOW_SIZE};
    SDL_RenderFillRect(renderer, &overlay);
  }

  SDL_RenderPresent(renderer);
}

int main(void) {
  if (SDL_Init(SDL_INIT_VIDEO) != 0) {
    fprintf(stderr, "SDL initialization failed: %s\n", SDL_GetError());
    return 1;
  }

  SDL_Window *window =
      SDL_CreateWindow("Snake Game", SDL_WINDOWPOS_CENTERED,
                       SDL_WINDOWPOS_CENTERED, WINDOW_SIZE, WINDOW_SIZE, 0);
  if (window == NULL) {
    fprintf(stderr, "Window creation failed: %s\n", SDL_GetError());
    SDL_Quit();
    return 1;
  }

  SDL_Renderer *renderer =
      SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
  if (renderer == NULL) {
    fprintf(stderr, "Renderer creation failed: %s\n", SDL_GetError());
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 1;
  }

  srand((unsigned int)time(NULL));

  Point snake[SNAKE_MAX_LENGTH];
  int snake_length = 0;
  int score = 0;
  Point fruit = {0, 0};
  Direction direction = DIR_RIGHT;
  bool game_over = false;
  bool running = true;
  Uint32 last_move_time = SDL_GetTicks();

  reset_game(snake, &snake_length, &direction, &fruit, &score, &game_over);
  update_window_title(window, score, game_over);

  while (running) {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
      if (event.type == SDL_QUIT) {
        running = false;
      } else if (event.type == SDL_KEYDOWN) {
        SDL_Keycode key = event.key.keysym.sym;
        if (key == SDLK_ESCAPE) {
          running = false;
        } else if (key == SDLK_r && game_over) {
          reset_game(snake, &snake_length, &direction, &fruit, &score,
                     &game_over);
          update_window_title(window, score, game_over);
        } else if (!game_over) {
          if ((key == SDLK_UP || key == SDLK_w) && direction != DIR_DOWN) {
            direction = DIR_UP;
          } else if ((key == SDLK_DOWN || key == SDLK_s) &&
                     direction != DIR_UP) {
            direction = DIR_DOWN;
          } else if ((key == SDLK_LEFT || key == SDLK_a) &&
                     direction != DIR_RIGHT) {
            direction = DIR_LEFT;
          } else if ((key == SDLK_RIGHT || key == SDLK_d) &&
                     direction != DIR_LEFT) {
            direction = DIR_RIGHT;
          }
        }
      }
    }

    Uint32 now = SDL_GetTicks();
    if (!game_over && now - last_move_time >= MOVE_DELAY_MS) {
      game_over = !step_game(snake, &snake_length, direction, &fruit, &score);
      update_window_title(window, score, game_over);
      last_move_time = now;
    }

    render(renderer, snake, snake_length, fruit, game_over);
    SDL_Delay(8);
  }

  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  SDL_Quit();
  return 0;
}