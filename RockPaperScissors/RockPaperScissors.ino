//Safwan Zahid
//12/9/22
//Rock Paper Scissors game
//All code written by Safwan
//HOW TO PLAY:
//	-first to 5
//	-input in serial monitor

#include <LiquidCrystal_I2C.h>
//LCD Screen Definition
LiquidCrystal_I2C lcd(32, 16, 2);

//Pin Definitions
#define player_A	12
#define player_B	13
#define player_C	7
#define player_D	8
#define player_E	9
#define player_F	11
#define player_G	10
//DP unused

#define opponent_A	A2
#define opponent_B	A3
#define opponent_C	3
#define opponent_D	4
#define opponent_E	5
#define opponent_F	A1
#define opponent_G	6
//DP unused

//define arrays for all the segments for use in setScore function
int PlayerPins[] = {player_A, player_B, player_C, player_D,
                    player_E, player_F, player_G};

int OpponentPins[] = {opponent_A, opponent_B, opponent_C, opponent_D,
                      opponent_E, opponent_F, opponent_G};

//2D array to store instructions for 7-segment display
//first num in each row is the num to display
//rest of nums indicate HIGH or LOW states for pins
int numList[6][8] {
  {0,1,1,1,1,1,1,0},
  {1,0,1,1,0,0,0,0},
  {2,1,1,0,1,1,0,1},
  {3,1,1,1,1,0,0,1},
  {4,0,1,1,0,0,1,1},
  {5,1,0,1,1,0,1,1},
};

//Defining input values for R-P-S
const int ROCK = 1;
const int PAPER = 2;
const int SCISSORS = 3;
int roundCount = 0;
int playerScore = 0;
int opponentScore = 0;

void setup()
{
  lcd.begin(16,2);
  lcd.init();
  lcd.backlight();
  
  Serial.begin(9600);
  
  pinMode(PlayerPins[0], OUTPUT); 	//A
  pinMode(PlayerPins[1], OUTPUT);	//B
  pinMode(PlayerPins[2], OUTPUT);	//C
  pinMode(PlayerPins[3], OUTPUT);	//D
  pinMode(PlayerPins[4], OUTPUT);	//E
  pinMode(PlayerPins[5], OUTPUT);	//F
  pinMode(PlayerPins[6], OUTPUT);	//G
 
  pinMode(OpponentPins[0], OUTPUT);		//A
  pinMode(OpponentPins[1], OUTPUT);		//B
  pinMode(OpponentPins[2], OUTPUT);		//C
  pinMode(OpponentPins[3], OUTPUT);		//D
  pinMode(OpponentPins[4], OUTPUT);		//E
  pinMode(OpponentPins[5], OUTPUT);		//F
  pinMode(OpponentPins[6], OUTPUT);		//G
  
  srand(analogRead(0)); //seed to randomize choices
}

void loop()
{
  //reset game to default
  resetGame();
  
  //First to 5 wins
  while (roundCount < 10 && playerScore < 5 && opponentScore < 5){	 

    //Ask for user input
    lcd.clear();
    lcd.setCursor(0,0); //col, row	
    lcd.print("1.Rock 2.Paper");
    lcd.setCursor(0,1);
    lcd.print("3.Scissors");
    
    //wait for input
    while(Serial.available() == 0)
	{
 
	}
    //store input in variable
    int playerChoice = Serial.parseInt();
    int opponentChoice = rand() % 3 + 1;
    
 	if (playerChoice == opponentChoice) {
      printResult("null", "null");
    }else if(playerChoice == ROCK && opponentChoice == SCISSORS) {//rock crushes scissor
      printResult("player", "rock");
      setScore("player", ++playerScore);
      roundCount++;
    }else if(playerChoice == SCISSORS && opponentChoice == ROCK) {//rock crushes scissor
      printResult("opponent", "rock");
      setScore("opponent", ++opponentScore);
      roundCount++;
    }else if(playerChoice == PAPER && opponentChoice == SCISSORS) {//scissor cuts paper
      printResult("opponent", "scissors");
      setScore("opponent", ++opponentScore);
      roundCount++;
    }else if(playerChoice == SCISSORS && opponentChoice == PAPER) {//scissor cuts paper
      printResult("player", "scissors");
      setScore("player", ++playerScore);
      roundCount++;
    }else if(playerChoice == PAPER && opponentChoice == ROCK) {//paper covers rock
      printResult("player", "paper");
      setScore("player", ++playerScore);
      roundCount++;
    }else if(playerChoice == ROCK && opponentChoice == PAPER) {//paper covers rock
      printResult("opponent", "paper");
      setScore("opponent", ++opponentScore);
      roundCount++;
    }
  }//end while

  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Game Over!");
  delay(4000);
  lcd.clear();
  
}//end loop

//pre: input winner as a string and score as int
//prints the current score to the appropriate display
void setScore(String recipient, int score) { 
  if (recipient == "player") {
    for (int i = 0; i < 7; i++) {
      //digitalWrite(pin, state)
      //loops through all 7 pins, and sets to correct value
      //based on value in column at i+1
      digitalWrite(PlayerPins[i], numList[score][i+1]);
    }
  }else {
  	for (int i = 0; i < 7; i++) {
      digitalWrite(OpponentPins[i], numList[score][i+1]);
    }
  }
}

//pre: input winner and choice as strings
//prints who won or if it's a tie to the LCD screen
void printResult(String winner, String choice) {
  lcd.clear();
  if (winner == "player") {
    lcd.clear();
  	lcd.setCursor(0,0);
  	lcd.print("You win with");
  	lcd.setCursor(0,1);
  	lcd.print(choice);
  	delay(1000);
  }else if (winner == "opponent") {
    lcd.clear();
    lcd.setCursor(0,0);
  	lcd.print("Opponent wins");
  	lcd.setCursor(0,1);
  	lcd.print("with " + choice);
  	delay(1000);
  }else {
    lcd.clear();
    lcd.setCursor(0,0);
  	lcd.print("Tie!");
    delay(1000);
  }
}

void resetGame() {
  //reset game to default state
  roundCount = 0;
  playerScore = 0;
  opponentScore = 0;  
  //set default displays to 0
  setScore("player", playerScore);
  setScore("opponent", opponentScore);
}
