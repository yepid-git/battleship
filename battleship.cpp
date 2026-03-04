#include <iostream>
#include <limits>


//spam lines
void lines(int num){

    for(int i=0; i < num; i++){
        std::cout << "\n";
    }

}

//display the board
void showboard(std::string playername,char display[][4], int boardsize){
    std::cout << "Player " << playername << "'s Board: \n";
	for (int i=0; i < boardsize; i++) {
		for (int j=0; j < boardsize; j++) {
			std::cout << display[i][j] << " ";
		}
		std::cout << "\n";
	}
}

//get input for row
int inputrow(){
    int row;
    std::cout << "Select a row: ";
    while(!(std::cin >> row && row < 5 && row > 0)){
        std::cout << "Please select a valid integer: ";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return row;
}

//get input for column
int inputcolumn(){
    int column;
    std::cout << "Select a column: ";
    while(!(std::cin >> column && column < 5 && column > 0)) {
        std::cout << "Please select a valid integer: ";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return column;
}

//setup boards
void setup(std::string playername, bool playerboard[][4], char playerdisplay[][4]){

    int i = 0;
    while(i < 4){
        const int BOARDSIZE = 4;
        std::cout << "Player " << playername << ", setup your board" << std::endl;
        std::cout << "You will place 4 ships" << "\n";
        std::cout << "Here is your current board\n";
        showboard(playername, playerdisplay, BOARDSIZE);
        int row = inputrow();
        int column = inputcolumn();

        if(playerboard[row-1][column-1] == 1){
            std::cout << "You already have a ship at that location!";
            lines(2);
            continue;
        }
        playerboard[row-1][column-1] = 1;
        playerdisplay[row-1][column-1] = 'x';
        lines(24);
        i++;
    }



}

//pass
void pass(int num){
    std::cout << "Continue";
    std::string passing;
    std::getline(std::cin, passing);
    lines(num);
}



int main(){
    int turns = 0;
    //boards and displays
    const int BOARDSIZE = 4;
    bool board1[4][4] = {
		{0,0,0,0},
		{0,0,0,0},
		{0,0,0,0},
		{0,0,0,0}
	};

	char display1[4][4] = {
		{'o', 'o', 'o','o'},
		{'o', 'o', 'o','o'},
		{'o', 'o', 'o','o'},
		{'o', 'o', 'o','o'}
	};


	bool board2[4][4] = {
		{0,0,0,0},
		{0,0,0,0},
		{0,0,0,0},
		{0,0,0,0}
	};

	char display2[4][4] = {
		{'o', 'o', 'o','o'},
		{'o', 'o', 'o','o'},
		{'o', 'o', 'o','o'},
		{'o', 'o', 'o','o'}
	};

    //copy displays to use later
    char permdisplay1[4][4] = {
		{'o', 'o', 'o','o'},
		{'o', 'o', 'o','o'},
		{'o', 'o', 'o','o'},
		{'o', 'o', 'o','o'}
	};
    char permdisplay2[4][4] = {
		{'o', 'o', 'o','o'},
		{'o', 'o', 'o','o'},
		{'o', 'o', 'o','o'},
		{'o', 'o', 'o','o'}
	};


	std::cout << "Welcome to Battleship!\n\nThis is a two player game, and the objective is to sink all of your opponents ships before they sink yours.\nWhoever sinks all their opponents ships first is deemed the winner!\n" << std::endl;

    pass(23);
    std::string name1;
    std::string name2;

    std::cout << "Enter player 1's name: ";
    std::getline(std::cin, name1);
    lines(1);
    std::cout << "Enter player 2's name: ";
    std::getline(std::cin, name2);

    std::cout << "Now, it's time for Player 1 to setup their board" <<std::endl;

    pass(23);

    setup(name1, board1, display1);


    std::cout << "\nPlayer 1's Final board" << std::endl;
    showboard(name1, display1, BOARDSIZE);

    pass(23);

    std::cout << "Now, it's time for Player 2 to setup their board" <<std::endl;

    pass(23);

    setup(name2, board2, display2);


    std::cout << "\nPlayer 2's Final board" << std::endl;
    showboard(name2, display2, BOARDSIZE);

    pass(23);

    //Game logic
    int hits1 = 0;
    int hits2 = 0;
    int row;
    int column;
    while(true){
        if (turns%2 + 1 == 1){
            std::cout << "It is now Player 1's Turn" << std::endl;
            std::cout << name1 <<", select your target!" << std::endl;
            showboard(name2,permdisplay2,BOARDSIZE);
            row = inputrow();
            column = inputcolumn();

		//Checking if already hit
            if (permdisplay2[row-1][column-1] == 'x' || permdisplay2[row-1][column-1] == 'm') {
                std::cout << "\n" << "Pick a valid location. Try again!";
                lines(2);
                continue;
            }

		//Checking for hits
            if (board2[row-1][column-1] == 1) {
                hits1 += 1;
                board2[row-1][column-1] = 0;
                permdisplay2[row-1][column-1] = 'x';
                lines(20);
                std::cout << "You have hit a ship!\n";

            } else {
                permdisplay2[row-1][column-1] = 'm';
                lines(20);
                std::cout << "You have missed a ship!\n";
                }

        //continue
        showboard(name2,permdisplay2,BOARDSIZE);
        std::cout << "\n";
        pass(20);

        } else {
            std::cout << "It is now Player 2's Turn" << std::endl;
            std::cout << name2 << ", select your target!" << std::endl;
            showboard(name1,permdisplay1,BOARDSIZE);
            row = inputrow();
            column = inputcolumn();

		//Checking if already hit
            if (permdisplay1[row-1][column-1] == 'x' || permdisplay1[row-1][column-1] == 'm') {
                std::cout << "\n" << "Pick a valid location. Try again!";
                lines(2);
                continue;
            }

		//Checking for hits
            if (board1[row-1][column-1] == 1) {
                hits2 += 1;
                board1[row-1][column-1] = 0;
                permdisplay1[row-1][column-1] = 'x';
                lines(20);
                std::cout << "You have hit a ship!\n";

            } else {
                permdisplay1[row-1][column-1] = 'm';
                lines(20);

                std::cout << "You have missed a ship!\n";
                }
        showboard(name1,permdisplay1,BOARDSIZE);
        std::cout << "\n";
        pass(20);
        }

        turns += 1;

        if (hits1 > 3){
            std::cout << name1 << " wins!" << "\n" << "Turns elapsed: " << turns;
            break;
        }
        if (hits2 > 3){
            std::cout << name2 << " wins!" << "\n" << "Turns elapsed: " << turns;
            break;
        }
    }
    return 0;
}
