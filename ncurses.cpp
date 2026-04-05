#include <iostream>
#include <ncurses.h>

using namespace std;

const int height = 30;
const int width = 50;
char grid[height][width];
enum mode{
    BUILD,
    NORMAL,
    ERASE
};

void initiate_map(int player_y,int player_x){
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

void print_map(){
  for(int i = 0;i < height;i++){
    for(int j = 0;j < width;j++){
      mvaddch(i+1,j,grid[i][j]);
    }
  }
  refresh();
}

class Player{
  int x;
  int y;
  int health;
  int build_resource;
  int score;
  mode currentmode;

  public:
    Player(){
      x = 10;
      y = 10;
      currentmode = NORMAL;
      health = 100;
      build_resource = 30;
    }
    mode getmode(){
      return currentmode;
    }

    void setmode(mode newmode){
      currentmode = newmode;
    }
    int getHealth(){
      return health;
    }
    int getResource(){
      return build_resource;
    }

    int getX(){
      return x;
    }
    
    int getY(){
      return y;
    }

    void damage(int damage){
      health = health - damage;
      if(health < 0){
        endwin();
      }
    }

    bool movement(int new_player_y,int new_player_x,mode currentmode){
        if(grid[new_player_y][new_player_x] == '*'){
          return false;
        }
        if(currentmode == NORMAL && grid[new_player_y][new_player_x] != '&'){
          grid[y][x] = ' ';
          mvaddch(y,x,' ');
          x = new_player_x;
          y = new_player_y;
          grid[y][x] = '@';
          mvaddch(y,x,'@');
        }
        else if(currentmode == BUILD && build_resource > 0 && grid[new_player_y][new_player_x] != '&'){
          grid[y][x] = '&';
          mvaddch(y,x,'&');
          x = new_player_x;
          y = new_player_y;
          grid[y][x] = '@';
          mvaddch(y,x,'@');
          build_resource--;
        }
        else if(currentmode == ERASE){
            if(grid[new_player_y][new_player_x] != '&');
            else{
              build_resource++;
            }
            grid[y][x] = ' ';
            mvaddch(y, x, ' ');
            x = new_player_x;
            y = new_player_y;
            grid[y][x] = '@';
            mvaddch(y, x, '@');
        }
        return true;
  }
};

int main(){
  initscr();
  cbreak();
  noecho();
  curs_set(0);
  nodelay(stdscr, TRUE);
  Player player;
  initiate_map(player.getY(),player.getX());
  bool game_status = true;
  print_map();
  while(game_status){
    int ch = getch();
    switch (ch){
      case 'd':
        game_status = player.movement(player.getY(), player.getX()+1, player.getmode());
        break;
      case 'a':
        game_status = player.movement(player.getY(), player.getX()-1, player.getmode());
        break;
      case 'w':
        game_status = player.movement(player.getY()-1, player.getX(), player.getmode());
        break;
      case 's':
        game_status = player.movement(player.getY()+1, player.getX(), player.getmode());
        break;
      case 'b':
        player.setmode(BUILD);
        break;
      case 'n':
        player.setmode(NORMAL);
        break;
      case 'm':
        player.setmode(ERASE);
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
    mvprintw(0, 0, "HP: %d | Resources: %d | Mode: ", player.getHealth(), player.getResource());
    if(player.getmode() == BUILD) {
        printw("BUILD     ");
    } 
    else if(player.getmode() == ERASE) {
        printw("ERASE   ");
    }
    else {
        printw("NORMAL  ");
    }
    refresh();
  }
  endwin();
  return 0;
}
