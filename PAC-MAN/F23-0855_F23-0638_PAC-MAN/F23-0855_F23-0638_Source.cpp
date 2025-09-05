#include"F23-0855_F23-0638_Header.h"
                                  // Muhammad Mateen && Laiba Najeeb Khan

double timeduration(chrono::system_clock::time_point time2, chrono::system_clock::time_point time1){
	return chrono::duration_cast<chrono::seconds>(time2 - time1).count();
}
                                               //to calculate time  ^^^
char map[m][n]= {
	"----------------------------...----------------------------",
	"|.....o...................................................|",
	"|........|-------------|.....- ....|-------------|........|",
	"|........|      |      |.....|.....|      |      |........|",
	"|........|      |      |.....|.....|      |      |........|",
	"|........|-------------|.....-.....|-------------|........|",
	"|......................................................o..|",
	"|........|-------------|.....-.....|-------------|........|",
	"|........|      |      |.....|.....|      |      |........|",
	"|........|      |      |.....|.....|      |      |........|",
	"|........|-------------|.....-.....|-------------|........|",
	"...........................................................",
	".............---------------------------------.............",
	"...........................................................",
	"|..............|----------______----------|...............|",
	"|..............|                          |.........o.....|",
	"|..o...........|                          |...............|",
	"|..............|----------______----------|...............|",
	"|............................o............................|",
	"|........|-------------|.....-.....|-------------|........|",
	"|........|      |      |.....|.....|      |      |........|",
	"|........|      |      |.....|.....|      |      |........|",
	"|........|-------------|.....-.....|-------------|........|",
	"|.............o...........................................|",
	"|........|-------------|.....-.....|-------------|........|",
	"|........|      |      |.....|.....|      |      |........|",
	"|........|      |      |.....|.....|      |      |........|",
	"|........|-------------|.....-.....|-------------|........|",
	"|..................................................o......|",
	"----------------------------...----------------------------",
};
char map_copy[m][n];
int last_movement = KEY_RIGHT;
                                     //ghost
ghost::~ghost() {}					

int management::score = 0;

