#include <stdio.h>
#include <termios.h>
#include <unistd.h>
#include <time.h>
#include <stdlib.h>

#include "snake.h"
#include "config.h"

Direction direction = up;

Point redraw_p;

int is_game_running = 1;
/* Terminal Attributes */
struct termios new_configs, old_configs;

int main() {
	init_game();
	run_game();
	close_game();
	return 0;
}

void init_game() {
	srand(time(NULL));

	set_terminal();
	clear_screen();
	toggle_cursor(0);
	generate_board();
	generate_terrain();
	/*  Set the head to be visible */
	0[snake].visible = 1;
	/* Put snake at the center */
	Point center = {(MAX_X + MIN_X) / 2, (MAX_Y + MIN_Y) / 2};
	0[snake].pos = center;
	redraw_p = center;
}

void generate_board() {
	/*  Board[Ycells][Xcells] */
	for (int row = 0; row < YCELLS; row++) {
		for(int col = 0; col < XCELLS; col++) {
				Point p = {col, row};
				if((row + 1) == YCELLS || (col + 1) == XCELLS || row == 0 || col == 0) {
					board[row][col].character = WALL;
				}else{
					board[row][col].character = FLOOR;
				}
				board[row][col].pos = p;
		}
	}	
}

void run_game() {

	struct timespec req = {};
	struct timespec rem = {};	

		draw_board();
	while(is_game_running) {
		draw_hud();
		if(did_eat_apple()){
			grow_snake();
			generate_terrain();
			draw_board();
			score++;
		}
		move_snake();
		draw_snake();
		printf("\n");
		read_input();	
		req.tv_nsec = 1000000000 * 0.05;
		nanosleep(&req, &rem);
	}
}


void close_game() {
	reset_terminal();
	clear_screen();
	toggle_cursor(1);
}

void read_input() {
		/*  4096 bytes at max in non-canonical mode */
		char buff[4096];	
		
		read(STDIN_FILENO, buff, sizeof(buff));
	
		/*  Save Latest byte  */	
		char key = 0[buff];	

		if(key == 'w')
			if(direction != down) direction = up;
		if(key == 'a')
			if(direction != right) direction = left;
		if(key == 's')
			if(direction != up) direction = down;
		if(key == 'd')
			if(direction != left) direction = right;
		if(key == 'q')
			is_game_running = 0;
		
		/*  Reset the key, so the command doesn't repeat */
		0[buff] = ' ';
}

void set_terminal() {
	tcgetattr(STDIN_FILENO, &old_configs);

	new_configs = old_configs;
	new_configs.c_lflag &= ~(ECHO | ICANON);

	new_configs.c_cc[VMIN] = 0;
	new_configs.c_cc[VTIME] = 0;

	tcsetattr(STDIN_FILENO, TCSANOW, &new_configs);
}

void generate_terrain() {
	if(has_apple()) return;
	int x,y;
	Point p;

	do{
		x = rand() % MAX_X;
		y = rand() % MAX_Y;	

		p.x = x;
		p.y = y;
		
	} while(!is_within_bounds(p));

	board[p.y][p.x].character = 'o';
	board[p.y][p.x].pos = p;
}


int has_apple() {
	for (int i = 0; i < YCELLS; i++)
		for(int j = 0; j < XCELLS; j++)
			if(board[i][j].character == APPLE)
				return 1;

	return 0;
}

int did_eat_apple() {
	Point snake_head_pos = 0[snake].pos;
	global_to_local(&snake_head_pos);	

	if(board[snake_head_pos.y][snake_head_pos.x].character == APPLE) {
		board[snake_head_pos.y][snake_head_pos.x].character = FLOOR;
		return 1;
	}	


	return 0;
}

/*  Translate terminal (x,y) point to the board constrained coordinates */
void global_to_local(Point* point){
	int x = point->x;
	int y = point->y;

	point->x = x - MIN_X;
	point->y = y - MIN_Y;
}

void local_to_global(Point* point) {
	int x = point->x;
	int y = point->y;

	point->x = x + MIN_X;
	point->y = y + MIN_Y;
}

