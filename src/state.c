#include "state.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "snake_utils.h"

/* Helper function definitions */
static void set_board_at(game_state_t *state, unsigned int row, unsigned int col, char ch);
static bool is_tail(char c);
static bool is_head(char c);
static bool is_snake(char c);
static char body_to_tail(char c);
static char head_to_body(char c);
static unsigned int get_next_row(unsigned int cur_row, char c);
static unsigned int get_next_col(unsigned int cur_col, char c);
static void find_head(game_state_t *state, unsigned int snum);
static char next_square(game_state_t *state, unsigned int snum);
static void update_tail(game_state_t *state, unsigned int snum);
static void update_head(game_state_t *state, unsigned int snum);

/* Task 1 */
game_state_t *create_default_state() {

  game_state_t *initial_state = (game_state_t*)malloc(sizeof(game_state_t));
  initial_state->num_rows = 18;
  initial_state->board = (char**)malloc(sizeof(char*) * 18);
  for(int i = 0; i<18; i++){
      initial_state->board[i] = (char*)malloc(sizeof(char) * 21);
      if(i==0 || i==17){
          strcpy(initial_state->board[i], "####################");
      }
      else if(i==2){
          strcpy(initial_state->board[i], "# d>D    *         #");}
      else{
          strcpy(initial_state->board[i], "#                  #");}}
  initial_state->num_snakes = 1;
  initial_state->snakes = (snake_t*)malloc(sizeof(snake_t));
  initial_state->snakes[0].tail_row = 2;
  initial_state->snakes[0].tail_col = 2;
  initial_state->snakes[0].head_row = 2;
  initial_state->snakes[0].head_col = 4;
  initial_state->snakes[0].live = true;
  return initial_state;
}

/* Task 2 */
void free_state(game_state_t *state) {
  // TODO: Implement this function.
  for(int i = 0; i<state->num_rows; i++){
      free(state->board[i]);}
  //for(int i = 0; i<state->num_snakes; i++){
      //free(state->snakes[i]);}
  free(state->board);
  free(state->snakes);
  free(state);
  
  return;
}

/* Task 3 */
void print_board(game_state_t *state, FILE *fp) {
  // TODO: Implement this function.
  for(int i = 0; i<state->num_rows; i++){
   fprintf(fp, "%s", state->board[i]);
   fprintf(fp, "\n");}
  return;
}

/*
  Saves the current state into filename. Does not modify the state object.
  (already implemented for you).
*/
void save_board(game_state_t *state, char *filename) {
  FILE *f = fopen(filename, "w");
  print_board(state, f);
  fclose(f);
}

/* Task 4.1 */

/*
  Helper function to get a character from the board
  (already implemented for you).
*/
char get_board_at(game_state_t *state, unsigned int row, unsigned int col) { return state->board[row][col]; }

/*
  Helper function to set a character on the board
  (already implemented for you).
*/
static void set_board_at(game_state_t *state, unsigned int row, unsigned int col, char ch) {
  state->board[row][col] = ch;
}

/*
  Returns true if c is part of the snake's tail.
  The snake consists of these characters: "wasd"
  Returns false otherwise.
*/
static bool is_tail(char c) {
  if (c=='w' || c=='a' || c=='s'||c=='d'){
      return true;}
  return false;
}

/*
  Returns true if c is part of the snake's head.
  The snake consists of these characters: "WASDx"
  Returns false otherwise.
*/
static bool is_head(char c) {
  if (c == 'W'|| c == 'A' || c == 'S' || c == 'D'||c =='x'){
      return true;}
  return false;
}

/*
  Returns true if c is part of the snake.
  The snake consists of these characters: "wasd^<v>WASDx"
*/
static bool is_snake(char c) {
  if (is_head(c) || is_tail(c) || c=='^' || c=='<' || c=='v' || c=='>'){
      return true;}
  return false;
}

/*
  Converts a character in the snake's body ("^<v>")
  to the matching character representing the snake's
  tail ("wasd").
*/
static char body_to_tail(char c) {
  // TODO: Implement this function.
  if (c == '^'){
      return 'w';}
  else if (c=='<'){
      return 'a';}
  else if (c=='v'){
      return 's';}
  else if (c=='>'){
      return'd';}
  return '?';
}