void to_target(int a, int b, char shape, int& ghost_x_position, int& ghost_y_position, int& temp_x, int& temp_y, char& temp, bool& check) {
	map[ghost_x_position][ghost_y_position] = shape;
	int final_x_position = a, final_y_position = b;
	if (temp == 'G' || temp == 'B' || temp == 'I' || temp == 'C' || temp == 'P')
		temp = ' ';
	if (temp_x == ghost_x_position && ghost_y_position == temp_y) {
		if (ghost_x_position > final_x_position) {
			if ((map[ghost_x_position - 1][ghost_y_position] != '-' && map[ghost_x_position - 1][ghost_y_position] != '|') &&
				(map[ghost_x_position - 1][ghost_y_position] != 'G' && map[ghost_x_position - 1][ghost_y_position] != 'I'
					&& map[ghost_x_position - 1][ghost_y_position] != 'B' && map[ghost_x_position - 1][ghost_y_position] != 'C') && !check) {
					map[ghost_x_position][ghost_y_position] = temp;
					temp = map[ghost_x_position - 1][ghost_y_position];
					map[ghost_x_position - 1][ghost_y_position] = shape;
					ghost_x_position--;
					temp_x--;
			}
			else {
				int i;
				if (ghost_y_position > final_y_position) {
					for (i = ghost_y_position - 1; (map[ghost_x_position - 1][i] == '-' || map[ghost_x_position - 1][i] == '|')
						&& (map[ghost_x_position][i] != '-' && map[ghost_x_position][i] != '|') && i > 1; i--);
					if (map[ghost_x_position - 1][i] != '-' && map[ghost_x_position - 1][i] != '|') {
						temp_y = i;
					}
					else {
						for (i = ghost_y_position - 1; (map[ghost_x_position - 1][i] == '-' || map[ghost_x_position - 1][i] == '|')
							&& (map[ghost_x_position][i] != '-' && map[ghost_x_position][i] != '|') && i < 58; i++);
						temp_y = i;
					}
				}
				else if (ghost_y_position <= final_y_position) {
					for (i = ghost_y_position - 1; (map[ghost_x_position - 1][i] == '-' || map[ghost_x_position - 1][i] == '|')
						&& (map[ghost_x_position][i + 1] != '-' && map[ghost_x_position][i + 1] != '|') && i < 58; i++);

					if (map[ghost_x_position - 1][i] != '-' && map[ghost_x_position - 1][i] != '|') {
						temp_y = i;
					}
					else {
						for (i = ghost_y_position; (map[ghost_x_position - 1][i] == '-' || map[ghost_x_position - 1][i] == '|')
							&& (map[ghost_x_position][i - 1] != '-' && map[ghost_x_position][i - 1] != '|') && i > 1; i--);
						temp_y = i;
					}
				}
			}
		}
		else if (ghost_x_position == final_x_position) {
			if (ghost_y_position < final_y_position) {
				if ((map[ghost_x_position][ghost_y_position + 1] != '-' && map[ghost_x_position][ghost_y_position + 1] != '|')&& 
					(map[ghost_x_position][ghost_y_position + 1] != 'G' && map[ghost_x_position][ghost_y_position + 1] != 'I'
					&& map[ghost_x_position][ghost_y_position + 1] != 'B' && map[ghost_x_position][ghost_y_position + 1] != 'C')) {
						map[ghost_x_position][ghost_y_position] = temp;
						temp = map[ghost_x_position][ghost_y_position + 1];
						map[ghost_x_position][ghost_y_position + 1] = shape;
						ghost_y_position++;
						temp_y++;
				}
				else {
					int i;
						for (i = ghost_x_position; (map[i][ghost_y_position + 1] == '-' || map[i][ghost_y_position + 1] == '|')
							&& (map[i + 1][ghost_y_position] != '-' && map[i + 1][ghost_y_position] != '|') && i < 28; i++);

						if (map[i][ghost_y_position + 1] != '-' && map[i][ghost_y_position + 1] != '|')
							temp_x = i;
						else {
							for (i = ghost_x_position; (map[i][ghost_y_position + 1] == '-' || map[i][ghost_y_position + 1] == '|')
								&& (map[i - 1][ghost_y_position] != '-' && map[i - 1][ghost_y_position] != '|') && i > 1; i--);
							temp_x = i;
						}
						check = true;
				}
			}
			else if (ghost_y_position > final_y_position) {
				if ((map[ghost_x_position][ghost_y_position - 1] != '-' && map[ghost_x_position][ghost_y_position - 1] != '|')&& 
					(map[ghost_x_position][ghost_y_position - 1] != 'G' && map[ghost_x_position][ghost_y_position - 1] != 'I'
					&& map[ghost_x_position][ghost_y_position - 1] != 'B' && map[ghost_x_position][ghost_y_position - 1] != 'C')) {
						map[ghost_x_position][ghost_y_position] = temp;
						temp = map[ghost_x_position][ghost_y_position - 1];
						map[ghost_x_position][ghost_y_position - 1] = shape;
						ghost_y_position--;
						temp_y--;
				}
				else {
					int i;
						for (i = ghost_x_position; (map[i][ghost_y_position - 1] == '-' || map[i][ghost_y_position - 1] == '|')
							&& (map[i + 1][ghost_y_position] != '-' && map[i + 1][ghost_y_position] != '|') && i < 28; i++);

						if (map[i][ghost_y_position - 1] != '-' && map[i][ghost_y_position - 1] != '|')
							temp_x = i;
						else {
							for (i = ghost_x_position; (map[i][ghost_y_position - 1] == '-' || map[i][ghost_y_position - 1] == '|')
								&& (map[i - 1][ghost_y_position] != '-' && map[i - 1][ghost_y_position] != '|') && i > 1; i--);
							temp_x = i;
						}
						check = true;
				}
			}
		}
		else {
			if ((map[ghost_x_position + 1][ghost_y_position] != '-' && map[ghost_x_position + 1][ghost_y_position] != '|')&&
				(map[ghost_x_position + 1][ghost_y_position] != 'G' && map[ghost_x_position + 1][ghost_y_position] != 'I'
				&& map[ghost_x_position + 1][ghost_y_position] != 'B' && map[ghost_x_position + 1][ghost_y_position] != 'C') && !check) {
					map[ghost_x_position][ghost_y_position] = temp;
					temp = map[ghost_x_position + 1][ghost_y_position];
					map[ghost_x_position + 1][ghost_y_position] = shape;
					ghost_x_position++;
					temp_x++;
			}
			else {
				int i;
				if (ghost_y_position > final_y_position) {
					for (i = ghost_y_position; (map[ghost_x_position + 1][i] == '-' || map[ghost_x_position + 1][i] == '|')
						&& (map[ghost_x_position][i - 1] != '-' && map[ghost_x_position][i - 1] != '|') && i > 1; i--);

					if (map[ghost_x_position + 1][i] != '-' && map[ghost_x_position + 1][i] != '|') {
						temp_y = i;
					}
					else {
						for (i = ghost_y_position; (map[ghost_x_position + 1][i] == '-' || map[ghost_x_position + 1][i] == '|')
							&& (map[ghost_x_position][i + 1] != '-' && map[ghost_x_position][i + 1] != '|') && i < 58; i++);
						temp_y = i;
					}
				}
				else if (ghost_y_position <= final_y_position) {
					for (i = ghost_y_position; (map[ghost_x_position + 1][i] == '-' || map[ghost_x_position + 1][i] == '|')
						&& (map[ghost_x_position][i + 1] != '-' && map[ghost_x_position][i + 1] != '|') && i < 58; i++);

					if (map[ghost_x_position + 1][i] != '-' && map[ghost_x_position + 1][i] != '|') {
						temp_y = i;
					}
					else {
						for (i = ghost_y_position; (map[ghost_x_position + 1][i] == '-' || map[ghost_x_position + 1][i] == '|')
							&& (map[ghost_x_position][i - 1] != '-' && map[ghost_x_position][i - 1] != '|') && i > 1; i--);
						temp_y = i;
					}
				}
			}
		}
	}
	else {
		if (temp_x != ghost_x_position) {
			if (temp_x > ghost_x_position&& (map[ghost_x_position + 1][ghost_y_position] != 'G' && map[ghost_x_position + 1][ghost_y_position] != 'I'
				&& map[ghost_x_position + 1][ghost_y_position] != 'B' && map[ghost_x_position + 1][ghost_y_position] != 'C' )) {
					map[ghost_x_position][ghost_y_position] = temp;
					temp = map[ghost_x_position + 1][ghost_y_position];
					map[ghost_x_position + 1][ghost_y_position] = shape;
					ghost_x_position++;
			}
			else {
				if (map[ghost_x_position - 1][ghost_y_position] != 'G' && map[ghost_x_position - 1][ghost_y_position] != 'I'
					&& map[ghost_x_position - 1][ghost_y_position] != 'B' && map[ghost_x_position - 1][ghost_y_position] != 'C' ) {
					map[ghost_x_position][ghost_y_position] = temp;
					temp = map[ghost_x_position - 1][ghost_y_position];
					map[ghost_x_position - 1][ghost_y_position] = shape;
					ghost_x_position--;
				}

			}
		}
		else if (temp_y != ghost_y_position) {
			check = false;
			if (temp_y > ghost_y_position&& (map[ghost_x_position][ghost_y_position + 1] != 'G' && map[ghost_x_position][ghost_y_position + 1] != 'I'
				&& map[ghost_x_position][ghost_y_position + 1] != 'B' && map[ghost_x_position][ghost_y_position + 1] != 'C')) {
					map[ghost_x_position][ghost_y_position] = temp;
					temp = map[ghost_x_position][ghost_y_position + 1];
					map[ghost_x_position][ghost_y_position + 1] = shape;
					ghost_y_position++;
			}
			else {
				if (map[ghost_x_position][ghost_y_position - 1] != 'G' && map[ghost_x_position][ghost_y_position - 1] != 'I'
					&& map[ghost_x_position][ghost_y_position - 1] != 'B' && map[ghost_x_position][ghost_y_position - 1] != 'C') {
					map[ghost_x_position][ghost_y_position] = temp;
					temp = map[ghost_x_position][ghost_y_position - 1];
					map[ghost_x_position][ghost_y_position - 1] = shape;
					ghost_y_position--;
				}
			}
		}
	}
}

