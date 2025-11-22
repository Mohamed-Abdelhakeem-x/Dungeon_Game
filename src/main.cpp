/*
Author: WolfHakeem
*/

#include <iostream>
#include <vector>
#include <queue>
#include <unordered_map>
#include <unordered_set>
#include <fstream>
#include <algorithm>
#include <deque>
#include <SFML/Graphics.hpp>
using namespace std;

// Constants
namespace GameConfig {
    constexpr int ROWS = 10;
    constexpr int COLS = 16;
    constexpr int TILE_SIZE = 48;
    constexpr int WINDOW_WIDTH = COLS * TILE_SIZE;
    constexpr int WINDOW_HEIGHT = ROWS * TILE_SIZE;
    constexpr int MAX_HEALTH = 20;
    constexpr int INITIAL_HEALTH = 12;
    constexpr int HEALTH_PER_MOVE = 1;
    constexpr int HEALTH_PER_ITEM = 3;
    constexpr int DAMAGE_PER_ENEMY = 4;
    constexpr int ENEMY_PATH_UPDATE_INTERVAL = 20;
    constexpr int ENEMY_MOVE_INTERVAL = 10;
}

// Position helper struct
struct Position {
    int x, y;
    
    Position(int x = 0, int y = 0) : x(x), y(y) {}
    
    bool operator==(const Position& other) const {
        return x == other.x && y == other.y;
    }
    
    bool operator!=(const Position& other) const {
        return !(*this == other);
    }
};

// Direction constants
namespace Direction {
    constexpr int UP = 0;
    constexpr int RIGHT = 1;
    constexpr int DOWN = 2;
    constexpr int LEFT = 3;
    constexpr int DX[4] = {-1, 0, 1, 0};
    constexpr int DY[4] = {0, 1, 0, -1};
}

// A* Pathfinding Node
class AStarNode {
public:
    Position pos;
    int g, h;
    AStarNode* parent;
    
    AStarNode(Position pos, int g = 0, int h = 0, AStarNode* parent = nullptr)
        : pos(pos), g(g), h(h), parent(parent) {}
    
    int f() const { return g + h; }
};

// A* Pathfinder class
class AStarPathfinder {
public:
    static vector<Position> findPath(const Position& start, const Position& target,
                                         const vector<string>& grid, int rows, int cols) {
        if (start == target) return {};
        
        auto key = [](int x, int y) { return x * 1000 + y; };
        unordered_map<int, AStarNode*> allNodes;
        auto cmp = [](AStarNode* a, AStarNode* b) { return a->f() > b->f(); };
        priority_queue<AStarNode*, vector<AStarNode*>, decltype(cmp)> openSet(cmp);
        unordered_set<int> closedSet;
        
        int h = manhattanDistance(start, target);
        AStarNode* startNode = new AStarNode(start, 0, h, nullptr);
        openSet.push(startNode);
        allNodes[key(start.x, start.y)] = startNode;
        
        while (!openSet.empty()) {
            AStarNode* current = openSet.top();
            openSet.pop();
            
            if (current->pos == target) {
                vector<Position> path = reconstructPath(current, start);
                cleanup(allNodes);
                return path;
            }
            
            closedSet.insert(key(current->pos.x, current->pos.y));
            
            for (int d = 0; d < 4; d++) {
                int nx = current->pos.x + Direction::DX[d];
                int ny = current->pos.y + Direction::DY[d];
                
                if (!isValid(nx, ny, rows, cols, grid)) continue;
                
                int nodeKey = key(nx, ny);
                if (closedSet.count(nodeKey)) continue;
                
                int newG = current->g + 1;
                int newH = manhattanDistance(Position(nx, ny), target);
                
                if (!allNodes.count(nodeKey) || newG < allNodes[nodeKey]->g) {
                    AStarNode* newNode = new AStarNode(Position(nx, ny), newG, newH, current);
                    allNodes[nodeKey] = newNode;
                    openSet.push(newNode);
                }
            }
        }
        
        cleanup(allNodes);
        return {};
    }
    
private:
    static int manhattanDistance(const Position& a, const Position& b) {
        return abs(a.x - b.x) + abs(a.y - b.y);
    }
    
