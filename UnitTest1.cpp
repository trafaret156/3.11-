#include "pch.h"
#include "CppUnitTest.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

struct Point {
    int x;
    int y;
    bool operator==(const Point& other) const {
        return x == other.x && y == other.y;
    }
};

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

TreeNode* searchTreeNode(TreeNode* root, Point coord, int cols) {
    if (root == nullptr) return nullptr;
    int key = coord.x * cols + coord.y;
    if (root->key == key) return root;
    if (key < root->key) return searchTreeNode(root->left, coord, cols);
    return searchTreeNode(root->right, coord, cols);
}

bool isCellPassable(TreeNode* root, Point p, int rows, int cols) {
    if (p.x < 0 || p.x >= rows || p.y < 0 || p.y >= cols) return false;
    TreeNode* node = searchTreeNode(root, p, cols);
    if (node == nullptr) return false;
    return !node->isWall;
}

void clearTree(TreeNode*& root) {
    if (root == nullptr) return;
    clearTree(root->left);
    clearTree(root->right);
    delete root;
    root = nullptr;
}


namespace UnitTest1
{
    TEST_CLASS(UnitTestMaze)
    {
    public:

        TEST_METHOD(TestIsCellPassable)
        {
            TreeNode* root = nullptr;
            int rows = 3;
            int cols = 3;

            root = insertTreeNode(root, { 0, 0 }, false, cols);
            root = insertTreeNode(root, { 1, 1 }, true, cols);

            Assert::IsTrue(isCellPassable(root, { 0, 0 }, rows, cols));

            Assert::IsFalse(isCellPassable(root, { 1, 1 }, rows, cols));

            Assert::IsFalse(isCellPassable(root, { 2, 2 }, rows, cols));

            Assert::IsFalse(isCellPassable(root, { -1, 0 }, rows, cols));
            Assert::IsFalse(isCellPassable(root, { 3, 0 }, rows, cols));

            clearTree(root);
        }
    };
}