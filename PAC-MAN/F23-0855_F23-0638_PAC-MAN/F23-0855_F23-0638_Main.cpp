#include"F23-0855_F23-0638_Header.h"                 // Muhammad Mateen && Laiba Najeeb Khan

using namespace std;

int main() {                                  //main function
	HANDLE console_color;
	console_color = GetStdHandle(STD_OUTPUT_HANDLE);
	char choice;
	do {
		bool check;
		system("cls");
		SetConsoleTextAttribute(console_color, 15);
		cout << "============================================================" << endl;
		cout << "                   WELCOME TO PACMAN :)" << endl;
		cout << "============================================================" << endl;
		cout << "                      MAIN MENU :)" << endl;
		cout << "============================================================" << endl;
		cout << "              |  Press 1 - Start Game    |"  << endl;
		cout << "              |  Press 2 - Display Score |" << endl;
		cout << "              |  Press 3 - Controls      |" << endl;
		cout << "              |  Press 4 - Exit game     |" << endl;
		do {
			cout << "============================================================" << endl;
			cout << "              |   Enter your choice :)   |" << endl;
			cin >> choice;
		
			check = false;
			try {
				if (cin.peek() != '\n') {
					cout << "============================================================" << endl;
					while (cin.peek() != '\n')
						cin.ignore();
					check = true;
					throw exception("      | CHOICE cannot contain more than one characters :( |");
				}
				else if ((choice >= 'a' && choice <= 'z') || (choice >= 'A' && choice <= 'Z')) {
					check = true;
					cout << "============================================================" << endl;
					throw exception("      | CHOICE cannot contain alphabets :( |");
				}
				else if (isspace(choice) || ispunct(choice)) {
					check = true;
					cout << "============================================================" << endl;
					throw exception("      | CHOICE cannot be a space or a special charac :( |");
				}
				else if (static_cast<int>(choice) - 48 < 1 || static_cast<int>(choice) - 48 > 4) {
					check = true;
					cout << "============================================================" << endl;
					cin.ignore();
					throw exception("      | Choose CHOICE from 1 - 4 :( |");
				}
			}
			catch (exception e) {
				cout << e.what() << endl;
			}
		} while (check);
		system("cls");
		switch (static_cast<int>(choice) - 48){
		case 1: {
			string name;
			cin.ignore();
			do {
				try {
					cout << "============================================================" << endl;
					cout << "                | Enter your name: |" << endl;

					getline(cin, name);
					if (name.empty()) {
						cout << "============================================================" << endl;
						throw exception("     | Name cannot be left empty!!! |");
					}
					bool num = false;
					bool alphabet = false;
					bool mix = false;

					for (char ch : name) {
						if (ch >= '0' && ch <= '9') {
							num = true;
						}
						else if ((ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z') || (ch == ' ')) {
							alphabet = true;
						}
						else {
							cout << "============================================================" << endl;
							throw exception("     | Name cannot contain special characters!!! |");
						}
						if (num && alphabet) {
							mix = true;
							break;
						}
					}
					if (num && !alphabet) 
					{
						cout << "============================================================" << endl;
						throw exception("     | Name cannot contain only numbers!!! |");
					}
					if (!alphabet) 
					{
						cout << "============================================================" << endl;
						throw exception("     | Name cannot contain special characters!!! |");
					}
					if (mix) {
						cout << "============================================================" << endl;
						throw exception("     | Name cannot contain a mix of numbers and alphabets!! |");
					}
					break;
				}
				catch (exception e) {
					cout << e.what() << endl;
					cout << "                | Enter again :( |" << endl;
				}
			} while (true);
			system("cls");
			pacman pa;
			ghost* obj1 = new blinky;
			ghost* obj2 = new pinky;
			ghost* obj3 = new inky;
			ghost* obj4 = new clyde;
			management m;
			display(pa, obj1, obj2, obj3, obj4, m);
			Sleep(1000);
			system("cls");
			break;
		}
		case 2: {
			cout << "============================================================" << endl;
			write_file();
			cout << endl;
			cout << "============================================================" << endl;
			system("pause");
			break;
		}
		case 3: {
			cout << "============================================================" << endl;
			cout << "                        Controls :)" << endl;
			cout << "============================================================" << endl;
			cout << "            |  Press right key - to move right  |" << endl;
			cout << "            |  Press left key - to move left    |" << endl;
			cout << "            |  Press up key - to move up        |" << endl;
			cout << "            |  Press down key - to move down    |" << endl;
			cout << "============================================================" << endl;
			system("pause");
			break;
		}
		case 4: {
			cout << "============================================================" << endl;
			cout << "                      Exiting... :(" << endl;
			cout << "============================================================" << endl;
			break;
		}
		}
	} while (static_cast<int>(choice) - 48 != 4);

	system("pause"); return 0;
}