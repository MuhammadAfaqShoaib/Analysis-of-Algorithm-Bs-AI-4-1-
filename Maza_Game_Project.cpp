#include <iostream>
#include <vector>
#include <stack>
#include <algorithm>
#include <random>
#include <chrono>
#include <cstdlib> // For system("cls")

using namespace std;

// Dimensions must be ODD
const int WIDTH = 11;
const int HEIGHT = 11;

// Directions: Up, Right, Down, Left
int dx[4] = {0, 1, 0, -1};
int dy[4] = {-1, 0, 1, 0};

// A simple structure to hold X and Y coordinates
struct Position {
    int x, y;
};

// Structure used for Kruskal's algorithm walls
struct Wall {
    int wx, wy;   // Wall coordinates
    int c1x, c1y; // First cell
    int c2x, c2y; // Second cell
};

// Structure used for Prim's algorithm frontiers
struct Frontier {
    int nx, ny; // New cell
    int px, py; // Previous cell (the maze cell it connects to)
};

class MazeGame {
private:
    vector<vector<char>> maze;
    int steps;
    Position player;
    Position goal;
    
    // Random number generator setup
    mt19937 rng;

public:
    MazeGame(int algorithm = 1) {
        // Initialize the maze with the correct dimensions
        maze = vector<vector<char>>(HEIGHT, vector<char>(WIDTH, '#'));
        steps = 0;

        // Setup random seed based on current time
        rng.seed(chrono::system_clock::now().time_since_epoch().count());

        // Generate maze based on user choice
        if (algorithm == 1) generate_maze_dfs();
        else if (algorithm == 2) generate_maze_kruskal();
        else if (algorithm == 3) generate_maze_prim();
        else generate_maze_dfs();

        // Set player and goal positions
        player = {1, 1};
        goal = {WIDTH - 2, HEIGHT - 2};
        
        maze[player.y][player.x] = 'P';
        maze[goal.y][goal.x] = 'G';
    }

    // ------------------------------------------------------------
    // Algorithm 1: Randomized DFS (Recursive Backtracker)
    // ------------------------------------------------------------
    void generate_maze_dfs() {
        stack<Position> s;
        Position start = {1, 1};
        maze[start.y][start.x] = ' ';
        s.push(start);

        while (!s.empty()) {
            Position current = s.top();
            s.pop();

            // Create and shuffle directions
            vector<int> dirs = {0, 1, 2, 3};
            shuffle(dirs.begin(), dirs.end(), rng);

            for (int d : dirs) {
                int nx = current.x + dx[d] * 2;
                int ny = current.y + dy[d] * 2;

                // Check boundaries and if it's an unvisited wall
                if (nx > 0 && nx < WIDTH - 1 && ny > 0 && ny < HEIGHT - 1 && maze[ny][nx] == '#') {
                    maze[ny][nx] = ' '; // Carve new cell
                    maze[current.y + dy[d]][current.x + dx[d]] = ' '; // Carve wall between them
                    s.push(Position{nx, ny});
                }
            }
        }
    }

    // ------------------------------------------------------------
    // Algorithm 2: Randomized Kruskal's
    // ------------------------------------------------------------
    // Helper arrays for Kruskal's Disjoint Set (Union-Find)
    int parent[HEIGHT * WIDTH];
    
    int find_set(int v) {
        if (v == parent[v])
            return v;
        return parent[v] = find_set(parent[v]);
    }

    void union_set(int a, int b) {
        a = find_set(a);
        b = find_set(b);
        if (a != b) parent[b] = a;
    }

    void generate_maze_kruskal() {
        // Initialize all potential passage cells (odd coordinates)
        for (int y = 1; y < HEIGHT - 1; y += 2) {
            for (int x = 1; x < WIDTH - 1; x += 2) {
                maze[y][x] = ' ';
                int id = y * WIDTH + x; // Convert 2D to 1D ID
                parent[id] = id;
            }
        }

        vector<Wall> walls;

        // Collect all possible walls between passages
        for (int y = 1; y < HEIGHT - 1; y += 2) {
            for (int x = 1; x < WIDTH - 1; x += 2) {
                if (x + 2 < WIDTH - 1) walls.push_back({x + 1, y, x, y, x + 2, y}); // Right wall
                if (y + 2 < HEIGHT - 1) walls.push_back({x, y + 1, x, y, x, y + 2}); // Bottom wall
            }
        }

        // Shuffle the walls
        shuffle(walls.begin(), walls.end(), rng);

        // Process walls
        for (Wall w : walls) {
            int id1 = w.c1y * WIDTH + w.c1x;
            int id2 = w.c2y * WIDTH + w.c2x;

            // If the two cells are not connected, break the wall and connect them
            if (find_set(id1) != find_set(id2)) {
                union_set(id1, id2);
                maze[w.wy][w.wx] = ' '; // Remove the wall
            }
        }
    }