blinky::~blinky() {}			//blinky
blinky::blinky(int i, int j, char k, char l, bool m) {
	ghost_x_axis = i; ghost_y_axis = j;
	temporary_x_position = i;
	temporary_y_position = j;
	temp = k;
	ghost_shape = l;
	to_check = false;
}
void blinky::chase_mode(pacman& obj) {
	int a = obj.pacman_x_axis;
	int b = obj.pacman_y_axis;
	to_target(a, b, ghost_shape, ghost_x_axis, ghost_y_axis, temporary_x_position, temporary_y_position, temp,to_check);
}                        //1. directly chases pacman
void blinky:: scatter_mode(){						//2. top right
	to_target(1, 56, ghost_shape, ghost_x_axis, ghost_y_axis, temporary_x_position, temporary_y_position, temp, to_check);
	if (ghost_x_axis == 1 && ghost_y_axis == 56)
		is_scatter_use = true;
}
void blinky:: frighten_mode(){
	if ((map[ghost_x_axis - 1][ghost_y_axis] != '-' && map[ghost_x_axis - 1][ghost_y_axis] != '|') &&
		(map[ghost_x_axis - 1][ghost_y_axis] != 'G' && map[ghost_x_axis - 1][ghost_y_axis] != 'I'
			&& map[ghost_x_axis - 1][ghost_y_axis] != 'B' && map[ghost_x_axis - 1][ghost_y_axis] != 'C') && ghost_x_axis > 0) {
		map[ghost_x_axis][ghost_y_axis] = temp;
		temp = map[ghost_x_axis - 1][ghost_y_axis];
		map[ghost_x_axis - 1][ghost_y_axis] = ghost_shape;
		ghost_x_axis--;
	}
	else if ((map[ghost_x_axis + 1][ghost_y_axis] != '-' && map[ghost_x_axis + 1][ghost_y_axis] != '|') &&
		(map[ghost_x_axis + 1][ghost_y_axis] != 'G' && map[ghost_x_axis + 1][ghost_y_axis] != 'I'
			&& map[ghost_x_axis + 1][ghost_y_axis] != 'B' && map[ghost_x_axis + 1][ghost_y_axis] != 'C') && ghost_x_axis < 29) {
		map[ghost_x_axis][ghost_y_axis] = temp;
		temp = map[ghost_x_axis + 1][ghost_y_axis];
		map[ghost_x_axis + 1][ghost_y_axis] = ghost_shape;
		ghost_x_axis++;
	}
	else if ((map[ghost_x_axis][ghost_y_axis + 1] != '-' && map[ghost_x_axis][ghost_y_axis + 1] != '|') &&
		(map[ghost_x_axis][ghost_y_axis + 1] != 'G' && map[ghost_x_axis][ghost_y_axis + 1] != 'I'
			&& map[ghost_x_axis][ghost_y_axis + 1] != 'B' && map[ghost_x_axis][ghost_y_axis + 1] != 'C') && ghost_y_axis < 58) {
		map[ghost_x_axis][ghost_y_axis] = temp;
		temp = map[ghost_x_axis][ghost_y_axis + 1];
		map[ghost_x_axis][ghost_y_axis + 1] = ghost_shape;
		ghost_y_axis++;
	}
	else  if ((map[ghost_x_axis][ghost_y_axis - 1] != '-' && map[ghost_x_axis][ghost_y_axis - 1] != '|') &&
		(map[ghost_x_axis][ghost_y_axis - 1] != 'G' && map[ghost_x_axis][ghost_y_axis - 1] != 'I'
			&& map[ghost_x_axis][ghost_y_axis - 1] != 'B' && map[ghost_x_axis][ghost_y_axis - 1] != 'C') && ghost_y_axis > 0) {
		map[ghost_x_axis][ghost_y_axis] = temp;
		temp = map[ghost_x_axis][ghost_y_axis - 1];
		map[ghost_x_axis][ghost_y_axis - 1] = ghost_shape;
		ghost_y_axis--;
	}

}