    static bool isValid(int x, int y, int rows, int cols, const vector<string>& grid) {
        if (x < 0 || x >= rows || y < 0 || y >= cols) return false;
        return grid[x][y] != '#';
    }
    
    static vector<Position> reconstructPath(AStarNode* node, const Position& start) {
        vector<Position> path;
        AStarNode* current = node;
        
        while (current && current->pos != start) {
            path.push_back(current->pos);
            current = current->parent;
        }
        
        reverse(path.begin(), path.end());
        return path;
    }
    
    static void cleanup(unordered_map<int, AStarNode*>& nodes) {
        for (auto& pair : nodes) {
            delete pair.second;
        }
    }
};

// Item class
class Item {
public:
    Position position;
    bool collected;
    
    Item(Position pos) : position(pos), collected(false) {}
    
    void collect() { collected = true; }
    bool isCollected() const { return !collected; }
};

// Enemy class
class Enemy {
private:
    Position position;
    vector<Position> path;
    size_t pathIndex;
    
public:
    Enemy(Position pos) : position(pos), pathIndex(0) {}
    
    Position getPosition() const { return position; }
    
    void updatePath(const Position& target, const vector<string>& grid, int rows, int cols) {
        path = AStarPathfinder::findPath(position, target, grid, rows, cols);
        pathIndex = 0;
    }
    
    bool move() {
        if (pathIndex < path.size()) {
            position = path[pathIndex++];
            return true;
        }
        return false;
    }
    
    void setPosition(Position pos) { position = pos; }
};

// Player class
class Player {
private:
    Position position;
    int health;
    
public:
    Player(Position pos, int initialHealth = GameConfig::INITIAL_HEALTH)
        : position(pos), health(initialHealth) {}
    
    Position getPosition() const { return position; }
    int getHealth() const { return health; }
    
    void setPosition(Position pos) { position = pos; }
    void setHealth(int h) { health = min(h, GameConfig::MAX_HEALTH); }
    
    void takeDamage(int amount) { health -= amount; }
    void heal(int amount) { 
        health += amount;
        if (health > GameConfig::MAX_HEALTH) health = GameConfig::MAX_HEALTH;
    }
    
    bool isAlive() const { return health > 0; }
    
    bool move(Position newPos, int moveCost = GameConfig::HEALTH_PER_MOVE) {
        if (health - moveCost <= 0) return false;
        position = newPos;
        health -= moveCost;
        return true;
    }
};

// Dungeon class
class Dungeon {
private:
    vector<string> grid;
    int rows, cols;
    Position exitPosition;
    
public:
    Dungeon(int rows, int cols) : rows(rows), cols(cols) {
        grid.resize(rows, string(cols, '.'));
    }
    
    void initializeDemo() {
        // Clear grid
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                grid[i][j] = '.';
            }
        }
        
        // Create walls
        for (int j = 0; j < cols; j++) {
            grid[0][j] = '#';
            grid[rows - 1][j] = '#';
        }
        for (int i = 0; i < rows; i++) {
            grid[i][0] = '#';
            grid[i][cols - 1] = '#';
        }
        
        // Add internal obstacles
        for (int i = 2; i < rows - 2; i += 2) {
            for (int j = 2; j < cols - 2; j += 4) {
                grid[i][j] = '#';
            }
        }
        
        exitPosition = Position(rows - 2, cols - 2);
        grid[exitPosition.x][exitPosition.y] = 'E';
    }
    
    bool isValidPosition(const Position& pos) const {
        return pos.x >= 0 && pos.x < rows && pos.y >= 0 && pos.y < cols;
    }
    
    bool isWall(const Position& pos) const {
        if (!isValidPosition(pos)) return true;
        return grid[pos.x][pos.y] == '#';
    }
    
    bool isWalkable(const Position& pos) const {
        return isValidPosition(pos) && !isWall(pos);
    }
    
    Position getExitPosition() const { return exitPosition; }
    
    void setCell(const Position& pos, char c) {
        if (isValidPosition(pos)) {
            grid[pos.x][pos.y] = c;
        }
    }
    
    char getCell(const Position& pos) const {
        if (isValidPosition(pos)) return grid[pos.x][pos.y];
        return '#';
    }
    
    const vector<string>& getGrid() const { return grid; }
    int getRows() const { return rows; }
    int getCols() const { return cols; }
    
    void clearCell(const Position& pos) {
        if (isValidPosition(pos) && grid[pos.x][pos.y] != '#' && grid[pos.x][pos.y] != 'E') {
            grid[pos.x][pos.y] = '.';
        }
    }
};