/*
  Converts a character in the snake's head ("WASD")
  to the matching character representing the snake's
  body ("^<v>").
*/
static char head_to_body(char c) {
  // TODO: Implement this function.
  if (c == 'W'){
      return '^';}
  else if (c=='A'){
      return '<';}
  else if (c=='S'){
      return 'v';}
  else if (c=='D'){
      return '>';}
  return '?';
}

/*
  Returns cur_row + 1 if c is 'v' or 's' or 'S'.
  Returns cur_row - 1 if c is '^' or 'w' or 'W'.
  Returns cur_row otherwise.
*/
static unsigned int get_next_row(unsigned int cur_row, char c) {
  // TODO: Implement this function.
  if (c=='v' || c=='s' || c=='S'){
      return cur_row + 1;}
  else if (c=='^' || c=='w' || c=='W'){
      return cur_row - 1;}
  return cur_row;
}

/*
  Returns cur_col + 1 if c is '>' or 'd' or 'D'.
  Returns cur_col - 1 if c is '<' or 'a' or 'A'.
  Returns cur_col otherwise.
*/
static unsigned int get_next_col(unsigned int cur_col, char c) {
  // TODO: Implement this function.
  if(c=='>' || c=='d' || c=='D'){
      return cur_col + 1;}
  else if (c=='<' || c=='a' || c=='A'){
      return cur_col - 1;}
  return cur_col;
}

/*
  Task 4.2

  Helper function for update_state. Return the character in the cell the snake is moving into.

  This function should not modify anything.
*/
static char next_square(game_state_t *state, unsigned int snum) {
  // TODO: Implement this function.
  unsigned int current_column = state->snakes[snum].head_col;
  unsigned int current_row = state->snakes[snum].head_row; 
  char head_char = get_board_at(state, current_row, current_column);
  unsigned int new_col = get_next_col(current_column, head_char);
  unsigned int new_row = get_next_row(current_row, head_char);
  return get_board_at(state, new_row, new_col);
}

/*
  Task 4.3

  Helper function for update_state. Update the head...

  ...on the board: add a character where the snake is moving

  ...in the snake struct: update the row and col of the head

  Note that this function ignores food, walls, and snake bodies when moving the head.
*/
static void update_head(game_state_t *state, unsigned int snum) {
  // TODO: Implement this function.
  unsigned int current_column = state->snakes[snum].head_col;
  unsigned int current_row = state->snakes[snum].head_row;
  char head_char = get_board_at(state, current_row, current_column);
  unsigned int new_col = get_next_col(current_column, head_char);
  unsigned int new_row = get_next_row(current_row, head_char); 
  set_board_at(state, new_row, new_col, head_char);
  set_board_at(state, current_row, current_column, head_to_body(head_char));
  state->snakes[snum].head_col = new_col;
  state->snakes[snum].head_row = new_row;
  return;
}

/*
  Task 4.4

  Helper function for update_state. Update the tail...

  ...on the board: blank out the current tail, and change the new
  tail from a body character (^<v>) into a tail character (wasd)

  ...in the snake struct: update the row and col of the tail
*/
static void update_tail(game_state_t *state, unsigned int snum) {
  // TODO: Implement this function.
  unsigned int current_column = state->snakes[snum].tail_col;
  unsigned int current_row = state->snakes[snum].tail_row;
  char tail_char = get_board_at(state, current_row, current_column);
  unsigned int new_col = get_next_col(current_column, tail_char);
  unsigned int new_row = get_next_row(current_row, tail_char);
  char body_char = get_board_at(state, new_row, new_col);
  set_board_at(state, new_row, new_col, body_to_tail(body_char));
  set_board_at(state, current_row, current_column, ' ');
  state->snakes[snum].tail_col = new_col;
  state->snakes[snum].tail_row = new_row;
  return;
}

/* Task 4.5 */
void update_state(game_state_t *state, int (*add_food)(game_state_t *state)) {
  // TODO: Implement this function.
  for (unsigned int i=0; i<state->num_snakes; i++){
      //should only update live snakes ??? come back to this 
      if (state->snakes[i].live == true){
          unsigned int current_column = state->snakes[i].head_col;
          unsigned int current_row = state->snakes[i].head_row;
          char next_sq = next_square(state, i);
          if (next_sq == '*'){
              update_head(state, i);
              add_food(state);}
          else if (next_sq == '#'){
              state->snakes[i].live = false;
              set_board_at(state, current_row, current_column, 'x');}
          else if (is_snake(next_sq)){
              state->snakes[i].live = false;
              set_board_at(state, current_row, current_column, 'x');}
          else{
              update_head(state, i);
              update_tail(state, i);
          }}}

  return;
}

