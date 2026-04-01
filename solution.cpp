#include <bits/stdc++.h>
using namespace std;

struct Pos { int r, c; };

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int H, W;
    if (!(cin >> H >> W)) return 0;
    vector<string> grid(H);
    for (int i = 0; i < H; ++i) cin >> grid[i];
    char init_dir_ch;
    if (!(cin >> init_dir_ch)) return 0;

    vector<vector<char>> base(H, vector<char>(W, '.'));
    deque<Pos> snake;
    vector<vector<int>> is_body(H, vector<int>(W, 0));
    Pos head{-1,-1};
    for (int r = 0; r < H; ++r) {
        for (int c = 0; c < W; ++c) {
            char ch = grid[r][c];
            if (ch == '#') base[r][c] = '#';
            else if (ch == '*') base[r][c] = '*';
            else if (ch == '@') head = {r,c};
            else if (ch == 'o') is_body[r][c] = 1;
            else base[r][c] = '.';
        }
    }
    if (head.r == -1) return 0;

    snake.push_back(head);
    vector<vector<int>> used(H, vector<int>(W, 0));
    used[head.r][head.c] = 1;
    auto inb = [&](int r,int c){ return r>=0 && r<H && c>=0 && c<W; };
    while (true) {
        Pos cur = snake.back();
        bool found = false;
        static int dr[4] = {-1,1,0,0};
        static int dc[4] = {0,0,-1,1};
        for (int k=0;k<4;k++){
            int nr = cur.r + dr[k], nc = cur.c + dc[k];
            if (inb(nr,nc) && is_body[nr][nc] && !used[nr][nc]) {
                used[nr][nc] = 1;
                snake.push_back({nr,nc});
                found = true;
                break;
            }
        }
        if (!found) break;
    }

    auto dirvec = [&](char ch)->pair<int,int>{
        if (ch=='U') return {-1,0};
        if (ch=='D') return {1,0};
        if (ch=='L') return {0,-1};
        if (ch=='R') return {0,1};
        return {0,0};
    };
    auto opposite = [&](char a, char b){
        if ((a=='U'&&b=='D')||(a=='D'&&b=='U')||(a=='L'&&b=='R')||(a=='R'&&b=='L')) return true;
        return false;
    };

    char cur_dir = init_dir_ch;

    auto print_map = [&](){
        vector<string> out(H, string(W, '.'));
        for (int r=0;r<H;r++) for (int c=0;c<W;c++) {
            if (base[r][c] == '#') out[r][c] = '#';
            else if (base[r][c] == '*') out[r][c] = '*';
            else out[r][c] = '.';
        }
        for (size_t i=0;i<snake.size();i++){
            Pos p = snake[i];
            out[p.r][p.c] = (i==0? '@' : 'o');
        }
        for (int r=0;r<H;r++){
            cout << out[r] << "\n";
        }
    };

    int rounds = 0;
    string cmd;
    while (cin >> cmd) {
        if (cmd.empty()) continue;
        char step = cmd[0];
        char next_dir = cur_dir;
        if (step=='L'||step=='R'||step=='U'||step=='D') next_dir = step;
        else if (step=='N') { }
        if (opposite(cur_dir, next_dir)) {
            break;
        }
        cur_dir = next_dir;
        auto d = dirvec(cur_dir);
        Pos new_head{ snake.front().r + d.first, snake.front().c + d.second };
        bool dead = false;
        if (!inb(new_head.r, new_head.c)) { dead = true; }
        else if (base[new_head.r][new_head.c] == '#') { dead = true; }
        if (!dead) {
            bool occupies = false;
            for (size_t i=0;i<snake.size();i++){
                if (snake[i].r==new_head.r && snake[i].c==new_head.c) {
                    if (i == snake.size()-1 && base[new_head.r][new_head.c] != '*') {
                        occupies = false;
                    } else {
                        occupies = true;
                    }
                    break;
                }
            }
            if (occupies) dead = true;
        }
        if (dead) break;

        bool ate = false;
        if (base[new_head.r][new_head.c] == '*') {
            ate = true;
            base[new_head.r][new_head.c] = '.';
        }

        snake.push_front(new_head);
        if (!ate) {
            snake.pop_back();
        }

        ++rounds;
        cout << "Round: " << rounds << "\n";
        print_map();
    }

    int score = (int)snake.size() + rounds;
    cout << "Game Over\n";
    cout << "Score: " << score << "\n";
    return 0;
}