    // ------------------------------------------------------------
    // Algorithm 3: Prim's algorithm (frontier method)
    // ------------------------------------------------------------
    void generate_maze_prim() {
        Position start = {1, 1};
        maze[start.y][start.x] = ' ';
        vector<Frontier> frontiers;

        // Add initial frontiers
        for (int d = 0; d < 4; d++) {
            int nx = start.x + dx[d] * 2;
            int ny = start.y + dy[d] * 2;
            if (nx > 0 && nx < WIDTH - 1 && ny > 0 && ny < HEIGHT - 1) {
                frontiers.push_back({nx, ny, start.x, start.y});
            }
        }

        while (!frontiers.empty()) {
            // Pick a random frontier
            int idx = rng() % frontiers.size();
            Frontier f = frontiers[idx];
            
            // Remove it from the list by swapping with the last element and popping
            frontiers[idx] = frontiers.back();
            frontiers.pop_back();

            if (maze[f.ny][f.nx] == '#') {
                maze[f.ny][f.nx] = ' '; // Carve passage
                maze[f.ny - (f.ny - f.py) / 2][f.nx - (f.nx - f.px) / 2] = ' '; // Carve wall between

                // Add new frontiers
                for (int d = 0; d < 4; d++) {
                    int nx = f.nx + dx[d] * 2;
                    int ny = f.ny + dy[d] * 2;
                    if (nx > 0 && nx < WIDTH - 1 && ny > 0 && ny < HEIGHT - 1 && maze[ny][nx] == '#') {
                        frontiers.push_back({nx, ny, f.nx, f.ny});
                    }
                }
            }
        }
    }

    // ------------------------------------------------------------
    // Display and movement
    // ------------------------------------------------------------
    void clear_screen() {
        // Use 'cls' for Windows and 'clear' for Linux/Mac
        #ifdef _WIN32
            system("cls");
        #else
            system("clear");
        #endif
    }

    void display() {
        clear_screen();
        cout << "\n=== MAZE GAME ===\n";
        cout << "Controls: W(up) S(down) A(left) D(right) | Q(quit)\n";
        cout << "Steps: " << steps << " | Find 'G'\n\n";

        for (int y = 0; y < HEIGHT; y++) {
            for (int x = 0; x < WIDTH; x++) {
                cout << maze[y][x] << ' ';
            }
            cout << '\n';
        }
        cout << '\n';
    }

    bool move(char cmd) {
        int new_x = player.x;
        int new_y = player.y;

        if (cmd == 'w') new_y -= 1;
        else if (cmd == 's') new_y += 1;
        else if (cmd == 'a') new_x -= 1;
        else if (cmd == 'd') new_x += 1;
        else return false; // Invalid command

        // Check bounds and walls
        if (new_x < 0 || new_x >= WIDTH || new_y < 0 || new_y >= HEIGHT) return false;
        if (maze[new_y][new_x] == '#') return false;

        // Clear old position
        maze[player.y][player.x] = ' ';
        
        // Update new position
        player.x = new_x;
        player.y = new_y;
        steps++;

        // Check for win
        if (maze[player.y][player.x] == 'G') {
            cout << "\n CONGRATULATIONS! You reached the goal in " << steps << " steps! \n\n";
            return true;
        }

        // Draw new player position
        maze[player.y][player.x] = 'P';
        return false;
    }

    void play() {
        bool game_won = false;
        char cmd;
        while (!game_won) {
            display();
            cout << "Your move: ";
            cin >> cmd;
            cmd = tolower(cmd); // Convert to lowercase just in case

            if (cmd == 'q') {
                cout << "Game quit! See you next time.\n";
                break;
            }
            game_won = move(cmd);
        }
    }
};

int main() {
    string choice;
    
    // The "Game Loop" - this keeps running until we explicitly break out of it
    while (true) {
        cout << "\n=========================================\n";
        cout << "         MAZE GENERATOR MENU\n";
        cout << "=========================================\n";
        cout << "Choose maze generation algorithm:\n";
        cout << "1. Randomized DFS (Recursive Backtracker)\n";
        cout << "2. Randomized Kruskal's algorithm\n";
        cout << "3. Prim's algorithm (frontier)\n";
        cout << "-----------------------------------------\n";
        cout << "Or type 'q' to completely exit the program.\n";
        cout << "Enter 1, 2, 3, or q: ";
        
        cin >> choice;

        // Check if the user wants to quit the whole program
        if (choice == "q" || choice == "Q") {
            cout << "Exiting program. Goodbye!\n";
            break; // This breaks the while(true) loop and ends the program
        }

        // Determine which algorithm to run
        int alg = 1; // Default to 1
        if (choice == "2") {
            alg = 2;
        } else if (choice == "3") {
            alg = 3;
        } else if (choice != "1") {
            cout << "Invalid input, defaulting to Algorithm 1.\n";
        }

        // Create and play the game
        MazeGame game(alg);
        game.play();
        
        // When game.play() finishes (either they win or press 'q' during the game),
        // the code reaches here and loops all the way back up to the menu!
    }

    return 0;
}