/* Task 5.1 */
char *read_line(FILE *fp) {
  // TODO: Implement this function.
  /*
  char* space = malloc(1000000 * sizeof(char));
  if (fgets(space, 1000000, fp) == NULL){
      free(space);
      return NULL;}
  size_t len = strlen(space);
  space = (char*)realloc(space,(len+1));
  return space;
  
  char* space = (char *) malloc(sizeof(char));
  char c;
  unsigned int i = 1;
  while (fgets(space, 1, fp) != NULL) {
    space = realloc(space, (i + 1) * sizeof(char));
    i += 1;
    if (i == 19) {
      break;
    }
  }
  return space;*/
    char* space = (char*) malloc(1 * sizeof(char)); // Start with a buffer of size 1
    if (space == NULL) {
        return NULL;
    }

    int i = 0;
    int c;
    char temp[1];
    while (fgets(temp, 2, fp) != NULL) {
        if (temp[0] == '\n') {
          space[i] = '\n';
          space = realloc(space, (i + 1));
          space[i + 1] = '\0';
          return space;
        }
        space[i++] = (char)temp[0];
        space = realloc(space, (i + 1)); 
        if (space == NULL) {
            return NULL;
        }
    }
        return NULL;
  }


/* Task 5.2 */
game_state_t *load_board(FILE *fp) {
  // TODO: Implement this function.
  game_state_t* state = (game_state_t*)malloc(sizeof(game_state_t));
  state->board = NULL;
  state->num_snakes = 0;
  state->num_rows = 0; 
  state->snakes = NULL;
  char* line;
  while((line = read_line(fp)) != NULL){
      line[strlen(line) - 1] = '\0';
      state->board = (char**)realloc(state->board, (state->num_rows + 1) * sizeof(char*));
      state->board[state->num_rows] = (char*)malloc((strlen(line) + 1) * sizeof(char));
      strcpy(state->board[state->num_rows], line);
      state->num_rows++;
      free(line);
      }
 
  return state;
}

/*
  Task 6.1

  Helper function for initialize_snakes.
  Given a snake struct with the tail row and col filled in,
  trace through the board to find the head row and col, and
  fill in the head row and col in the struct.
*/
static void find_head(game_state_t *state, unsigned int snum) {
  // TODO: Implement this function.
  unsigned int current_column = state->snakes[snum].tail_col;
  unsigned int current_row = state->snakes[snum].tail_row;
  //char curr_char = get_board_at(state, current_row, current_column);
  char next_char = get_board_at(state, current_row, current_column);

  //char next_char = get_board_at(state, get_next_row(current_row, curr_char), get_next_col(current_column, curr_char));
  // this doesn't work if snake is length 1 but i think it has to be 3 
  while(!is_head(next_char)){
    current_row = get_next_row(current_row, next_char);
    current_column = get_next_col(current_column, next_char);
    next_char = get_board_at(state, current_row, current_column);        
  }
  state->snakes[snum].head_col = current_column;
  state->snakes[snum].head_row = current_row;
  return;
}

/* Task 6.2 */
game_state_t *initialize_snakes(game_state_t *state) {
  // TODO: Implement this function.
  unsigned int snake_count = 0;
  state->snakes = NULL;
  for (unsigned int i = 0; i < state->num_rows; i++){
      //unsigned int j = 0;
      //while(get_board_at(state, i, j) != '\0'){
      for (unsigned int j = 0; j < strlen(state->board[i]) ; j++){
        char curr = get_board_at(state, i, j);
        if(is_tail(curr)){
          snake_count++;
          state->snakes = realloc(state->snakes, sizeof(snake_t) * snake_count);
          state->snakes[snake_count-1].tail_col = j;
          state->snakes[snake_count-1].tail_row = i;
          find_head(state, snake_count - 1);

          state->snakes[snake_count-1].live = true;
          }
       // j++;
      }
    }
  //for(unsigned int i=0; i<snake_count; i++){
  //    find_head(state, i);
  //}
  state->num_snakes = snake_count;
  return state;
  }