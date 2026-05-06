#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <cmath>

struct Point {
    int x;
    int y;

    bool operator==(const Point& other) const {
        return x == other.x && y == other.y;
    }
};

struct StackNode {
    Point data;
    StackNode* next;
};

void push(StackNode*& top, Point val) {
    StackNode* newNode = new StackNode{ val, top };
    top = newNode;
}

bool pop(StackNode*& top, Point& outVal) {
    if (top == nullptr) {
        return false;
    }
    StackNode* temp = top;
    outVal = top->data;
    top = top->next;
    delete temp;
    return true;
}

bool isStackEmpty(const StackNode* top) {
    return top == nullptr;
}

void clearStack(StackNode*& top) {
    Point dummy;
    while (pop(top, dummy));
}

StackNode* reverseStack(StackNode* top) {
    StackNode* reversed = nullptr;
    const StackNode* current = top;
    while (current != nullptr) {
        push(reversed, current->data);
        current = current->next;
    }
    return reversed;
}

void printStack(const StackNode* top) {
    const StackNode* current = top;
    while (current != nullptr) {
        std::cout << "(" << current->data.x << ", " << current->data.y << ")";
        if (current->next != nullptr) std::cout << " -> ";
        current = current->next;
    }
    std::cout << std::endl;
}

struct TreeNode {
    int key;
    Point coord;
    bool isWall;
    TreeNode* left;
    TreeNode* right;
};

TreeNode* createTreeNode(Point coord, bool isWall, int cols) {
    int key = coord.x * cols + coord.y;
    return new TreeNode{ key, coord, isWall, nullptr, nullptr };
}

TreeNode* insertTreeNode(TreeNode* root, Point coord, bool isWall, int cols) {
    if (root == nullptr) {
        return createTreeNode(coord, isWall, cols);
    }
    int key = coord.x * cols + coord.y;
    if (key < root->key) {
        root->left = insertTreeNode(root->left, coord, isWall, cols);
    }
    else if (key > root->key) {
        root->right = insertTreeNode(root->right, coord, isWall, cols);
    }
    else {
        root->isWall = isWall;
    }
    return root;
}

TreeNode* findMinNode(TreeNode* node) {
    TreeNode* current = node;
    while (current && current->left != nullptr) {
        current = current->left;
    }
    return current;
}

TreeNode* deleteTreeNode(TreeNode* root, Point coord, int cols) {
    if (root == nullptr) return nullptr;

    int key = coord.x * cols + coord.y;
    if (key < root->key) {
        root->left = deleteTreeNode(root->left, coord, cols);
    }
    else if (key > root->key) {
        root->right = deleteTreeNode(root->right, coord, cols);
    }
    else {
        if (root->left == nullptr) {
            TreeNode* temp = root->right;
            delete root;
            return temp;
        }
        else if (root->right == nullptr) {
            TreeNode* temp = root->left;
            delete root;
            return temp;
        }
        TreeNode* temp = findMinNode(root->right);
        root->key = temp->key;
        root->coord = temp->coord;
        root->isWall = temp->isWall;
        root->right = deleteTreeNode(root->right, temp->coord, cols);
    }
    return root;
}

TreeNode* searchTreeNode(TreeNode* root, Point coord, int cols) {
    if (root == nullptr) return nullptr;
    int key = coord.x * cols + coord.y;
    if (root->key == key) return root;
    if (key < root->key) return searchTreeNode(root->left, coord, cols);
    return searchTreeNode(root->right, coord, cols);
}

void clearTree(TreeNode*& root) {
    if (root == nullptr) return;
    clearTree(root->left);
    clearTree(root->right);
    delete root;
    root = nullptr;
}

void storeNodes(TreeNode* root, TreeNode* nodes[], int& index) {
    if (root == nullptr) return;
    storeNodes(root->left, nodes, index);
    nodes[index++] = root;
    storeNodes(root->right, nodes, index);
}

TreeNode* buildBalancedTreeUtil(TreeNode* nodes[], int start, int end) {
    if (start > end) return nullptr;
    int mid = start + (end - start) / 2;
    TreeNode* root = nodes[mid];
    root->left = buildBalancedTreeUtil(nodes, start, mid - 1);
    root->right = buildBalancedTreeUtil(nodes, mid + 1, end);
    return root;
}

int countNodes(TreeNode* root) {
    if (root == nullptr) return 0;
    return 1 + countNodes(root->left) + countNodes(root->right);
}