// Renderer class
class Renderer {
private:
    sf::RenderWindow* window;
    sf::RectangleShape tileShape;
    sf::Font font;
    sf::Text hudText;
    bool fontLoaded;
    
    sf::Color getColorForCell(char cell) const {
        switch (cell) {
            case '#': return sf::Color(100, 100, 100);  // Wall - Gray
            case 'P': return sf::Color(50, 200, 50);    // Player - Green
            case 'E': return sf::Color(200, 180, 50);   // Exit - Yellow
            case 'I': return sf::Color(50, 150, 200);   // Item - Blue
            case 'M': return sf::Color(200, 50, 50);    // Enemy - Red
            default:  return sf::Color(80, 80, 120);    // Floor - Dark Blue
        }
    }
    
public:
    Renderer(sf::RenderWindow* win) : window(win), fontLoaded(false) {
        tileShape.setSize(sf::Vector2f(GameConfig::TILE_SIZE - 2, GameConfig::TILE_SIZE - 2));
        
        // Try to load font (best-effort)
        fontLoaded = font.loadFromFile("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf");
        if (fontLoaded) {
            hudText.setFont(font);
            hudText.setCharacterSize(16);
        }
    }
    
    void render(const Dungeon& dungeon, const Player& player) {
        window->clear(sf::Color(30, 30, 30));
        
        // Draw tiles
        for (int i = 0; i < dungeon.getRows(); i++) {
            for (int j = 0; j < dungeon.getCols(); j++) {
                Position pos(i, j);
                char cell = dungeon.getCell(pos);
                
                tileShape.setPosition(j * GameConfig::TILE_SIZE + 1, 
                                     i * GameConfig::TILE_SIZE + 1);
                tileShape.setFillColor(getColorForCell(cell));
                window->draw(tileShape);
            }
        }
        
        // Draw HUD
        if (fontLoaded) {
            string hudString = "Health: " + to_string(player.getHealth()) +
                                   "   Controls: WASD move  R DP  K Save  L Load  Q Quit";
            hudText.setString(hudString);
            hudText.setPosition(5, GameConfig::WINDOW_HEIGHT - 22);
            window->draw(hudText);
        }
        
        window->display();
    }
};

// Game class
class Game {
private:
    Dungeon dungeon;
    Player player;
    vector<Item> items;
    vector<Enemy> enemies;
    int ticks;
    
    void refreshGridMarkers() {
        // Clear dynamic markers
        for (int i = 0; i < dungeon.getRows(); i++) {
            for (int j = 0; j < dungeon.getCols(); j++) {
                Position pos(i, j);
                char cell = dungeon.getCell(pos);
                if (cell != '#' && cell != 'E') {
                    dungeon.setCell(pos, '.');
                }
            }
        }
        
        // Place items
        for (const auto& item : items) {
            if (!item.isCollected()) {
                dungeon.setCell(item.position, 'I');
            }
        }
        
        // Place enemies
        for (const auto& enemy : enemies) {
            dungeon.setCell(enemy.getPosition(), 'M');
        }
        
        // Place player
        dungeon.setCell(player.getPosition(), 'P');
        
        // Place exit
        dungeon.setCell(dungeon.getExitPosition(), 'E');
    }
    
    int findItemIndex(const Position& pos) const {
        for (size_t i = 0; i < items.size(); i++) {
            if (items[i].position == pos && !items[i].isCollected()) {
                return static_cast<int>(i);
            }
        }
        return -1;
    }
    