pinky::~pinky(){}
pinky::pinky(int i, int j, char k, char l, bool m) {
	ghost_x_axis = i; ghost_y_axis = j;
	temporary_x_position = i;
	temporary_y_position = j;
	temp = k;
	ghost_shape = l;
	to_check = m;
}
void pinky::chase_mode(pacman& obj){                          //1. moves a few steps ahead
	int a = obj.pacman_x_axis;
	int b = obj.pacman_y_axis;
	to_target(a, b, ghost_shape, ghost_x_axis, ghost_y_axis, temporary_x_position, temporary_y_position, temp, to_check);
}
void pinky::scatter_mode(){							//2. top left
	to_target(1,2 , ghost_shape, ghost_x_axis, ghost_y_axis, temporary_x_position, temporary_y_position, temp, to_check);
	if (ghost_x_axis == 1 && ghost_y_axis == 2)
		is_scatter_use = true;
}                       
void pinky::frighten_mode(){
	if ((map[ghost_x_axis + 1][ghost_y_axis] != '-' && map[ghost_x_axis + 1][ghost_y_axis] != '|') &&
		(map[ghost_x_axis + 1][ghost_y_axis] != 'G' && map[ghost_x_axis + 1][ghost_y_axis] != 'I'
			&& map[ghost_x_axis + 1][ghost_y_axis] != 'B' && map[ghost_x_axis + 1][ghost_y_axis] != 'C')&& ghost_x_axis < 29) {
		map[ghost_x_axis][ghost_y_axis] = temp;
		temp = map[ghost_x_axis + 1][ghost_y_axis];
		map[ghost_x_axis + 1][ghost_y_axis] = ghost_shape;
		ghost_x_axis++;
	}
	else if ((map[ghost_x_axis - 1][ghost_y_axis] != '-' && map[ghost_x_axis - 1][ghost_y_axis] != '|') &&
		(map[ghost_x_axis - 1][ghost_y_axis] != 'G' && map[ghost_x_axis - 1][ghost_y_axis] != 'I'
			&& map[ghost_x_axis - 1][ghost_y_axis] != 'B' && map[ghost_x_axis - 1][ghost_y_axis] != 'C')&& ghost_x_axis > 0) {
		map[ghost_x_axis][ghost_y_axis] = temp;
		temp = map[ghost_x_axis - 1][ghost_y_axis];
		map[ghost_x_axis - 1][ghost_y_axis] = ghost_shape;
		ghost_x_axis--;
	}
	else if ((map[ghost_x_axis][ghost_y_axis + 1] != '-' && map[ghost_x_axis][ghost_y_axis + 1] != '|') &&
		(map[ghost_x_axis][ghost_y_axis + 1] != 'G' && map[ghost_x_axis][ghost_y_axis + 1] != 'I'
			&& map[ghost_x_axis][ghost_y_axis + 1] != 'B' && map[ghost_x_axis][ghost_y_axis + 1] != 'C') && ghost_y_axis < 58) {
		map[ghost_x_axis][ghost_y_axis] = temp;
		temp = map[ghost_x_axis][ghost_y_axis + 1];
		map[ghost_x_axis][ghost_y_axis + 1] = ghost_shape;
		ghost_y_axis++;
	}
	else  if ((map[ghost_x_axis][ghost_y_axis - 1] != '-' && map[ghost_x_axis][ghost_y_axis - 1] != '|') &&
		(map[ghost_x_axis][ghost_y_axis - 1] != 'G' && map[ghost_x_axis][ghost_y_axis - 1] != 'I'
			&& map[ghost_x_axis][ghost_y_axis - 1] != 'B' && map[ghost_x_axis][ghost_y_axis - 1] != 'C') && ghost_y_axis > 0) {
		map[ghost_x_axis][ghost_y_axis] = temp;
		temp = map[ghost_x_axis][ghost_y_axis - 1];
		map[ghost_x_axis][ghost_y_axis - 1] = ghost_shape;
		ghost_y_axis--;
	}
}

