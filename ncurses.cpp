#include <iostream>
#include <ncurses.h>
#include <ctime>

using namespace std;

bool game_status = true;

const int height = 30;
const int width  = 50;
char grid[height][width];

int current_round = 1;

enum mode      { BUILD, NORMAL, ERASE };
enum direction { TOP, BOTTOM, LEFT, RIGHT };

// ── initiate_map ──────────────────────────────────────────────────────────
void initiate_map(int player_y, int player_x){
    for(int i = 0; i < height; i++){
        for(int j = 0; j < width; j++){
            if(i == 0 || i == height-1 || j == 0 || j == width-1)
                grid[i][j] = '*';
            else
                grid[i][j] = ' ';
        }
    }
    grid[player_y][player_x] = '@';
}


void reset_map(int player_y, int player_x){
    for(int i = 0; i < height; i++){
        for(int j = 0; j < width; j++){
            if(i == 0 || i == height-1 || j == 0 || j == width-1)
                grid[i][j] = '*';
            else if(grid[i][j] != '&')
                grid[i][j] = ' ';
        }
    }
    grid[player_y][player_x] = '@';
}

// ── print_map ─────────────────────────────────────────────────────────────
void print_map(){
    for(int i = 0; i < height; i++){
        for(int j = 0; j < width; j++){
            mvaddch(i + 2, j, grid[i][j]);
        }
    }
    refresh();
}


class Player{
    int x, y;
    int health;
    int build_resource;
    int ammo;
    mode currentmode;
    direction facing_direction;

public:
    Player(){
        x = 5;
        y = 15;
        currentmode      = NORMAL;
        facing_direction = TOP;
        health           = 100;
        build_resource   = 60;
        ammo             = 10;
    }

    mode      getmode()      { return currentmode; }
    direction getdirection() { return facing_direction; }
    int       getHealth()    { return health; }
    int       getResource()  { return build_resource; }
    int       getX()         { return x; }
    int       getY()         { return y; }
    int       getAmmo()      { return ammo; }

    void setmode(mode newmode)          { currentmode = newmode; }
    void setdirection(direction facing) { facing_direction = facing; }
    void addAmmo(int a)                 { ammo += a; }
    void addResource(int r)             { build_resource += r; }

    void damage(int dmg){
        health -= dmg;
        if(health <= 0) game_status = false;
    }

    bool shoot(){
        if(ammo <= 0) return false;
        ammo--;
        return true;
    }

    bool movement(int new_player_y, int new_player_x, mode currentmode){
        if(grid[new_player_y][new_player_x] == '*'){
            damage(5);
            return game_status;
        }
        if(currentmode == NORMAL && grid[new_player_y][new_player_x] != '&'){
            grid[y][x] = ' ';
            mvaddch(y + 2, x, ' ');
            x = new_player_x;
            y = new_player_y;
            grid[y][x] = '@';
            mvaddch(y + 2, x, '@');
        }
        else if(currentmode == BUILD && build_resource > 0 && grid[new_player_y][new_player_x] != '&'){
            grid[y][x] = '&';
            mvaddch(y + 2, x, '&');
            x = new_player_x;
            y = new_player_y;
            grid[y][x] = '@';
            mvaddch(y + 2, x, '@');
            build_resource--;
        }
        else if(currentmode == ERASE){
            if(grid[new_player_y][new_player_x] == '&')
                build_resource++;
            grid[y][x] = ' ';
            mvaddch(y + 2, x, ' ');
            x = new_player_x;
            y = new_player_y;
            grid[y][x] = '@';
            mvaddch(y + 2, x, '@');
        }
        return game_status;
    }
};


class Zombie{
    int x, y;
    int health;

public:
    bool alive;

    Zombie(){
        x = y = 0;
        health = 30;
        alive  = false;
    }

    void spawn(int start_y, int start_x){
        y      = start_y;
        x      = start_x;
        health = 30;
        alive  = true;
        grid[y][x] = 'Z';
        mvaddch(y + 2, x, 'Z');
    }

    bool isAlive(){ return alive; }
    int  getX()   { return x; }
    int  getY()   { return y; }

    void hit(int dmg){
        health -= dmg;
        if(health <= 0){
            alive = false;
            grid[y][x] = ' ';
            mvaddch(y + 2, x, ' ');
        }
    }