TreeNode* balanceTree(TreeNode* root) {
    int n = countNodes(root);
    if (n == 0) return nullptr;

    TreeNode** nodes = new TreeNode * [n];
    int index = 0;
    storeNodes(root, nodes, index);

    TreeNode* balancedRoot = buildBalancedTreeUtil(nodes, 0, n - 1);
    delete[] nodes;
    return balancedRoot;
}

void printTreeInOrder(TreeNode* root) {
    if (root == nullptr) return;
    printTreeInOrder(root->left);
    std::cout << "Cell (" << root->coord.x << ", " << root->coord.y
        << ") - " << (root->isWall ? "Wall" : "Passable") << "\n";
    printTreeInOrder(root->right);
}

int getSafeInt(const std::string& prompt) {
    int value;
    std::string input;
    while (true) {
        std::cout << prompt;
        std::cin >> input;
        std::stringstream ss(input);
        if (ss >> value && ss.eof()) {
            return value;
        }
        std::cout << "Input error! Please enter a valid integer.\n";
    }
}

void saveTreeToFileHelper(TreeNode* root, std::ofstream& outFile) {
    if (root == nullptr) return;
    outFile << root->coord.x << " " << root->coord.y << " " << root->isWall << "\n";
    saveTreeToFileHelper(root->left, outFile);
    saveTreeToFileHelper(root->right, outFile);
}

void saveTreeToFile(TreeNode* root, int rows, int cols) {
    std::string filename;
    std::cout << "Enter the filename to save the maze (e.g., maze.txt): ";
    std::cin >> filename;

    std::ofstream outFile(filename);
    if (!outFile) {
        std::cout << "Error opening file for writing!\n";
        return;
    }

    outFile << rows << " " << cols << "\n";
    saveTreeToFileHelper(root, outFile);
    outFile.close();
    std::cout << "Data successfully saved to \"" << filename << "\".\n";
}

TreeNode* loadTreeFromFile(TreeNode* root, int& outRows, int& outCols) {
    std::string filename;
    std::cout << "Enter the filename to load the maze: ";
    std::cin >> filename;

    std::ifstream inFile(filename);
    if (!inFile) {
        std::cout << "Error reading file! File not found.\n";
        return root;
    }

    clearTree(root);

    if (!(inFile >> outRows >> outCols)) {
        std::cout << "Invalid file format.\n";
        return nullptr;
    }

    int x, y;
    bool isWall;
    while (inFile >> x >> y >> isWall) {
        root = insertTreeNode(root, { x, y }, isWall, outCols);
    }
    inFile.close();
    std::cout << "Data successfully loaded. Dimensions: " << outRows << "x" << outCols << ".\n";
    return root;
}

bool isCellPassable(TreeNode* root, Point p, int rows, int cols) {
    if (p.x < 0 || p.x >= rows || p.y < 0 || p.y >= cols) return false;
    TreeNode* node = searchTreeNode(root, p, cols);
    if (node == nullptr) return false;
    return !node->isWall;
}

bool isAlreadyVisited(StackNode* top, Point p) {
    StackNode* curr = top;
    while (curr != nullptr) {
        if (curr->data == p) return true;
        curr = curr->next;
    }
    return false;
}

bool solveMazeBacktracking(TreeNode* root, Point current, Point exitPt, int rows, int cols, StackNode*& path) {
    push(path, current);

    if (current == exitPt) {
        return true;
    }

    int dx[] = { 1, -1, 0, 0 };
    int dy[] = { 0, 0, 1, -1 };

    for (int i = 0; i < 4; ++i) {
        Point nextCell = { current.x + dx[i], current.y + dy[i] };

        if (isCellPassable(root, nextCell, rows, cols) && !isAlreadyVisited(path, nextCell)) {
            if (solveMazeBacktracking(root, nextCell, exitPt, rows, cols, path)) {
                return true;
            }
        }
    }

    Point dummy;
    pop(path, dummy);
    return false;
}