inky::~inky(){}
inky::inky(int i, int j, char k, char l, bool m) {
	ghost_x_axis = i; ghost_y_axis = j;
	temporary_x_position = i;
	temporary_y_position = j;
	temp = k;
	ghost_shape = l;
	to_check = m;
}
void inky::chase_mode(pacman& obj){                          //1. moves unpredictably
	int a = obj.pacman_x_axis;
	int b = obj.pacman_y_axis;
	to_target(a, b, ghost_shape, ghost_x_axis, ghost_y_axis, temporary_x_position, temporary_y_position, temp, to_check);
}
void inky::scatter_mode() {                        //2. bottom right
	to_target(28, 56, ghost_shape, ghost_x_axis, ghost_y_axis, temporary_x_position, temporary_y_position, temp, to_check);
	if (ghost_x_axis == 28 && ghost_y_axis == 56)
		is_scatter_use = true;
}
void inky::frighten_mode(){
	if ((map[ghost_x_axis][ghost_y_axis + 1] != '-' && map[ghost_x_axis][ghost_y_axis + 1] != '|') &&
		(map[ghost_x_axis][ghost_y_axis + 1] != 'G' && map[ghost_x_axis][ghost_y_axis + 1] != 'I'
			&& map[ghost_x_axis][ghost_y_axis + 1] != 'B' && map[ghost_x_axis][ghost_y_axis + 1] != 'C') && ghost_y_axis < 58) {
		map[ghost_x_axis][ghost_y_axis] = temp;
		temp = map[ghost_x_axis][ghost_y_axis + 1];
		map[ghost_x_axis][ghost_y_axis + 1] = ghost_shape;
		ghost_y_axis++;
	}
	else if ((map[ghost_x_axis + 1][ghost_y_axis] != '-' && map[ghost_x_axis + 1][ghost_y_axis] != '|') &&
		(map[ghost_x_axis + 1][ghost_y_axis] != 'G' && map[ghost_x_axis + 1][ghost_y_axis] != 'I'
			&& map[ghost_x_axis + 1][ghost_y_axis] != 'B' && map[ghost_x_axis + 1][ghost_y_axis] != 'C') && ghost_x_axis < 29) {
		map[ghost_x_axis][ghost_y_axis] = temp;
		temp = map[ghost_x_axis + 1][ghost_y_axis];
		map[ghost_x_axis + 1][ghost_y_axis] = ghost_shape;
		ghost_x_axis++;
	}
	else if ((map[ghost_x_axis - 1][ghost_y_axis] != '-' && map[ghost_x_axis - 1][ghost_y_axis] != '|') &&
		(map[ghost_x_axis - 1][ghost_y_axis] != 'G' && map[ghost_x_axis - 1][ghost_y_axis] != 'I'
			&& map[ghost_x_axis - 1][ghost_y_axis] != 'B' && map[ghost_x_axis - 1][ghost_y_axis] != 'C')&& ghost_x_axis > 0) {
		map[ghost_x_axis][ghost_y_axis] = temp;
		temp = map[ghost_x_axis - 1][ghost_y_axis];
		map[ghost_x_axis - 1][ghost_y_axis] = ghost_shape;
		ghost_x_axis--;
	}
	else  if ((map[ghost_x_axis][ghost_y_axis - 1] != '-' && map[ghost_x_axis][ghost_y_axis - 1] != '|') &&
		(map[ghost_x_axis][ghost_y_axis - 1] != 'G' && map[ghost_x_axis][ghost_y_axis - 1] != 'I'
			&& map[ghost_x_axis][ghost_y_axis - 1] != 'B' && map[ghost_x_axis][ghost_y_axis - 1] != 'C') && ghost_y_axis > 0) {
		map[ghost_x_axis][ghost_y_axis] = temp;
		temp = map[ghost_x_axis][ghost_y_axis - 1];
		map[ghost_x_axis][ghost_y_axis - 1] = ghost_shape;
		ghost_y_axis--;
	}

}

clyde::~clyde(){}
clyde::clyde(int i, int j, char k, char l, bool m) {
	ghost_x_axis = i; ghost_y_axis = j;
	temporary_x_position = i;
	temporary_y_position = j;
	temp = k;
	ghost_shape = l;
	to_check = m;
}
void clyde::chase_mode(pacman& obj){                         //1. moves towards pacman -> (far away) & moves away (close)
	int a = obj.pacman_x_axis;
	int b = obj.pacman_y_axis;
	to_target(a, b, ghost_shape, ghost_x_axis, ghost_y_axis, temporary_x_position, temporary_y_position, temp, to_check);
}
void clyde::scatter_mode(){                       //2. bottom left
	to_target(28, 2, ghost_shape, ghost_x_axis, ghost_y_axis, temporary_x_position, temporary_y_position, temp, to_check);
	if (ghost_x_axis == 28 && ghost_y_axis == 2)
		is_scatter_use = true;
}
void clyde::frighten_mode(){
	if ((map[ghost_x_axis][ghost_y_axis - 1] != '-' && map[ghost_x_axis][ghost_y_axis - 1] != '|') &&
		(map[ghost_x_axis][ghost_y_axis - 1] != 'G' && map[ghost_x_axis][ghost_y_axis - 1] != 'I'
			&& map[ghost_x_axis][ghost_y_axis - 1] != 'B' && map[ghost_x_axis][ghost_y_axis - 1] != 'C') && ghost_y_axis > 0) {
		map[ghost_x_axis][ghost_y_axis] = temp;
		temp = map[ghost_x_axis][ghost_y_axis - 1];
		map[ghost_x_axis][ghost_y_axis - 1] = ghost_shape;
		ghost_y_axis--;
	}
	
	else if ((map[ghost_x_axis - 1][ghost_y_axis] != '-' && map[ghost_x_axis - 1][ghost_y_axis] != '|') &&
		(map[ghost_x_axis - 1][ghost_y_axis] != 'G' && map[ghost_x_axis - 1][ghost_y_axis] != 'I'
			&& map[ghost_x_axis - 1][ghost_y_axis] != 'B' && map[ghost_x_axis - 1][ghost_y_axis] != 'C')&& ghost_x_axis > 0) {
		map[ghost_x_axis][ghost_y_axis] = temp;
		temp = map[ghost_x_axis - 1][ghost_y_axis];
		map[ghost_x_axis - 1][ghost_y_axis] = ghost_shape;
		ghost_x_axis--;
	}
	else if ((map[ghost_x_axis][ghost_y_axis + 1] != '-' && map[ghost_x_axis][ghost_y_axis + 1] != '|') &&
		(map[ghost_x_axis][ghost_y_axis + 1] != 'G' && map[ghost_x_axis][ghost_y_axis + 1] != 'I'
			&& map[ghost_x_axis][ghost_y_axis + 1] != 'B' && map[ghost_x_axis][ghost_y_axis + 1] != 'C')&& ghost_y_axis < 58) {
		map[ghost_x_axis][ghost_y_axis] = temp;
		temp = map[ghost_x_axis][ghost_y_axis + 1];
		map[ghost_x_axis][ghost_y_axis + 1] = ghost_shape;
		ghost_y_axis++;
	}
	else  if ((map[ghost_x_axis + 1][ghost_y_axis] != '-' && map[ghost_x_axis + 1][ghost_y_axis] != '|') &&
		(map[ghost_x_axis + 1][ghost_y_axis] != 'G' && map[ghost_x_axis + 1][ghost_y_axis] != 'I'
			&& map[ghost_x_axis + 1][ghost_y_axis] != 'B' && map[ghost_x_axis + 1][ghost_y_axis] != 'C')&& ghost_x_axis < 29) {
		map[ghost_x_axis][ghost_y_axis] = temp;
		temp = map[ghost_x_axis + 1][ghost_y_axis];
		map[ghost_x_axis + 1][ghost_y_axis] = ghost_shape;
		ghost_x_axis++;
	}
}