int is_within_bounds(Point p) {
	int x = p.x;
	int y = p.y;
	
	if(x > 0 && x < (XCELLS - 1))
		if(y > 0 && y < (YCELLS - 1))
			return 1;

	
	return 0;
}



void reset_terminal() {
	tcsetattr(STDIN_FILENO, TCSANOW, &old_configs);
}


void clear_screen() {
	printf("\e[2J");
}

void toggle_cursor(int mode) {
	if(mode) 
	 	printf("\e[?25h");/* makes cursor visible */
	else
		printf("\e[?25l");/* hides cursor */
}

void grow_snake() {
	(++last_part_visible)[snake].visible = 1;
}


void update_snake(Point move_to) {
	/*  copy position of the head */
	Point old_pos = 0[snake].pos;

	/*  Move the head to the new position */
	0[snake].pos = move_to;

	/*  Skip the head */	
	int pos = 1;

	/*  Only update parts that are visible */
	while(pos[snake].visible) {
		Point temp_pos = old_pos;
		old_pos = pos[snake].pos;
		pos[snake].pos = temp_pos;

		pos++;
	}

	redraw_p = old_pos;
}

void move_snake(){
	Point* head_pos = &0[snake].pos;
	int x = head_pos->x;
	int y = head_pos->y;


	switch(direction) {
		case up:
			if((y - 1) <= MIN_Y){
				direction = left;
			}else{
				y--;	
			}
			break;
		case down:
			if((y + 1) >= (MAX_Y - 1)){
				direction = right;
			}else{
				y++;	
			}
			break;
		case left:
			if((x - 1) <= MIN_X) {
				direction = down;
			}else{
				x--;	
			}
			break;
		case right:
			if((x + 1) >= (MAX_X - 1)) {
				direction = up;
			}else{
				x++;	
			}
			break;
		default:
			break;
	}
	
	Point new_pos = {x,y};
	update_snake(new_pos);
}

void draw_snake() {
	int pos = 0;	

	while(pos[snake].visible) {
		int x = pos[snake].pos.x;
		int y = pos[snake].pos.y;
		if(last_part_visible != 0 && last_part_visible == pos){
			set_fgcolor(35);	
			draw_at(pos[snake].pos, SNAKE_TAIL);	
		}else if(0 == pos) {
			set_fgcolor(35);
			draw_at(pos[snake].pos, SNAKE_HEAD);	
			reset_color();
		}else{
			set_fgcolor(33);
			draw_at(pos[snake].pos, SNAKE_BODY);	
			reset_color();
		}

		pos++;
	}
		reset_color();
		/*  Replace the previous used space with a space */
		draw_at(redraw_p, FLOOR);
}

void draw_board() {
	for(int row = 0; row < YCELLS; row++) {
		for(int col = 0; col < XCELLS; col++) {
				Point pos = board[row][col].pos;
				char character = board[row][col].character;
				
				local_to_global(&pos);
				move_cursor(pos.x, pos.y);
				set_fgcolor(get_color(character));
				printf("%c", character);
				reset_color();

		}
	}
}


int get_color(char c) {
	switch(c) {
		case APPLE:
			return 31;
		case WALL:
			return 33;
		case SNAKE_HEAD:
			return 36;
		case SNAKE_BODY:
			return 32;
		defualt:
			return 39;
	}
}

void draw_at(Point at, char draw) {
	move_cursor(at.x, at.y);
	printf("%c",draw);
}

void draw_hud() {
	/*  Score  */
	move_cursor(0,0);
	set_fgcolor(33);
	printf("SCORE: ");
	set_fgcolor(34);
	printf("%d",score);
	reset_color();

	
	move_cursor(20,0);
	printf("LIVES: ");
	set_fgcolor(36);
	printf("%d", lives);
	reset_color();

}

void set_fgcolor(int color) {
	printf("\e[%dm", color);
}

void reset_color() {
	printf("\e[m");
}

void set_bgcolor_rgb(unsigned char r, unsigned char g, unsigned char b) {
	printf("\e[48;2;%d;%d;%dm", r, g, b);	
}

void move_cursor(int x, int y) {
	printf("\e[%d;%dH", y, x);
}

