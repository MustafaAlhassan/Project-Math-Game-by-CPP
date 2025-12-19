#include <iostream>
#include <cstdlib>
#include <string>
#include <ctime>
using namespace std;

enum enQuestionLevel { Easy = 1, Med = 2, Hard = 3, MixQ = 4 };
enum enOperationType { Add = 1, Sub = 2, Mul = 3, Div = 4, MixOp = 5 };

struct stGameInfo
{
    short numberOfQuestions;
    enQuestionLevel quesLevel;
    string questionLevel;
    enOperationType opType;
    string operationType;
};

struct stQuestionInfo
{
    short questionNumber;
    int firstNumber;
    int secondNumber;
    int playerAnswer;
    int rightAnswer;
    string operation;
};

struct stGameResults
{
    short numberOfRightAnswers;
    short numberOfWrongAnswers;
    bool isPass;
};

int randomNumber(int from, int to)
{
    int randNum = rand() % (to - from + 1) + from;
    return randNum;
}

void resetGame()
{
    system("color 07");
    system("cls");
}

int howManyQuestions()
{
    int number;
    cout << "How Many Questions do you want to answer ? ";
    cin >> number;

    return number;
}

enQuestionLevel takeQuestionLevel()
{
    int level;
    do
    {
        cout << "Enter Questions Level [1] Easy, [2] Med, [3] Hard, [4] Mix ? ";
        cin >> level;
    } while (level < 1 || level > 4);

    return (enQuestionLevel)level;
}

enOperationType takeOperationType()
{
    int operation;
    do
    {
        cout << "Enter Questions Level [1] Add, [2] Sub, [3] Mul, [4] Div, [5] Mix ? ";
        cin >> operation;
    } while (operation < 1 || operation > 5);
    
    return (enOperationType)operation;
}

string questionsLevel(enQuestionLevel level)
{
    int number = level;

    string qlevel[4] = { "Easy", "Med", "Hard", "Mix" };

    return qlevel[number - 1];
}

string opeationType(enOperationType operation)
{
    int number = operation;

    if (operation == enOperationType::MixOp)
        number = randomNumber(1, 4);

    string op[5] = { "+", "-", "*", "/" };

    return op[number - 1];
}

stGameInfo takeGameInfo()
{
    stGameInfo gameInfo;
    gameInfo.numberOfQuestions = howManyQuestions();
    gameInfo.quesLevel = takeQuestionLevel();
    gameInfo.questionLevel = questionsLevel(gameInfo.quesLevel);
    gameInfo.opType = takeOperationType();
    gameInfo.operationType = gameInfo.opType == enOperationType::MixOp ? "Mix" : opeationType(gameInfo.opType);

    return gameInfo;
}

int genrateNumberByLevel(enQuestionLevel questionLevel)
{
    enQuestionLevel level = questionLevel;

    if (questionLevel == enQuestionLevel::MixQ)
        level = (enQuestionLevel)randomNumber(1, 3);

    switch (level)
    {
    case enQuestionLevel::Easy:
        return randomNumber(1, 10);
    case enQuestionLevel::Med:
        return randomNumber(11, 100);
    case enQuestionLevel::Hard:
        return randomNumber(101, 1000);
    }

    return 0;
}

void printQuestion(int firstNumber, int secondNumber, string operation)
{
    cout << firstNumber << endl;
    cout << secondNumber << " " << operation << endl;
    cout << "_____________" << endl;
}

int takePlayerAnswer()
{
    int number;
    cin >> number;
    return number;
}

int calculateWriteAnswer(int firstNumber, int secondNumber, string operation)
{
    char op = operation[0];
    switch (op)
    {
    case '+':
        return firstNumber + secondNumber;
    case '-':
        return firstNumber - secondNumber;
    case '*':
        return firstNumber * secondNumber;
    case '/':
        return firstNumber / secondNumber;
    }
    return 0;
}

stQuestionInfo fillQuestionInfo(int questionNumber, stGameInfo gameInfo)
{
    stQuestionInfo questionInfo;
    questionInfo.questionNumber = questionNumber;
    questionInfo.operation = opeationType(gameInfo.opType);
    questionInfo.firstNumber = genrateNumberByLevel(gameInfo.quesLevel);
    questionInfo.secondNumber = genrateNumberByLevel(gameInfo.quesLevel);
    printQuestion(questionInfo.firstNumber, questionInfo.secondNumber, questionInfo.operation);
    questionInfo.playerAnswer = takePlayerAnswer();
    questionInfo.rightAnswer = calculateWriteAnswer(questionInfo.firstNumber, questionInfo.secondNumber, questionInfo.operation);

    return questionInfo;
}

bool passOrFail(int playerRightQuestion, int numberOfQuestions)
{
    return playerRightQuestion >= ceil((float)numberOfQuestions / 2);
}

stGameResults playGame(stGameInfo gameInfo)
{
    stQuestionInfo questionInfo;
    short numberOfRightAnswers = 0, numberOfWrongAnswers = 0;

    for (int qNumber = 1; qNumber <= gameInfo.numberOfQuestions; qNumber++)
    {
        cout << "\n\nQuestion [" << qNumber << "/" << gameInfo.numberOfQuestions << "]" << endl;
        questionInfo = fillQuestionInfo(qNumber, gameInfo);

        if (questionInfo.playerAnswer == questionInfo.rightAnswer)
        {
            numberOfRightAnswers++;
            system("color 2f");
            cout << "Right Answer :-)" << endl;
        }
        else
        {
            numberOfWrongAnswers++;
            cout << "Wrong Answer :-(" << endl;
            system("color 4f");
            cout << "The right answer is: " << questionInfo.rightAnswer << endl;
        }

    }

    return { numberOfRightAnswers, numberOfWrongAnswers, passOrFail(numberOfRightAnswers, gameInfo.numberOfQuestions) };
}

void printHeader(bool isPass)
{
    cout << "\n\n______________________________" << endl;
    if (isPass)
    {
        system("color 2f");
        cout << "\n  Final Result is Pass :-)" << endl;
    }
    else
    {
        system("color 4f");
        cout << "\n  Final Result is Fail :-(" << endl;
    }
    cout << "______________________________" << endl;
}

void printResultsInfo(stGameInfo gameInfo, stGameResults gameResults)
{
    printHeader(gameResults.isPass);
    cout << "\nNumber of Questions   : " << gameInfo.numberOfQuestions;
    cout << "\nQuestions Level       : " << gameInfo.questionLevel;
    cout << "\nOperatin Type         : " << gameInfo.operationType;
    cout << "\nNumber of Right Answer: " << gameResults.numberOfRightAnswers;
    cout << "\nNumber of Wrong Answer: " << gameResults.numberOfWrongAnswers;
    cout << "\n______________________________" << endl;
}

void startGame()
{
    string again;
    do
    {
        resetGame();
        stGameInfo gameInfo = takeGameInfo();
        stGameResults gameResults = playGame(gameInfo);

        printResultsInfo(gameInfo, gameResults);

        cout << "Do you wnat to play again? Y/N? ";
        cin >> again;

    } while (again == "Y" || again == "y");
}

int main()
{
    srand((unsigned)time(NULL));

    startGame();

    return 0;
}