void gotoxy(int x, int y) {
	HANDLE hStdout = GetStdHandle(STD_OUTPUT_HANDLE);
	COORD position = { x, y };

	SetConsoleCursorPosition(hStdout, position);
}

void write_file(){
	fstream write_score_in_file("hightest score.txt", ios::in | ios::out);

	if (write_score_in_file.is_open()) {
		int copy;
		write_score_in_file >> copy;
		write_score_in_file.seekg(ios::beg);
		if (copy < management::score) 
			write_score_in_file << management::score;
		else
			write_score_in_file << copy;
		cout << "Highest Score : " << copy;
	}
	write_score_in_file.close();
}
void print(char a,int x,int y){
	HANDLE console_color;
	console_color = GetStdHandle(STD_OUTPUT_HANDLE);
	switch (a) {
	case '-':
	case '|':
		SetConsoleTextAttribute(console_color, 1);
		break;
	case '_':
		SetConsoleTextAttribute(console_color, 15);
		break;
	case '.':
		SetConsoleTextAttribute(console_color, 6);
		break;
	case 'o':
		SetConsoleTextAttribute(console_color, 4);
		break;
	case 'P':
		SetConsoleTextAttribute(console_color, 14);
		break;
	case 'G':
		SetConsoleTextAttribute(console_color, 13);
		break;
	case 'C':
		SetConsoleTextAttribute(console_color, 15);
		break;
	case 'B':
		SetConsoleTextAttribute(console_color, 8);
		break;
	case 'I':
		SetConsoleTextAttribute(console_color, 11);
		break;
	}
	gotoxy(y, x);
	cout << a;
}

pacman::pacman(int i, int j,int k , bool l , bool m){
	pacman_x_axis = i; pacman_y_axis = j;
	pacman_lives = k;
	is_eat_bonus = l;
	is_frightened_use = m;
}
pacman::~pacman(){}
void pacman::movements(){	   //to control pacman's movement
	map[pacman_x_axis][pacman_y_axis] = 'P';
	switch (last_movement) {
	case KEY_UP: {
		if (map[pacman_x_axis - 1][pacman_y_axis] != '|' && map[pacman_x_axis - 1][pacman_y_axis] != '-' && map[pacman_x_axis - 1][pacman_y_axis] != '_') {
			if (map[pacman_x_axis - 1][pacman_y_axis] == '.')
				management::score++;
			if (map[pacman_x_axis - 1][pacman_y_axis] == 'o') {
				management::score += 5;
				is_eat_bonus = true;
				is_frightened_use = true;
			}
			map[pacman_x_axis][pacman_y_axis] = ' ';
			if (pacman_y_axis == 28 || pacman_y_axis == 29 || pacman_y_axis == 30) {
				if (pacman_x_axis == 0) {
					pacman_x_axis = 29;
				}
				else
					pacman_x_axis--;
			}
			else
				pacman_x_axis--;
		}
		break;
	}
	case KEY_DOWN: {
		if (map[pacman_x_axis + 1][pacman_y_axis] != '|' && map[pacman_x_axis + 1][pacman_y_axis] != '-' && map[pacman_x_axis + 1][pacman_y_axis] != '_') {
			if (map[pacman_x_axis + 1][pacman_y_axis] == '.')
				management::score++;
			if (map[pacman_x_axis + 1][pacman_y_axis] == 'o') {
				management::score += 5;
				is_eat_bonus = true;
				is_frightened_use = true;
			}
			map[pacman_x_axis][pacman_y_axis] = ' ';
			if (pacman_y_axis == 28 || pacman_y_axis == 29 || pacman_y_axis == 30) {
				if (pacman_x_axis == 29) {
					pacman_x_axis = 0;
				}
				else
					pacman_x_axis++;
			}
			else
				pacman_x_axis++;
		}
		break;
	}
	case KEY_RIGHT: {
		if (map[pacman_x_axis][pacman_y_axis + 1] != '|' && map[pacman_x_axis][pacman_y_axis + 1] != '-' && map[pacman_x_axis][pacman_y_axis + 1] != '_') {
			if (map[pacman_x_axis][pacman_y_axis + 1] == '.')
				management::score++;
			if (map[pacman_x_axis][pacman_y_axis + 1] == 'o') {
				management::score += 5;
				is_eat_bonus = true;
				is_frightened_use = true;
			}
			map[pacman_x_axis][pacman_y_axis] = ' ';
			if (pacman_x_axis == 11 || pacman_x_axis == 12 || pacman_x_axis == 13) {
				if (pacman_y_axis == 58) {
					pacman_y_axis = 0;
				}
				else
					pacman_y_axis++;
			}
			else
				pacman_y_axis++;
		}
		break;
	}
	case KEY_LEFT: {
		if (map[pacman_x_axis][pacman_y_axis - 1] != '|' && map[pacman_x_axis][pacman_y_axis - 1] != '-' && map[pacman_x_axis][pacman_y_axis - 1] != '_') {
			if (map[pacman_x_axis][pacman_y_axis - 1] == '.')
				management::score++;
			if (map[pacman_x_axis][pacman_y_axis - 1] == 'o') {
				management::score += 5;
				is_eat_bonus = true;
				is_frightened_use = true;
			}
			map[pacman_x_axis][pacman_y_axis] = ' ';
			if (pacman_x_axis == 11 || pacman_x_axis == 12 || pacman_x_axis == 13) {
				if (pacman_y_axis == 0) {
					pacman_y_axis = 58;
				}
				else
					pacman_y_axis--;
			}
			else
				pacman_y_axis--;
		}
		break;
	}
	}
	map[pacman_x_axis][pacman_y_axis] = 'P';
	if (_kbhit() != 0) {
		int copy1 = last_movement;
		last_movement = _getch();
		if (last_movement != KEY_UP && last_movement != KEY_DOWN && last_movement != KEY_RIGHT && last_movement != KEY_LEFT && last_movement != ESC)
			last_movement = copy1;
	}

}                      

