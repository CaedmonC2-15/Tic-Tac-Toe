#include <iostream>
#include <iomanip>
#include <string>
using namespace std;
	int board[3][3] = {{0,0,0},{0,0,0},{0,0,0}};
	int turn = -1;
	bool isPlayer = false;
int getNumber() {
	return ((turn % 2 == 0) ? -1 : 1);
}
bool valid(int a, int b) {
	return (((a < 3) && (a >= 0)) && ((b < 3) && (b >= 0)) && board[b][a] == 0);
}
bool getPossible(int _x, int _y, int x, int y) {
	int _goal = ((turn % 2 == 0) ? -1 : 1);
	for(int a = 0; a < 3; a++) {
		if(board[x+a*_x][y+a*_y] != _goal) {
			return false;
		}
	}
	return true;
}
	bool getWin() {
		for(int a = 0; a < 3; a++) {
			for(int b = 0; b < 3; b++) {
				bool _x = (b == 0);
				bool _y = (a == 0);
				bool good = false;
				if(_x) {
					good = getPossible(1,0,b,a);
				}
				if(_y) {
					good |= getPossible(0,1,b,a);
				}
				if(_y && _x) {
					good |= getPossible(1,1,b,a);
				}
				if(good) {
					return true;
				}
			}
		}
		return getPossible(1,-1,0,2);
	}
	int toMove(int x, int y, int winner) {
		return x+y*3+(winner+1)*9;
	}
	bool better(int a, int b) {
		if(0 == turn%2) {
			return (a < b);
		}
		else {
			return (a > b);
		}
	}
int getMove() {
	if(turn > 7) {
		return 9;
	}
	turn++;
	int _goal = getNumber();
	int state = -2*_goal;
	int bestx = -1;
	int besty = -1;
	for(int a = 0; a < 3; a++) {
		for(int b = 0; b < 3; b++) {
			if(board[a][b] == 0) {
				board[a][b] = _goal;
				if(getWin()) {
					turn--;
					board[a][b] = 0;
					return toMove(a,b,_goal);
				}
				int current = (getMove()/9-1);
				if(better(current, state)) {
					state = current;
					bestx = a;
					besty = b;
					}
					if(state == _goal) {
						turn--;
						board[a][b] = 0;
						return toMove(a,b,state);
					}
				board[a][b] = 0;
			}
		}
	}
	turn--;
	return toMove(bestx,besty,state);
}
char getCharacter(int a) {
	switch (a)  {
		case -1:
		return 'x';
		break;
		case 0:
		return ' ';
		break;
		case 1:
		return 'o';
		break;
		default:
		return ' ';
		break;
	}
	return  ' ';
}
void display() {
	for(int a = 0; a < 3; a++) {
	for(int b = 0; b < 3; b++) {
			cout << "|";
			cout << getCharacter(board[a][b]);
		}
		cout << "|" << endl;
	}
	cout << endl;
}
void end(int winner) {
	if(winner == 0) {
		cout << "Wow!, we tied!" << endl;
	}
	else if(isPlayer == (winner < 0)) {
		cout << "Good Job, you finally beat me" << endl;
	}
	else {
		cout << "I Win!, better luck next time!" << endl;
	}
}
int main() {
	bool playing = true;
	cout << "Lets Start" << endl;
	while(playing) {
	bool looping = true;
	cout << "type in a even number to go first, otherwise an odd one: ";
	int insert = 0;
	cin >> insert;
	isPlayer = ((insert % 2) == 0);
	while(looping) {
		if(((turn+1) % 2 == 0) == isPlayer) {
	cout << "Your Move: ";
	int x = 0;
	cin >> x;
	int y = 0;
	cin >> y;
	turn++;
	if(valid(x,y)) {
		board[y][x] = getNumber();
	display();
	if(getWin()) {
		end(getNumber());
		looping = false;
	}
	}
	else {
		turn--;
	continue;
}}
else {
	int move = getMove();
	if(turn < 8) {
		turn++;
		board[move%3][(move%9)/3] = getNumber();
		cout << "My Move: " << ((move%9)/3) << " " << (move%3) << endl;
		display();
		if(getWin()) {
			end(getNumber());
			looping = false;
		}
	}}
	if(turn >= 8) {
		end(0);
		looping = false;
	}
}
cout << "Type in a even number to play again, or a odd number if you are done: ";

int input = 0;
cin >> input;
playing = (input % 2 == 0);
for(int a = 0; a < 3; a++) {
	for(int b = 0; b < 3; b++) {
		board[a][b] = 0;
	}
}
turn = -1;
}
    return 0;
}
