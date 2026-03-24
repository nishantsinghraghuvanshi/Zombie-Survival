#include <iostream>
#include <ncurses.h>

using namespace std;

int player_x = 30;
int player_y = 15;
int score = 0;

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
  grid[player_y][player_x] = '@';
}



bool movement_normal(int new_player_x,int new_player_y){
  if(grid[new_player_y][new_player_x] != '*'){
    grid[player_y][player_x] = ' ';
    mvaddch(player_y, player_x, ' '); 
    player_x = new_player_x;
    player_y = new_player_y;
    grid[new_player_y][new_player_x] = '@';
    mvaddch(player_y, player_x, '@');
    return true;
  }
  return false;
}

bool movement_builder(int new_player_x,int new_player_y){
  if(grid[new_player_y][new_player_x] != '*'){
    grid[player_y][player_x] = '&';
    mvaddch(player_y,player_x,'&');
    player_x = new_player_x;
    player_y = new_player_y;
    grid[new_player_y][new_player_x] = '@';
    mvaddch(player_y,player_x,'@');
    return true;
  }
  return false;
}

void print_map(){
  for(int i = 0;i < height;i++){
    for(int j = 0;j < width;j++){
      printw("%c",grid[i][j]);
    }
    printw("\n");
  }
  refresh();
}


int main(){
  initscr();
  cbreak();
  noecho();
  curs_set(0);
  nodelay(stdscr, TRUE);

  bool buildmode = false;
  bool game_status = true;
  initiate_map();
  print_map();


  while(game_status){
    int ch = getch();
    switch (ch){
      case 'd':
        game_status = movement_normal(player_x+1, player_y);
        break;
      case 'a':
        game_status = movement_normal(player_x-1, player_y);
        break;
      case 'w':
        game_status = movement_normal(player_x, player_y-1);
        break;
      case 's':
        game_status = movement_normal(player_x, player_y+1);
        break;
      case 'b':
        if(buildmode == true){
          buildmode = false;
        }
        else{
          buildmode = true;
        }
        break;
      case 'q':
        game_status = false;
        break;
      default:
        break;
    }
    if(game_status == false){
      clear();
      break;
    }
    refresh();
  }
  

  endwin();
  return 0;
}