    bool handlePlayerMove(Position newPos) {
        if (!dungeon.isWalkable(newPos)) {
            return false;
        }
        
        int newHealth = player.getHealth() - GameConfig::HEALTH_PER_MOVE;
        
        // Check for item
        int itemIdx = findItemIndex(newPos);
        if (itemIdx != -1 && !items[itemIdx].isCollected()) {
            newHealth += GameConfig::HEALTH_PER_ITEM;
            items[itemIdx].collect();
            cout << "Picked up item! +3 health\n";
        }
        
        // Check for enemy collision
        for (const auto& enemy : enemies) {
            if (enemy.getPosition() == newPos) {
                newHealth -= GameConfig::DAMAGE_PER_ENEMY;
                cout << "Fought a monster! -4 health\n";
            }
        }
        
        if (newHealth <= 0) {
            cout << "You would die moving there. Move cancelled.\n";
            return false;
        }
        
        player.setPosition(newPos);
        player.setHealth(newHealth);
        
        // Check victory
        if (player.getPosition() == dungeon.getExitPosition()) {
            cout << "You reached the exit! Victory!\n";
            return true; // Signal victory
        }
        
        refreshGridMarkers();
        return false;
    }
    
    void updateEnemies() {
        // Update enemy paths periodically
        if (ticks % GameConfig::ENEMY_PATH_UPDATE_INTERVAL == 0) {
            for (auto& enemy : enemies) {
                enemy.updatePath(player.getPosition(), dungeon.getGrid(), 
                               dungeon.getRows(), dungeon.getCols());
            }
        }
        
        // Move enemies periodically
        if (ticks % GameConfig::ENEMY_MOVE_INTERVAL == 0) {
            for (auto& enemy : enemies) {
                Position oldPos = enemy.getPosition();
                enemy.move();
                
                // Check if enemy hit player
                if (enemy.getPosition() == player.getPosition()) {
                    player.takeDamage(GameConfig::DAMAGE_PER_ENEMY);
                    cout << "An enemy hit you! -4 health. Health now " 
                             << player.getHealth() << "\n";
                }
            }
            refreshGridMarkers();
        }
    }
    
public:
    Game() : dungeon(GameConfig::ROWS, GameConfig::COLS),
             player(Position(1, 1), GameConfig::INITIAL_HEALTH),
             ticks(0) {
        initialize();
    }
    
    void initialize() {
        dungeon.initializeDemo();
        
        // Place items
        items.clear();
        items.push_back(Item(Position(2, 4)));
        items.push_back(Item(Position(5, 12)));
        
        // Place enemies
        enemies.clear();
        enemies.push_back(Enemy(Position(3, 6)));
        enemies.push_back(Enemy(Position(6, 9)));
        
        player.setPosition(Position(1, 1));
        player.setHealth(GameConfig::INITIAL_HEALTH);
        
        refreshGridMarkers();
    }
    
    bool processInput(sf::Keyboard::Key key) {
        Position currentPos = player.getPosition();
        Position newPos = currentPos;
        
        switch (key) {
            case sf::Keyboard::W: newPos.x--; break;
            case sf::Keyboard::S: newPos.x++; break;
            case sf::Keyboard::A: newPos.y--; break;
            case sf::Keyboard::D: newPos.y++; break;
            case sf::Keyboard::R:
                computeBestSurvival();
                return false;
            case sf::Keyboard::K:
                saveGame("save.txt");
                return false;
            case sf::Keyboard::L:
                loadGame("save.txt");
                return false;
            default:
                return false;
        }
        
        if (newPos != currentPos) {
            return handlePlayerMove(newPos);
        }
        
        return false;
    }
    
    void update() {
        ticks++;
        updateEnemies();
        
        if (!player.isAlive()) {
            cout << "You died!\n";
        }
    }
    
    void render(Renderer& renderer) {
        renderer.render(dungeon, player);
    }
    
    bool isGameOver() const {
        return !player.isAlive();
    }
    