    void moveToward(int player_y, int player_x, Player &player){
        if(!alive) return;

        int  queue_y[height * width];
        int  queue_x[height * width];
        int  from_y[height][width];
        int  from_x[height][width];
        bool visited[height][width];

        for(int i = 0; i < height; i++)
            for(int j = 0; j < width; j++)
                visited[i][j] = false;

        int head = 0, tail = 0;
        queue_y[tail] = y;
        queue_x[tail] = x;
        tail++;
        visited[y][x] = true;
        from_y[y][x]  = -1;
        from_x[y][x]  = -1;

        int dy[4] = {-1, 1, 0, 0};
        int dx[4] = { 0, 0,-1, 1};

        bool found = false;
        while(head < tail){
            int cy = queue_y[head];
            int cx = queue_x[head];
            head++;
            if(cy == player_y && cx == player_x){ found = true; break; }
            for(int d = 0; d < 4; d++){
                int ny = cy + dy[d];
                int nx = cx + dx[d];
                if(ny < 0 || ny >= height || nx < 0 || nx >= width) continue;
                if(visited[ny][nx]) continue;
                if(grid[ny][nx] == '*' || grid[ny][nx] == '&') continue;
                visited[ny][nx] = true;
                from_y[ny][nx]  = cy;
                from_x[ny][nx]  = cx;
                queue_y[tail]   = ny;
                queue_x[tail]   = nx;
                tail++;
            }
        }

        if(!found) return;


        int step_y = player_y;
        int step_x = player_x;
        while(from_y[step_y][step_x] != y || from_x[step_y][step_x] != x){
            int py = from_y[step_y][step_x];
            int px = from_x[step_y][step_x];
            step_y = py;
            step_x = px;
        }

        if(step_y == player_y && step_x == player_x){
            player.damage(10);
            return;
        }

        grid[y][x] = ' ';
        mvaddch(y + 2, x, ' ');
        y = step_y;
        x = step_x;
        grid[y][x] = 'Z';
        mvaddch(y + 2, x, 'Z');
    }
};

class Bullet{
    int x, y;
    int dy, dx;

public:
    bool active;

    Bullet(){
        x = y = dy = dx = 0;
        active = false;
    }

    void fire(int start_y, int start_x, direction dir){
        y  = start_y;
        x  = start_x;
        dy = 0; dx = 0;
        if(dir == TOP)    dy = -1;
        if(dir == BOTTOM) dy =  1;
        if(dir == LEFT)   dx = -1;
        if(dir == RIGHT)  dx =  1;
        active = true;
    }

    void step(int &hit_y, int &hit_x){
        if(!active) return;

        if(grid[y][x] == '-'){
            grid[y][x] = ' ';
            mvaddch(y + 2, x, ' ');
        }

        int ny = y + dy;
        int nx = x + dx;

        if(ny <= 0 || ny >= height-1 || nx <= 0 || nx >= width-1){
            active = false;
            return;
        }
        if(grid[ny][nx] == '*' || grid[ny][nx] == '&'){
            active = false;
            return;
        }
        if(grid[ny][nx] == 'Z'){
            hit_y  = ny;
            hit_x  = nx;
            active = false;
            return;
        }

        y = ny;
        x = nx;
        grid[y][x] = '-';
        mvaddch(y + 2, x, '-');
    }
};


