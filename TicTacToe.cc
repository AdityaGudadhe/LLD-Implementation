#include <bits/stdc++.h>

using namespace std;

const char P1 = 'X', P2 = 'O';

enum class Status{
    PLAYER_A,
    PLAYER_B,
    ONGOING,
    DRAW
};

class Board{
    array<array<int,3>,3> arr;

    private:
    array<int,2> getRowCol(int pos){
        --pos;
        return {pos/3, pos%3};
    }
    Status returnStatus(int player){
        return player==-1?Status::PLAYER_A:Status::PLAYER_B;
    }


    public:
    Board(){}

    void initBoard(){
        int l = 1;
        for(int i=0;i<3;i++){
            for(int j=0;j<3;j++){
                arr[i][j] = l++;
            }
        }
    }

    int getVal(int pos){
        auto [row, col] = getRowCol(pos);
        return arr[row][col];
    }

    void update(int pos, int player){
        array<int,2> temp = getRowCol(pos);
        int row = temp[0], col = temp[1];
        --player;

        arr[row][col] = player;
    }

    Status checkStatus(int pos, int player){
        auto [row, col] = getRowCol(pos);
        --player;
        int f = 0;
        for(int i=0;i<3;i++){
            if(arr[i][col]!=player){
                f = 1;
                break;
            }
        }
        if(!f) return returnStatus(player);
        f = 0;
        for(int i=0;i<3;i++){
            if(arr[row][i]!=player){
                f = 1;
                break;
            }
        }
        if(!f) return returnStatus(player);
        if(row==col){
            f = 0;
            for(int i=0;i<3;i++){
                if(arr[i][i]!=player){
                    f = 1;
                    break;
                }
            }
            if(!f) return returnStatus(player);
        }
        if(row+col==2){
            f = 0;
            for(int i=0;i<3;i++){
                if(arr[i][2-i]!=player){
                    f = 1;
                    break;
                }
            }
            if(!f) return returnStatus(player);
        }

        for(int i=0;i<3;i++){
            for(int j=0;j<3;j++){
                if(arr[i][j]>=1) return Status::ONGOING;
            }
        }

        return Status::DRAW;
    }

    void show(){
        for(int i=0;i<3;i++){
            cout<<"| ";
            for(int j=0;j<3;j++){
                char c = '0';
                if(arr[i][j]>=1) c = arr[i][j] + '0';
                else c = arr[i][j]==-1? P1 : P2;
                cout<<c<<" | ";
            }
            cout<<endl;
        }
    }
};

class ScoreBoard{
    int totalMatches, playerA, playerB;

    public:
        ScoreBoard(): totalMatches(0), playerA(0), playerB(0) {}

        void update(int player){
            totalMatches++;
            if(player==-1) return;
            if(player) playerB++;
            else playerA++;
        }

        void show(){
            cout<<"Total Matches: "<<totalMatches<<endl;
            cout<<"Player A won: "<<playerA<<endl;
            cout<<"Player B won: "<<playerB<<endl;
            cout<<"Total Draw "<<totalMatches-playerA-playerB<<endl;
        }
};

enum class Valid{
    OUTOFBOUND,
    OCCUPIED,
    GOOD
};

class TicTacToe{
    int player;
    ScoreBoard *sb = new ScoreBoard();
    Board *board = new Board();


    private:
        Valid isValid(char x){
            int pos = x - '0';
            if(pos<1 || pos>9) return Valid::OUTOFBOUND;
            if(board->getVal(pos)<1) return Valid::OCCUPIED;
            return Valid::GOOD;
        }

        void displayError(Valid stat){
            if(stat==Valid::OCCUPIED) cout<<"This position has already been played";
            else if(stat==Valid::OUTOFBOUND) cout<<"This position does not exist";
            cout<<endl;
        }

        void switchPlayer(){ player = !player; }

        void displayResult(Status stat){
            if(stat==Status::DRAW) cout<<"Match Ended with a Draw";
            else if(stat==Status::PLAYER_A) cout<<"Player A wins";
            else if(stat==Status::PLAYER_B) cout<<"Player B wins";
            cout<<endl;
        }

    public:
        TicTacToe(): player(0) {
            board->initBoard();
            board->show();
        }

        void update(char poschar){
            if(isValid(poschar)!=Valid::GOOD){
                displayError(isValid(poschar));
                board->show();
                return;
            }

            int pos = poschar - '0';

            board->update(pos, player);
            Status stat = board->checkStatus(pos, player);
            if(stat==Status::ONGOING){
                switchPlayer();
            }
            else{
                displayResult(stat);

                if(stat==Status::DRAW) sb->update(-1);
                else sb->update(player);

                sb->show();
                
                board->initBoard();
            }

            board->show();
        }
};

int main(){
    TicTacToe *instance = new TicTacToe();
    while(1){
        char x; cin>>x;
        instance->update(x);
    }
    return 0;
}