#include <bits/stdc++.h>
using namespace std;

enum class Symbol
{
  Empty,
  X,
  O
};
class Cell
{
private:
  Symbol symbol;

public:
  Cell()
  {
    symbol = Symbol::Empty;
  }
  Symbol getSymbol()
  {
    return symbol;
  }
  void setSymbol(Symbol s)
  {
    symbol = s;
  }
  bool isEmpty()
  {
    return symbol == Symbol::Empty;
  }
};

class Board
{
private:
  Cell cells[3][3];

public:
  Symbol getSymbol(int row, int col)
  {
    return cells[row][col].getSymbol();
  }

  void display()
  {
    for (int i = 0; i < 3; i++)
    {
      for (int j = 0; j < 3; j++)
      {
        Symbol s = cells[i][j].getSymbol();
        if (s == Symbol::X)
          cout << "X ";
        else if (s == Symbol::O)
          cout << "O ";
        else
          cout << "_ ";
      }
      cout << endl;
    }
  }
  bool placeMark(int row, int col, Symbol symbol)
  {
    if (!cells[row][col].isEmpty())
      return false;
    cells[row][col].setSymbol(symbol);
    return true;
  }
  bool isCellEmpty(int row, int col)
  {
    return cells[row][col].isEmpty();
  }
};

class Player
{
private:
  string name;
  Symbol symbol;

public:
  Player(string name, Symbol symbol)
  {
    this->name = name;
    this->symbol = symbol;
  }
  string getName()
  {
    return name;
  }
  Symbol getSymbol()
  {
    return symbol;
  }
};

class Game
{
private:
  Board board;
  Player player1;
  Player player2;
  Player *currentPlayer; // Just points to the existing player
public:
  // construct the player objects
  Game(string p1, string p2) : player1(p1, Symbol::X), player2(p2, Symbol::O)
  {
    currentPlayer = &player1;
  }
  void switchTurn()
  {
    // No new object,Only the pointer changes.
    if (currentPlayer == &player1)
      currentPlayer = &player2;
    else
      currentPlayer = &player1;
  }
  bool checkwinner(){
    //Row
    for (int i = 0; i < 3;i++){
      Symbol s = board.getSymbol(i, 0);
      if(s!=Symbol::Empty && s==board.getSymbol(i,1) && s==board.getSymbol(i,2)){
        return true;
      }
    }
    //Col
    for (int j = 0; j < 3;j++){
      Symbol s = board.getSymbol(0, j);
      if(s!=Symbol::Empty && s==board.getSymbol(1,j) && s==board.getSymbol(2,j)){
        return true;
      }
    }
   // first diagonal
    Symbol s = board.getSymbol(0, 0);
    if(s!=Symbol::Empty && s==board.getSymbol(1,1) && s==board.getSymbol(2,2)){
      return true;
    }
    // second diagonal
   Symbol s1 = board.getSymbol(0, 2);
    if (s1 != Symbol::Empty && s1 == board.getSymbol(1, 1) && s1 == board.getSymbol(2, 0))
    {
      return true;
    }
    return false;
  }
// we'll call checkWinner() first and then isDraw() 
  bool isDraw(){
    for (int i = 0; i < 3;i++){
      for (int j = 0; j < 3;j++){
        if(board.getSymbol(i,j)==Symbol::Empty)
          return false;
      }
    }
    return true;
  }
  void play()
  {
    while (true)
    {
      board.display();
      cout << currentPlayer->getName() << "'s turn\n";
      int row, col;
      cin >> row >> col;
      bool success = board.placeMark(row, col, currentPlayer->getSymbol());
      if (!success)
      {
        cout << "Invalid Move\n";
        continue;
      }
      if (checkwinner())
      {
        board.display();
        cout << currentPlayer->getName() << " Wins!\n";
        break;
      }
      if (isDraw())
      {
        board.display();
        cout << "Draw\n";
        break;
      }
      switchTurn();
    }
  }
};

int main()
{
  Game game("Vijay", "Rahul");
  game.play();
}