    void computeBestSurvival() {
        int K = static_cast<int>(items.size());
        int MAXMASK = 1 << K;
        const int INF_NEG = -1;
        
        vector<vector<vector<int>>> best(
            dungeon.getRows(),
            vector<vector<int>>(
                dungeon.getCols(),
                vector<int>(MAXMASK, INF_NEG)
            )
        );
        
        struct State {
            int x, y, mask, health;
        };
        
        deque<State> queue;
        int startMask = 0;
        best[player.getPosition().x][player.getPosition().y][startMask] = player.getHealth();
        queue.push_back({player.getPosition().x, player.getPosition().y, startMask, player.getHealth()});
        
        int result = INF_NEG;
        
        while (!queue.empty()) {
            State s = queue.front();
            queue.pop_front();
            
            if (s.health != best[s.x][s.y][s.mask]) continue;
            
            if (Position(s.x, s.y) == dungeon.getExitPosition()) {
                result = max(result, s.health);
            }
            
            for (int d = 0; d < 4; d++) {
                int nx = s.x + Direction::DX[d];
                int ny = s.y + Direction::DY[d];
                Position npos(nx, ny);
                
                if (!dungeon.isWalkable(npos)) continue;
                
                int nmask = s.mask;
                int nhealth = s.health - GameConfig::HEALTH_PER_MOVE;
                
                int itidx = findItemIndex(npos);
                if (itidx != -1 && ((nmask >> itidx) & 1) == 0) {
                    nmask |= (1 << itidx);
                    nhealth += GameConfig::HEALTH_PER_ITEM;
                    if (nhealth > GameConfig::MAX_HEALTH) nhealth = GameConfig::MAX_HEALTH;
                }
                
                for (const auto& e : enemies) {
                    if (e.getPosition() == npos) {
                        nhealth -= GameConfig::DAMAGE_PER_ENEMY;
                    }
                }
                
                if (nhealth <= 0) continue;
                
                if (nhealth > best[nx][ny][nmask]) {
                    best[nx][ny][nmask] = nhealth;
                    queue.push_back({nx, ny, nmask, nhealth});
                }
            }
        }
        
        cout << "DP Suggestion: best remaining health to reach exit = " << result << "\n";
    }
    
    void saveGame(const string& filename) {
        ofstream ofs(filename);
        if (!ofs.is_open()) {
            cout << "Failed to save game\n";
            return;
        }
        
        ofs << player.getPosition().x << ' ' << player.getPosition().y << ' ' 
            << player.getHealth() << '\n';
        ofs << items.size() << '\n';
        for (const auto& item : items) {
            ofs << item.position.x << ' ' << item.position.y << ' ' 
                << (item.isCollected() ? 1 : 0) << '\n';
        }
        ofs << enemies.size() << '\n';
        for (const auto& enemy : enemies) {
            ofs << enemy.getPosition().x << ' ' << enemy.getPosition().y << '\n';
        }
        ofs.close();
        cout << "Saved to " << filename << "\n";
    }
    
    void loadGame(const string& filename) {
        ifstream ifs(filename);
        if (!ifs.is_open()) {
            cout << "No save file found\n";
            return;
        }
        
        int px, py, health;
        ifs >> px >> py >> health;
        player.setPosition(Position(px, py));
        player.setHealth(health);
        
        int numItems;
        ifs >> numItems;
        items.clear();
        for (int i = 0; i < numItems; i++) {
            int ix, iy, collected;
            ifs >> ix >> iy >> collected;
            Item item(Position(ix, iy));
            if (collected) item.collect();
            items.push_back(item);
        }
        
        int numEnemies;
        ifs >> numEnemies;
        enemies.clear();
        for (int i = 0; i < numEnemies; i++) {
            int ex, ey;
            ifs >> ex >> ey;
            enemies.push_back(Enemy(Position(ex, ey)));
        }
        
        refreshGridMarkers();
        cout << "Loaded from " << filename << "\n";
    }
    
    const Dungeon& getDungeon() const { return dungeon; }
    const Player& getPlayer() const { return player; }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    Game game;
    
    sf::RenderWindow window(sf::VideoMode(GameConfig::WINDOW_WIDTH, GameConfig::WINDOW_HEIGHT),
                           "Dungeon Engine (SFML)");
    window.setFramerateLimit(60);
    
    Renderer renderer(&window);
    
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }
            
            if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::Q) {
                    window.close();
                } else {
                    bool victory = game.processInput(event.key.code);
                    if (victory || game.isGameOver()) {
                        window.close();
                    }
                }
            }
        }
        
        game.update();
        
        if (game.isGameOver()) {
            window.close();
        }
        
        game.render(renderer);
    }
    
    return 0;
}