int main(){

    initscr();
    cbreak();
    noecho();
    curs_set(0);
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);

    const int MAX_ZOMBIES = 15;
    const int MAX_BULLETS = 5;
    const int BUILD_TIME  = 20;


    int spawn_y[15] = { 1,  4,  8, 14, 21,   2,  6, 11, 18, 25,   1,  5, 14, 22, 28};
    int spawn_x[15] = {48, 48, 48, 48, 48,  45, 45, 45, 45, 45,  42, 42, 42, 42, 42};

    Zombie zombies[MAX_ZOMBIES];
    Bullet bullets[MAX_BULLETS];
    Player player;

    initiate_map(player.getY(), player.getX());
    print_map();

    while(game_status){


        int zombie_count;
        if(current_round <= 2)      zombie_count = 5;
        else if(current_round == 5) zombie_count = 10;
        else                        zombie_count = 15;


        int zombie_speed;
        if(current_round <= 2)      zombie_speed = 10;
        else if(current_round == 4) zombie_speed = 7;
        else                        zombie_speed = 4;

        reset_map(player.getY(), player.getX());
        for(int i = 0; i < MAX_BULLETS; i++) bullets[i].active = false;
        for(int i = 0; i < MAX_ZOMBIES; i++) zombies[i].alive  = false;

        clear();
        print_map();


        time_t build_start = time(NULL);

        while(game_status){
            int elapsed   = (int)(time(NULL) - build_start);
            int remaining = BUILD_TIME - elapsed;
            if(remaining <= 0){
                player.setmode(NORMAL);
                break;
            }

            mvprintw(0, 0, "HP: %d | Resources: %d | Mode: ", player.getHealth(), player.getResource());
            if(player.getmode() == BUILD)       printw("BUILD  ");
            else if(player.getmode() == ERASE)  printw("ERASE  ");
            else                                printw("NORMAL ");
            mvprintw(1, 0, "Round: %d | Ammo: %d | Build time: %2d sec   ",
                     current_round, player.getAmmo(), remaining);
            refresh();
            napms(80);

            int ch = getch();
            int new_y = player.getY();
            int new_x = player.getX();

            switch(ch){
                case 'w': new_y--; player.setdirection(TOP);    break;
                case 's': new_y++; player.setdirection(BOTTOM); break;
                case 'a': new_x--; player.setdirection(LEFT);   break;
                case 'd': new_x++; player.setdirection(RIGHT);  break;
                case 'b': player.setmode(BUILD);  break;
                case 'n': player.setmode(NORMAL); break;
                case 'm': player.setmode(ERASE);  break;
                case 'q': game_status = false;    break;
                default:  break;
            }

            if(new_y != player.getY() || new_x != player.getX())
                player.movement(new_y, new_x, player.getmode());
        }
        if(!game_status) break;


        for(int i = 0; i < zombie_count; i++){
            if(grid[spawn_y[i]][spawn_x[i]] == ' '){
                zombies[i].spawn(spawn_y[i], spawn_x[i]);
            }
        }

        print_map();
        refresh();

        int tick = 0;

        while(game_status){
            napms(50);
            tick++;

            int alive_count = 0;
            for(int i = 0; i < zombie_count; i++)
                if(zombies[i].isAlive()) alive_count++;

            if(alive_count == 0) break;

            mvprintw(0, 0, "HP: %d | Resources: %d | Mode: ", player.getHealth(), player.getResource());
            if(player.getmode() == BUILD)       printw("BUILD  ");
            else if(player.getmode() == ERASE)  printw("ERASE  ");
            else                                printw("NORMAL ");
            mvprintw(1, 0, "Round: %d | Ammo: %d | Zombies: %d   ",
                     current_round, player.getAmmo(), alive_count);

            mvaddch(player.getY() + 2, player.getX(), '@');
            refresh();

            int ch = getch();
            int new_y = player.getY();
            int new_x = player.getX();

            switch(ch){
                case 'w': new_y--; player.setdirection(TOP);    break;
                case 's': new_y++; player.setdirection(BOTTOM); break;
                case 'a': new_x--; player.setdirection(LEFT);   break;
                case 'd': new_x++; player.setdirection(RIGHT);  break;
                case KEY_UP:    player.setdirection(TOP);    break;
                case KEY_DOWN:  player.setdirection(BOTTOM); break;
                case KEY_LEFT:  player.setdirection(LEFT);   break;
                case KEY_RIGHT: player.setdirection(RIGHT);  break;
                case ' ':
                    if(player.shoot()){
                        for(int i = 0; i < MAX_BULLETS; i++){
                            if(!bullets[i].active){
                                bullets[i].fire(player.getY(), player.getX(),
                                                player.getdirection());
                                break;
                            }
                        }
                    }
                    break;
                case 'q': game_status = false; break;
                default:  break;
            }

            if(!game_status) break;

            if(new_y != player.getY() || new_x != player.getX())
                player.movement(new_y, new_x, player.getmode());


            for(int i = 0; i < MAX_BULLETS; i++){
                if(!bullets[i].active) continue;
                int hit_y = -1, hit_x = -1;
                bullets[i].step(hit_y, hit_x);
                if(hit_y != -1){
                    for(int j = 0; j < zombie_count; j++){
                        if(zombies[j].isAlive()
                        && zombies[j].getY() == hit_y
                        && zombies[j].getX() == hit_x){
                            zombies[j].hit(30);
                            break;
                        }
                    }
                }
            }

            if(tick % zombie_speed == 0){
                for(int i = 0; i < zombie_count; i++){
                    if(!zombies[i].isAlive()) continue;
                    zombies[i].moveToward(player.getY(), player.getX(), player);
                    if(!game_status) break;
                }

                if(grid[player.getY()][player.getX()] != '@'){
                    grid[player.getY()][player.getX()] = '@';
                    mvaddch(player.getY() + 2, player.getX(), '@');
                }
            }
        }

        if(!game_status) break;

        // Round over — give bonuses and go straight to next build phase
        player.addAmmo(10);
        player.addResource(60);
        current_round++;
    }

    // ── Game over ─────────────────────────────────────────────────────────
    clear();
    refresh();
    nodelay(stdscr, FALSE);
    endwin();
    return 0;
}