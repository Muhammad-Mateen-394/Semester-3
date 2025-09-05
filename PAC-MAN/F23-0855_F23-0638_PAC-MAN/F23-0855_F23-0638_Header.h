#pragma once                          // Muhammad Mateen && Laiba Najeeb Khan
#include<iostream>
#include<string>
#include<ctime>
#include<chrono>
#include<conio.h>
#include<Windows.h>
#include<fstream>
#include<stdexcept>
#include<mmsystem.h>

using namespace std;

#define KEY_UP 72                     
#define KEY_DOWN 80 
#define KEY_RIGHT 77
#define KEY_LEFT 75
#define ESC 27

double timeduration(chrono::system_clock::time_point time2, chrono::system_clock::time_point time1);
                 
                                                  //to calculate time  ^^^
class pacman;
class blinky;
class pinky;
class inky;
class clyde;
class management;

const int m = 30;
const int n = 60;


class ghost {
protected:
	char  ghost_shape;
	bool to_check;
public:
	virtual ~ghost();                                                                                                                   //virtual destructors
	int temporary_x_position, temporary_y_position; 
	int ghost_x_axis, ghost_y_axis;                                                                                                     //Abstract class -> pure virtual
	char temp;
	bool is_scatter_use = false;
	virtual void chase_mode(pacman& obj) = 0;     //1. to chase pacman
	virtual void scatter_mode() = 0;              //2. for ghosts (for their initial positions)
	virtual void frighten_mode() = 0;             //3. when pacman gains points , ghosts gets eaten , 
	                                              //returns to ghost house
};

class blinky :public ghost
{
public:
	blinky(int i = 16, int j = 39, char k = ' ', char l = 'B', bool m = false);
	~blinky();
	void chase_mode(pacman& obj);                            //1. directly chases pacman
	void scatter_mode();                          //2. top right
	void frighten_mode();
	
	friend void display(pacman& obj1, ghost* obj2, ghost* obj3, ghost* obj4, ghost* obj5, management& obj6);
};

class pinky :public ghost {
public:
	pinky(int i = 16, int j = 31, char k = ' ', char l = 'G', bool m = false);
	~pinky();
	void chase_mode(pacman& obj);                           //1. moves a few steps ahead
	void scatter_mode();                         //2. top left
	void frighten_mode();

	friend void display(pacman& obj1, ghost* obj2, ghost* obj3, ghost* obj4, ghost* obj5, management& obj6);
};

class inky :public ghost {
public:
	inky(int i = 16, int j = 23, char k = ' ', char l = 'I', bool m = false);
	~inky();
	void chase_mode(pacman& obj);                          //1. moves unpredictably
	void scatter_mode();                        //2. bottom right
	void frighten_mode();
	friend void display(pacman& obj1, ghost* obj2, ghost* obj3, ghost* obj4, ghost* obj5, management& obj6);
};

class clyde :public ghost {
public:
	clyde(int i = 16, int j = 17, char k = ' ', char l = 'C', bool m = false);
	~clyde();
	void chase_mode(pacman& obj);                         //1. moves towards pacman -> (far away) & moves away (close)
	void scatter_mode();                       //2. bottom left
	void frighten_mode();
	friend void display(pacman& obj1, ghost* obj2, ghost* obj3, ghost* obj4, ghost* obj5, management& obj6);
};

void write_file();                                                                                                                         //file handling 
void print(char a,int x,int y);
void gotoxy(int x, int y);

class pacman {
protected:
	bool is_frightened_use;;
	bool is_eat_bonus;
public:
	pacman(int i = 11, int j = 29, int k = 3, bool l = false, bool m = false);
	~pacman();
	int pacman_lives;
	int pacman_x_axis, pacman_y_axis;
	virtual void movements();                         //to control pacman's movement
	friend void display(pacman& obj1, ghost* obj2, ghost* obj3, ghost* obj4, ghost* obj5, management& obj6);
};

class management {
public:
	static int score;                                                                                                                      //static 
	~management();
	friend void display(pacman& obj1, ghost* obj2, ghost* obj3, ghost* obj4, ghost* obj5, management& obj6);                               //polymorphism & friend func
};

void display(pacman& obj1, ghost* obj2, ghost* obj3, ghost* obj4, ghost* obj5, management& obj6);