management::~management(){}

void display(pacman& obj1, ghost* obj2, ghost* obj3, ghost* obj4, ghost* obj5, management& obj6){
	for (int i = 0; i < m; i++) {
		strcpy_s(map_copy[i], map[i]);
	}
	int chaserun = 0;
	HANDLE console_color;
	console_color = GetStdHandle(STD_OUTPUT_HANDLE);
	auto time = chrono::system_clock::now();
	while (last_movement != ESC && obj1.pacman_lives > 0) {
		obj1.movements();
		if (obj1.is_eat_bonus) {
			if (obj1.is_frightened_use) {
				time = chrono::system_clock::now();
				obj1.is_frightened_use = false;
			}
			gotoxy(31, 15);
			cout << 10 - timeduration(chrono::system_clock::now(), time);
			if (obj2->ghost_x_axis != 16 || obj2->ghost_y_axis != 39)
				obj2->frighten_mode();
			else
				map[obj2->ghost_x_axis][obj2->ghost_y_axis] = 'B';
			if (obj3->ghost_x_axis != 16 || obj3->ghost_y_axis != 31)
				obj3->frighten_mode();
			else
				map[obj3->ghost_x_axis][obj3->ghost_y_axis] = 'G';
			if (obj4->ghost_x_axis != 16 || obj4->ghost_y_axis != 23)
				obj4->frighten_mode();
			else
				map[obj4->ghost_x_axis][obj4->ghost_y_axis] = 'I';
			if (obj5->ghost_x_axis != 16 || obj5->ghost_y_axis != 17)
				obj5->frighten_mode();
			else
				map[obj5->ghost_x_axis][obj5->ghost_y_axis] = 'C';
			if (obj2->ghost_x_axis == obj1.pacman_x_axis && obj2->ghost_y_axis == obj1.pacman_y_axis) {
				Beep(1000, 100);
				management::score += 20;
				obj2->temp = ' ';
				map[obj2->ghost_x_axis][obj2->ghost_y_axis] = obj2->temp;
				obj2->ghost_x_axis = 16;
				obj2->ghost_y_axis = 39;
				obj2->temporary_x_position = obj2->ghost_x_axis;
				obj2->temporary_y_position = obj2->ghost_y_axis;
				obj2->is_scatter_use = false;
			}
			if (obj3->ghost_x_axis == obj1.pacman_x_axis && obj3->ghost_y_axis == obj1.pacman_y_axis) {
				Beep(1000, 100);
				management::score += 20;
				obj3->temp = ' ';
				map[obj3->ghost_x_axis][obj3->ghost_y_axis] = obj3->temp;
				obj3->ghost_x_axis = 16;
				obj3->ghost_y_axis = 31;
				obj3->temporary_x_position = obj3->ghost_x_axis;
				obj3->temporary_y_position = obj3->ghost_y_axis;
				obj3->is_scatter_use = false;
			}
			if (obj4->ghost_x_axis == obj1.pacman_x_axis && obj4->ghost_y_axis == obj1.pacman_y_axis) {
				Beep(1000, 100);
				management::score += 20;
				obj4->temp = ' ';
				map[obj4->ghost_x_axis][obj4->ghost_y_axis] = obj4->temp;
				obj4->ghost_x_axis = 16;
				obj4->ghost_y_axis = 23;
				obj4->temporary_x_position = obj4->ghost_x_axis;
				obj4->temporary_y_position = obj4->ghost_y_axis;
				obj4->is_scatter_use = false;
			}
			if (obj5->ghost_x_axis == obj1.pacman_x_axis && obj5->ghost_y_axis == obj1.pacman_y_axis) {
				Beep(1000, 100);
				management::score += 20;
				obj5->temp = ' ';
				map[obj5->ghost_x_axis][obj5->ghost_y_axis] = obj5->temp;
				obj5->ghost_x_axis = 16;
				obj5->ghost_y_axis = 17;
				obj5->temporary_x_position = obj5->ghost_x_axis;
				obj5->temporary_y_position = obj5->ghost_y_axis;
				obj5->is_scatter_use = false;
			}
			if (10 <= timeduration(chrono::system_clock::now(), time)) {
				obj1.is_eat_bonus = false;
				obj2->temporary_x_position = obj2->ghost_x_axis;
				obj2->temporary_y_position = obj2->ghost_y_axis;
				obj3->temporary_x_position = obj3->ghost_x_axis;
				obj3->temporary_y_position = obj3->ghost_y_axis;
				obj4->temporary_x_position = obj4->ghost_x_axis;
				obj4->temporary_y_position = obj4->ghost_y_axis;
				obj5->temporary_x_position = obj5->ghost_x_axis;
				obj5->temporary_y_position = obj5->ghost_y_axis;
			}
		}
		else {
			if (!obj2->is_scatter_use)
				obj2->scatter_mode();
			else 
				obj2->chase_mode(obj1);
			if (!obj3->is_scatter_use)
				obj3->scatter_mode();
			else if (chaserun % 2 == 0)
				obj3->chase_mode(obj1);
			if (!obj4->is_scatter_use)
				obj4->scatter_mode();
			else if(chaserun % 3 == 0)
				obj4->chase_mode(obj1);
			if (!obj5->is_scatter_use)
				obj5->scatter_mode();
			else if(chaserun % 4 == 0)
				obj5->chase_mode(obj1);
			if ((obj2->ghost_x_axis == obj1.pacman_x_axis && obj2->ghost_y_axis == obj1.pacman_y_axis) ||
				(obj3->ghost_x_axis == obj1.pacman_x_axis && obj3->ghost_y_axis == obj1.pacman_y_axis) ||
				(obj4->ghost_x_axis == obj1.pacman_x_axis && obj4->ghost_y_axis == obj1.pacman_y_axis) ||
				(obj5->ghost_x_axis == obj1.pacman_x_axis && obj5->ghost_y_axis == obj1.pacman_y_axis)) {
				obj1.pacman_lives--;
				map[obj1.pacman_x_axis][obj1.pacman_y_axis] = ' ';
				if (obj2->temp == 'P')
					obj2->temp = ' ';
				map[obj2->ghost_x_axis][obj2->ghost_y_axis] = obj2->temp;
				if (obj3->temp == 'P')
					obj3->temp = ' ';
				map[obj3->ghost_x_axis][obj3->ghost_y_axis] = obj3->temp;
				if (obj4->temp == 'P')
					obj4->temp = ' ';
				map[obj4->ghost_x_axis][obj4->ghost_y_axis] = obj4->temp;
				if (obj5->temp == 'P')
					obj5->temp = ' ';
				map[obj5->ghost_x_axis][obj5->ghost_y_axis] = obj5->temp;

				obj1.pacman_x_axis = 11;
				obj1.pacman_y_axis = 29;
				obj2->ghost_x_axis = 16;
				obj2->ghost_y_axis = 39;
				obj3->ghost_x_axis = 16;
				obj3->ghost_y_axis = 31;
				obj4->ghost_x_axis = 16;
				obj4->ghost_y_axis = 23;
				obj5->ghost_x_axis = 16;
				obj5->ghost_y_axis = 17;
				obj2->temp = ' ';
				obj3->temp = ' ';
				obj4->temp = ' ';
				obj5->temp = ' ';
				obj2->temporary_x_position = obj2->ghost_x_axis;
				obj2->temporary_y_position = obj2->ghost_y_axis;
				obj3->temporary_x_position = obj3->ghost_x_axis;
				obj3->temporary_y_position = obj3->ghost_y_axis;
				obj4->temporary_x_position = obj4->ghost_x_axis;
				obj4->temporary_y_position = obj4->ghost_y_axis;
				obj5->temporary_x_position = obj5->ghost_x_axis;
				obj5->temporary_y_position = obj5->ghost_y_axis;
				obj2->is_scatter_use = false;
				obj3->is_scatter_use = false;
				obj4->is_scatter_use = false;
				obj5->is_scatter_use = false;
				Sleep(2000);
			}
		}
		for (int i = 0; i < m; i++) {
			for (int j = 0; j < n-1; j++) {
				if (obj1.is_eat_bonus&&(map[i][j] == 'B'|| map[i][j] == 'G'||
					map[i][j] == 'I'|| map[i][j] == 'C')) {
					SetConsoleTextAttribute(console_color, 1);
					gotoxy(j, i);
					cout << map[i][j];
				}
				else
					print(map[i][j], i, j);
			}
		}
		gotoxy(65, 0);
		SetConsoleTextAttribute(console_color, 240);
		cout << "PAC-MAN.";
		gotoxy(65, 1);
		SetConsoleTextAttribute(console_color, 243);
		cout << "Made By Laiba Najeeb Khan & Muhammad Mateen.";
		SetConsoleTextAttribute(console_color, 12);
		gotoxy(65, 3);
		write_file();
		gotoxy(65, 5);
		cout <<"Total Score : " << management::score;
		gotoxy(65, 4);
		cout << "Remaining lives : " << obj1.pacman_lives;
		chaserun++;
	}
	management::score = 0;
	for (int i = 0; i < m; i++) {
		strcpy_s(map[i], map_copy[i]);
	}
	last_movement = KEY_RIGHT;
	SetConsoleTextAttribute(console_color, 15);
	gotoxy(25, 15);
	cout << "Game End :(";
	Sleep(2000);
}