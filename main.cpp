#include <iostream>
#include <cmath>
#include <string>
#include <cstdlib>    // Include cstdlib for rand() and srand() functions.
#include <ctime> 
using namespace std;

enum enGamingChoise { Rock = 1, Paper = 2, Scissors = 3 };
enum enWinner
{
    Player1 = 1,
    Computer,
    NoWinner
};

struct stRoundinfo {
    short roundnumber = 0;
    enGamingChoise playerchoice;
    enGamingChoise computerchoice;
    enWinner winner;
    string winnername;
};

struct stGameresults {
    short gamerounds = 0;
    short playerwintimes = 0;
    short computerwintimes = 0;
    short drawtimes = 0;
    enWinner gamewinner ;
    string winnername = "";
};


short ReadHowMantRounds()
{
    short number;
    do {
        cout << "How Many Rounds" << endl;
        cin >> number;

    } while (number < 1 || number > 10);
    return number;
}

enGamingChoise ReadPlayerChoise()
{
    short Choise = 0;
    do {
        cout << "Your Choise:  (1):Stone , (2):Paper , (3)Scissors ? ";
        cin >> Choise;
    } while (Choise > 3 || Choise < 1);
    return (enGamingChoise)Choise;
}
int RandomNumber(int From, int To)
{
    int random = rand() % (To - From + 1) + From;
    return random;
}
enGamingChoise ReadComputerChoise()
{

    return enGamingChoise(RandomNumber(1, 3));
}

string ChoiceName(enGamingChoise Choise)
{
    string arrChoiseName[3] = { "Stone" , "Paper" ,"Scissors" };
    return arrChoiseName[Choise - 1];
}
enWinner WhoWonTheRound(stRoundinfo RoundInfo)
{
    // If both choices are the same, it's a draw.
    if (RoundInfo.playerchoice== RoundInfo.computerchoice)
        return enWinner::NoWinner;

    // Determine the winner based on game rules.
    switch (RoundInfo.playerchoice)
    {
    case enGamingChoise::Rock:
        return (RoundInfo.computerchoice == enGamingChoise::Paper) ? enWinner::Computer : enWinner::Player1;
    case enGamingChoise::Paper:
        return (RoundInfo.computerchoice == enGamingChoise::Scissors) ? enWinner::Computer : enWinner::Player1;
    case enGamingChoise::Scissors:
        return (RoundInfo.computerchoice == enGamingChoise::Rock) ? enWinner::Computer : enWinner::Player1;
    }
}
string WinnerName(enWinner Winner)
{
    string arrWinnerName[3] = { "Player1", "Computer", "No Winner (Draw)" };
    return arrWinnerName[Winner - 1];
}

   void BackGroundcolor(enWinner Winner)
    {
        if (Winner == enWinner::NoWinner)
            system("color 6F");
        else if (Winner == enWinner::Player1)
            system("color 2F");
        else
            system("color 4F");
    }


enWinner WhoWonTheGame(short Player1WinTimes, short ComputerWinTimes) {
    if (Player1WinTimes > ComputerWinTimes)
        return enWinner::Player1;
    else if (Player1WinTimes < ComputerWinTimes)
        return enWinner::Computer;
    else
        return enWinner::NoWinner;
}

stGameresults  FillGameResults(short HowManyRound, short Player1WinTimes, short ComputerWinTimes, short DrawTimes  ) {
    
    stGameresults Gameresults;

            Gameresults.gamerounds = HowManyRound;
            Gameresults.playerwintimes = Player1WinTimes;
            Gameresults.computerwintimes = ComputerWinTimes;
            Gameresults.drawtimes = DrawTimes;
            Gameresults.gamewinner = WhoWonTheGame( Player1WinTimes,  ComputerWinTimes);
            Gameresults.winnername = WinnerName(Gameresults.gamewinner);

    return Gameresults;
}
void PrintRoundResults(stRoundinfo RoundInfo)
{
    cout << "\n____________ Round [" << RoundInfo.roundnumber << "] ____________\n\n";
    cout << "Player1 Choice: " << ChoiceName(RoundInfo.playerchoice) << endl;
    cout << "Computer Choice: " << ChoiceName(RoundInfo.computerchoice) << endl;
    cout << "Round Winner   : [" << RoundInfo.winnername << "]\n";
    cout << "_________________________________________\n" << endl;

}
string Tabs(short NumOfTabs) {
    string t = "";
    for (int i = 0; i < NumOfTabs; i++)
    {
        t = t + "\t";
    }
    return t;
}
void ShowFinalGameResults(stGameresults GameResults)
{
    cout << Tabs(2) << "_____________________ [Game Results ]_____________________\n\n";
    cout << Tabs(2) << "Game Rounds        : " << GameResults.gamerounds << endl;
    cout << Tabs(2) << "Player1 won times  : " << GameResults.playerwintimes << endl;
    cout << Tabs(2) << "Computer won times : " << GameResults.computerwintimes << endl;
    cout << Tabs(2) << "Draw times         : " << GameResults.drawtimes << endl;
    cout << Tabs(2) << "Final Winner       : " << GameResults.winnername << endl;
    cout << Tabs(2) << "____________________________________________________________\n";
    
    BackGroundcolor (GameResults.gamewinner);
}
void TabGameOver() {
    cout << Tabs(2)<<"\n_______________________________________________\n" << endl;
    cout << Tabs(2) << "          ***** $ Game Over $ *****             ";
    cout << Tabs(2) << "\n______________________________________________\n" << endl;
}
stGameresults PlayGame(short HowManyRound) {
    stRoundinfo RoundInfo;
    short Player1WinTimes = 0, ComputerWinTimes = 0, DrawTimes = 0;
    for (int GameRound = 1; GameRound <= HowManyRound; GameRound++)
    {

        cout << "\nRound [" << GameRound << "] begins:\n";

        RoundInfo.roundnumber = GameRound;
        RoundInfo.playerchoice = ReadPlayerChoise();

        RoundInfo.computerchoice = ReadComputerChoise();
 
        RoundInfo.winner = WhoWonTheRound(RoundInfo);
        RoundInfo.winnername = WinnerName(RoundInfo.winner);
     
        if (RoundInfo.winner == enWinner::Computer)
            ComputerWinTimes++;
        else if (RoundInfo.winner == enWinner::Player1)
            Player1WinTimes++;
        else
            DrawTimes++;

            PrintRoundResults(RoundInfo);
            BackGroundcolor(RoundInfo.winner);

            //cout << "\n______________________________________________\n" << endl;
    }
    return FillGameResults(HowManyRound, Player1WinTimes, ComputerWinTimes, DrawTimes  );

}
void ResetScreen() {
    system("cls");
    system("color 0f");

}
void StartGame()
{
    char PlayAgain = 'Y';

    do
    {
        ResetScreen();
        stGameresults GameResults = PlayGame(ReadHowMantRounds()); 
        TabGameOver();// Play 3 rounds.
        ShowFinalGameResults(GameResults);
    

        cout << "\nDo you want to play again? (Y/N): ";
        cin >> PlayAgain;

    } while (PlayAgain == 'Y' || PlayAgain == 'y');
}

int main() {
    srand((unsigned)time(NULL));
    StartGame();
    return 0;
}

