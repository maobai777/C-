#include <stdio.h>
#include <stdlib.h>

// --- 1. 定义与基础设置 ---

// 定义颜色枚举
typedef enum { BLACK, RED } Color;

// 定义红黑树节点结构体
typedef struct Node {
    int data;               // 数据域
    Color color;            // 颜色域
    struct Node *parent;    // 父节点指针
    struct Node *left;      // 左孩子指针
    struct Node *right;     // 右孩子指针
} Node;

// 全局变量：根节点和哨兵节点(NIL)
// 使用哨兵节点 NIL 代替 NULL，可以简化边界条件的判断，NIL 始终为黑色
Node *root, *NIL;

// ANSI 颜色转义码，用于终端着色
#define RED_TEXT "\033[1;31m" // 亮红色
#define RESET_TEXT "\033[0m"  // 重置颜色

// --- 2. 辅助函数 ---

// 创建新节点
Node* createNode(int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->color = RED; // 新插入节点默认为红色
    newNode->left = NIL;
    newNode->right = NIL;
    newNode->parent = NIL;
    return newNode;
}

// 初始化树（设置哨兵节点）
void initTree() {
    NIL = (Node*)malloc(sizeof(Node));
    NIL->color = BLACK;
    NIL->left = NIL->right = NIL;
    root = NIL;
}

// --- 3. 红黑树核心操作：旋转 ---

// 左旋
void leftRotate(Node *x) {
    Node *y = x->right;
    x->right = y->left;
    if (y->left != NIL) {
        y->left->parent = x;
    }
    y->parent = x->parent;
    if (x->parent == NIL) {
        root = y;
    } else if (x == x->parent->left) {
        x->parent->left = y;
    } else {
        x->parent->right = y;
    }
    y->left = x;
    x->parent = y;
}

// 右旋
void rightRotate(Node *y) {
    Node *x = y->left;
    y->left = x->right;
    if (x->right != NIL) {
        x->right->parent = y;
    }
    x->parent = y->parent;
    if (y->parent == NIL) {
        root = x;
    } else if (y == y->parent->left) {
        y->parent->left = x;
    } else {
        y->parent->right = x;
    }
    x->right = y;
    y->parent = x;
}

// --- 4. 红黑树核心操作：插入修复 ---
// 这是红黑树最复杂的部分，用于在插入后恢复平衡和颜色属性
void insertFixup(Node *k) {
    Node *u; // uncle (叔叔节点)
    while (k->parent->color == RED) {
        // 父节点是祖父节点的左孩子
        if (k->parent == k->parent->parent->left) {
            u = k->parent->parent->right; // 叔叔是右孩子
            // Case 1: 叔叔是红色 -> 变色
            if (u->color == RED) {
                k->parent->color = BLACK;
                u->color = BLACK;
                k->parent->parent->color = RED;
                k = k->parent->parent; // 继续向上检查
            } 
            // Case 2 & 3: 叔叔是黑色
            else {
                // Case 2: 当前节点是右孩子 -> 左旋变成 Case 3
                if (k == k->parent->right) {
                    k = k->parent;
                    leftRotate(k);
                }
                // Case 3: 当前节点是左孩子 -> 变色并右旋
                k->parent->color = BLACK;
                k->parent->parent->color = RED;
                rightRotate(k->parent->parent);
            }
        } 
        // 对称情况：父节点是祖父节点的右孩子
        else {
            u = k->parent->parent->left; // 叔叔是左孩子
            // Case 1: 叔叔是红色
            if (u->color == RED) {
                k->parent->color = BLACK;
                u->color = BLACK;
                k->parent->parent->color = RED;
                k = k->parent->parent;
            } 
            // Case 2 & 3: 叔叔是黑色
            else {
                // Case 2: 当前节点是左孩子 -> 右旋
                if (k == k->parent->left) {
                    k = k->parent;
                    rightRotate(k);
                }
                // Case 3: 当前节点是右孩子 -> 变色并左旋
                k->parent->color = BLACK;
                k->parent->parent->color = RED;
                leftRotate(k->parent->parent);
            }
        }
        if (k == root) break;
    }
    root->color = BLACK; // 根节点永远保持黑色
}

// 插入操作
void insert(int data) {
    Node *newNode = createNode(data);
    Node *y = NIL; // y 将成为新节点的父节点
    Node *x = root;

    // 标准 BST 插入寻找位置
    while (x != NIL) {
        y = x;
        if (newNode->data < x->data) {
            x = x->left;
        } else {
            x = x->right;
        }
    }

    newNode->parent = y;
    if (y == NIL) {
        root = newNode;
    } else if (newNode->data < y->data) {
        y->left = newNode;
    } else {
        y->right = newNode;
    }

    // 如果新节点不是根，则需要修复红黑性质
    if (newNode->parent != NIL) {
        insertFixup(newNode);
    }
}

// --- 5. 可视化打印函数 (核心部分) ---

// 递归辅助函数，用于横向打印树
// space 参数用于控制缩进层级
void printTreeHelper(Node *curr, int space) {
    if (curr == NIL) return;

    // 增加缩进距离
    int COUNT = 8; 
    space += COUNT;

    // 1. 先递归打印右子树 (这会显示在最上方)
    printTreeHelper(curr->right, space);

    // 2. 打印当前节点
    printf("\n");
    // 打印缩进空格
    for (int i = COUNT; i < space; i++) printf(" ");

    // 根据颜色打印节点数据
    if (curr->color == RED) {
        // 使用 ANSI 转义码打印红色文本，并在旁边标注 (R)
        printf(RED_TEXT "%d(R)" RESET_TEXT "\n", curr->data);
    } else {
        // 黑色节点正常打印，标注 (B)
        printf("%d(B)\n", curr->data);
    }

    // 3. 再递归打印左子树 (这会显示在最下方)
    printTreeHelper(curr->left, space);
}

// 对外提供的打印接口
void printTree(Node* curr) {
    printf("\n--- Red-Black Tree Visualization ---\n");
    printf("(Sideways view: Top is right subtree, Bottom is left subtree)\n");
    printTreeHelper(curr, 0);
    printf("------------------------------------\n");
}

// --- 6. 主函数进行演示 ---
int main() {
    initTree();

    // 插入一系列数据来构建一个复杂的红黑树
    // 这些数据顺序是为了触发各种旋转和变色情况
    int data[] = {10, 20, 30, 15, 25, 5, 1, 50, 40, 60};
    int n = sizeof(data) / sizeof(data[0]);

    printf("Inserting elements: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", data[i]);
        insert(data[i]);
    }
    printf("\n\nFinal Tree Structure:");

    // 调用可视化函数
    printTree(root);

    // (在实际应用中，这里应该有释放内存的代码，为简化演示省略)

    return 0;
}