void findPathInMaze(TreeNode* root, int rows, int cols) {
    if (root == nullptr) {
        std::cout << "The maze is empty. Please build or load a maze first!\n";
        return;
    }

    std::cout << "\n--- Pathfinding Points Configuration ---\n";
    int startX = getSafeInt("Enter Entrance X (0.." + std::to_string(rows - 1) + "): ");
    int startY = getSafeInt("Enter Entrance Y (0.." + std::to_string(cols - 1) + "): ");
    int exitX = getSafeInt("Enter Exit X (0.." + std::to_string(rows - 1) + "): ");
    int exitY = getSafeInt("Enter Exit Y (0.." + std::to_string(cols - 1) + "): ");

    Point startPt = { startX, startY };
    Point exitPt = { exitX, exitY };

    if (!isCellPassable(root, startPt, rows, cols)) {
        std::cout << "Error! Entrance is blocked by a wall or is out of bounds.\n";
        return;
    }
    if (!isCellPassable(root, exitPt, rows, cols)) {
        std::cout << "Error! Exit is blocked by a wall or is out of bounds.\n";
        return;
    }

    StackNode* pathStack = nullptr;
    std::cout << "\nSearching for path...\n";

    if (solveMazeBacktracking(root, startPt, exitPt, rows, cols, pathStack)) {
        std::cout << "\nSuccess! Path found!\n";
        std::cout << "Path from entrance to exit:\n";

        StackNode* orderedPath = reverseStack(pathStack);
        printStack(orderedPath);

        clearStack(orderedPath);
    }
    else {
        std::cout << "No path exists between the specified points.\n";
    }

    clearStack(pathStack);
}

int main() {
    TreeNode* mazeTree = nullptr;
    int rows = 0;
    int cols = 0;

    while (true) {
        std::cout << "\n=============================================\n";
        std::cout << "                 MAIN MENU\n";
        std::cout << "=============================================\n";
        std::cout << "Current maze size in memory: " << rows << "x" << cols << "\n";
        std::cout << "1. Initialize an empty maze (specify dimensions)\n";
        std::cout << "2. Add / update a cell state in the tree\n";
        std::cout << "3. Delete a cell from the tree\n";
        std::cout << "4. View saved cells list (In-order traversal)\n";
        std::cout << "5. Balance the binary search tree\n";
        std::cout << "6. Save maze to file\n";
        std::cout << "7. Load maze from file\n";
        std::cout << "8. FIND PATH IN MAZE (Stack + Backtracking)\n";
        std::cout << "0. Exit program\n";
        std::cout << "---------------------------------------------\n";

        int choice = getSafeInt("Your choice: ");

        switch (choice) {
        case 1: {
            clearTree(mazeTree);
            rows = getSafeInt("Enter number of rows: ");
            cols = getSafeInt("Enter number of columns: ");
            for (int i = 0; i < rows; ++i) {
                for (int j = 0; j < cols; ++j) {
                    mazeTree = insertTreeNode(mazeTree, { i, j }, false, cols);
                }
            }
            std::cout << "Maze initialized. All cells set as passable.\n";
            break;
        }
        case 2: {
            if (rows == 0 || cols == 0) {
                std::cout << "Please initialize or load a maze first!\n";
                break;
            }
            int x = getSafeInt("Enter X (0.." + std::to_string(rows - 1) + "): ");
            int y = getSafeInt("Enter Y (0.." + std::to_string(cols - 1) + "): ");
            if (x < 0 || x >= rows || y < 0 || y >= cols) {
                std::cout << "Coordinates are out of bounds!\n";
                break;
            }
            int wallChoice = getSafeInt("Choose state (1 - Wall, 0 - Passable): ");
            mazeTree = insertTreeNode(mazeTree, { x, y }, (wallChoice == 1), cols);
            std::cout << "Cell updated.\n";
            break;
        }
        case 3: {
            if (rows == 0 || cols == 0) {
                std::cout << "The tree is empty.\n";
                break;
            }
            int x = getSafeInt("Enter X of the cell to delete: ");
            int y = getSafeInt("Enter Y of the cell to delete: ");
            mazeTree = deleteTreeNode(mazeTree, { x, y }, cols);
            std::cout << "Deletion operation completed.\n";
            break;
        }
        case 4: {
            if (mazeTree == nullptr) {
                std::cout << "The tree is empty.\n";
            }
            else {
                std::cout << "\n--- Saved Tree Elements (In-order) ---\n";
                printTreeInOrder(mazeTree);
            }
            break;
        }
        case 5: {
            if (mazeTree == nullptr) {
                std::cout << "Tree is empty, nothing to balance.\n";
            }
            else {
                mazeTree = balanceTree(mazeTree);
                std::cout << "Tree successfully balanced.\n";
            }
            break;
        }
        case 6: {
            if (mazeTree == nullptr) {
                std::cout << "Tree is empty. No data to save.\n";
            }
            else {
                saveTreeToFile(mazeTree, rows, cols);
            }
            break;
        }
        case 7: {
            mazeTree = loadTreeFromFile(mazeTree, rows, cols);
            break;
        }
        case 8: {
            findPathInMaze(mazeTree, rows, cols);
            break;
        }
        case 0: {
            clearTree(mazeTree);
            std::cout << "Program finished. Goodbye!\n";
            return 0;
        }
        default:
            std::cout << "Invalid menu option! Please try again.\n";
        }
    }
}