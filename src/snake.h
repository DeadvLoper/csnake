#include <stdbool.h>

#define MAX_X 113
#define MAX_Y 20 

#define MIN_X 2
#define MIN_Y 2 

#define YCELLS (MAX_Y - MIN_Y)
#define XCELLS (MAX_X - MIN_X)

#define CELLS (YCELLS * XCELLS)

typedef enum {
	up,
	down,
	right,
	left,
} Direction;

typedef struct {
	int x;
	int y;
} Point;

typedef struct {
	Point pos;
	bool visible;	
} Part;

typedef struct {
	Point pos;
	char  character;
} Cell;

Part snake[CELLS];

Cell board[YCELLS][XCELLS];


int score = 0;
int lives = 3;
/*  The position of the last part of snake that is visible */
int last_part_visible = 0;

void init_game();
void run_game();
void close_game();

void set_terminal();
void reset_terminal();

void read_input();

void clear_screen();
void toggle_cursor(int);

void generate_board(); 
int is_boundary_cell(Point);
int is_within_bounds(Point);
int is_empty_cell(Point);
void generate_terrain();

int did_eat_apple();
void grow_snake();
void update_snake(Point);
void move_snake();

void draw_snake();
void draw_board();
void draw_hud();
void draw_at(Point,char);

/*  Foreground color no rgb */
void set_fgcolor(int);

/*  Foreground color rgb */
void set_fgcolor_rgb(unsigned char, unsigned char, unsigned char);
void reset_color();

/*  Background color rgb */
void set_bgcolor_rgb(unsigned char, unsigned char, unsigned char);

int get_color(char);

void move_cursor(int,int);


int has_apple();

void global_to_local(Point*);
void local_to_global(Point*);
