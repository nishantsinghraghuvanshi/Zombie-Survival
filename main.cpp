#include <iostream>
using namespace std;

int player_x = 30;
int player_y = 15;

const int height = 30;
const int width = 60;
char grid[height][width];

void initiate_map(){
  for(int i = 0;i < height;i++){
    for(int j = 0;j < width;j++){
      if(i == 0 || i == height - 1 || j == 0 || j == width - 1){
        grid[i][j] = '*';
      }
      else{
        grid[i][j] = ' ';
      }
    }
  }
}



bool movement(int new_player_x,int new_player_y){
  if(grid[new_player_y][new_player_x] != '*'){
    grid[player_y][player_x] = ' ';
    player_x = new_player_x;
    player_y = new_player_y;
    grid[new_player_y][new_player_x] = '@';
    return true;
  }
  return false;
}

void print_map(){
  
  for(int i = 0;i < height;i++){
    for(int j = 0;j < width;j++){
      cout << grid[i][j];
    }
    cout << endl;
  }
}


int main(){
  bool game_status = true;
  initiate_map();
  print_map();
  while(game_status){
    char ch;
    cout << "Enter a char and press Return : ";
    cin >> ch;
    switch (ch){
      case 'd':
        if(movement(player_x+1,player_y)){
          print_map();
        }
        else{
          game_status = false;
        }
        break;
      case 'a':
        if(movement(player_x-1,player_y)){
          print_map();
        }
        else{
          game_status = false;
        }
        break;
      case 'w':
        if(movement(player_x,player_y-1)){
          print_map();
        }
        else{
          game_status = false;
        }
        break;
      case 's':
        if(movement(player_x,player_y+1)){
          print_map();
        }
        else{
          game_status = false;
        }
        break;
      default :
        cout << "invalid input !";
    }
    if(game_status == false){
      cout << "You Hit The Wall !";
      break;
    }
  }
  return 0;
}
