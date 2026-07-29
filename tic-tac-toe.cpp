#include<bits/stdc++.h>
using namespace std;

enum class Symbol
{
  Empty,
  X,
  O
};
class Cell{
  private:
    Symbol symbol;
  public:
  Cell(){
    cout << "Cell\n";
    symbol = Symbol::Empty;
  }
  Symbol getSymbol(){
    return symbol;
  }
  void setSymbol(Symbol s){
    symbol = s;
  }
  bool isEmpty(){
    return symbol == Symbol::Empty;
  }
};

class Board{
  private:
    Cell cells[3][3];
  public:
  Board(){
    cout << "Board\n";
  }
    void display(){
      for (int i = 0; i < 3;i++){
        for (int j = 0; j < 3;j++){
          Symbol s = cells[i][j].getSymbol();
          if(s==Symbol::X)
            cout << "X ";
          else if(s==Symbol::O)
            cout << "O ";
          else
            cout << "_ ";
        }
        cout << endl;
      }
    }
    bool placeMark(int row,int col,Symbol symbol){
      if(!cells[row][col].isEmpty())
        return false;
      cells[row][col].setSymbol(symbol);
      return true;
    }
    bool isCellEmpty(int row, int col){
      return cells[row][col].isEmpty();
    }
};

class Player{
  private:
    string name;
    Symbol symbol;
  public:
  Player(string name,Symbol symbol){
    this->name = name;
    this->symbol = symbol;
  }
  string getName(){
    return name;
  }
  Symbol getSymbol(){
    return symbol;
  }
};

class Game{
private:
  Board board;
  Player player1;
  Player player2;
  Player *currentPlayer;// Just points to the existing player
public:
// construct the player objects
Game(string p1,string p2):player1(p1,Symbol::X),player2(p2,Symbol::O){
  currentPlayer = &player1;
}

void switchTurn(){
  // No new object,Only the pointer changes.
  if(currentPlayer==&player1)
    currentPlayer = &player2;
  else
    currentPlayer == &player1;
}
void play(){
  int row, col;
  cout << currentPlayer->getName() << "'s turn\n";
  cin >> row >> col;
  bool success = board.placeMark(row, col, currentPlayer->getSymbol());
  if(success)
    switchTurn();
}
};


int main(){
  Board board;
}