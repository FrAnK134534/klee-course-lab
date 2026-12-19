#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <klee/klee.h>

#define H 7
#define W 11
#define ITERS 28

char maze[H][W] = {"+-+---+---+", "| |     |#|", "| | --+ | |", "| |   | | |",
                   "| +-- | | |", "|     |   |", "+-----+---+"};
char program[ITERS];

int x = 1, y = 1;
int ox, oy;
int iter = 0;

void win() {
  printf("You win!\n");
  printf("Your solution: %.*s\n", ITERS, program);
  assert(0 && "maze solution found");
}

void lose() {
  exit(-1);
}

void draw() {
}

void move(char program[ITERS]) {
  ox = x;
  oy = y;
  switch (program[iter]) {
  case 'w':
    y--;
    break;
  case 's':
    y++;
    break;
  case 'a':
    x--;
    break;
  case 'd':
    x++;
    break;
  default:
    lose();
  }
}

void status() {
  if (maze[y][x] == '#') {
    win();
  }
  if (maze[y][x] != ' ' &&
      !((y == 2 && maze[y][x] == '|' && x > 0 && x < W))) {
    x = ox;
    y = oy;
  }
  if (ox == x && oy == y) {
    lose();
  }
}

int main() {
  maze[y][x] = 'X';
  klee_make_symbolic(program, sizeof(program), "program");

  for (int i = 0; i < ITERS; i++) {
    klee_assume((program[i] == 'w') | (program[i] == 's') |
                (program[i] == 'a') | (program[i] == 'd'));
  }

  while (iter < ITERS) {
    move(program);
    status();
    maze[y][x] = 'X';
    draw();
    iter++;
  }
  lose();
}
