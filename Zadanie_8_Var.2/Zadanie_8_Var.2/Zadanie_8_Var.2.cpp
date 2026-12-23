#include <iostream>
#include <cstdlib>
#include <ctime>
#include <vector>
#include <queue>
#include <algorithm>
#include <climits>
#include <string>

using namespace std;

// ==================== 1. БИНАРНОЕ ДЕРЕВО ПОИСКА (BST) ====================
struct BSTNode {
    int data;
    BSTNode* left, * right;
    // Конструктор узла BST : инициализирует значение и обнуляет указатели на потомков
    BSTNode(int val) : data(val), left(nullptr), right(nullptr) {}
};

class BST {
private:
    BSTNode* root;

    // Вставка (дубликаты идут вправо, чтобы работали задачи 6-9)
    BSTNode* insertRec(BSTNode* node, int val) {
        if (!node) {
            return new BSTNode(val);
        }
        if (val < node->data) {
            node->left = insertRec(node->left, val);
        }
        else {
            node->right = insertRec(node->right, val);
        }
        return node;
    }

    BSTNode* cloneRec(BSTNode* node) {
        if (!node) {
            return nullptr;
        }
        BSTNode* copy = new BSTNode(node->data);
        copy->left = cloneRec(node->left);
        copy->right = cloneRec(node->right);
        return copy;
    }

    // 2. Сумма элементов
    int sumRec(BSTNode* node) {
        if (!node) {
            return 0;
        }
        return node->data + sumRec(node->left) + sumRec(node->right);
    }

    // 3. Произведение элементов, кратных 3
    long long prodMod3Rec(BSTNode* node) {
        if (!node) {
            return 1;
        }
        long long res = prodMod3Rec(node->left) * prodMod3Rec(node->right);
        if (node->data % 3 == 0 && node->data != 0) {
            res *= node->data;
        }
        return res;
    }

    // 4. Подсчет узлов в поддереве и вывод при неравенстве
    int checkSubtreeCountsRec(BSTNode* node) {
        if (!node) {
            return 0;
        }
        int leftCnt = checkSubtreeCountsRec(node->left);
        int rightCnt = checkSubtreeCountsRec(node->right);
        if (leftCnt != rightCnt) {
            cout << node->data << " (L:" << leftCnt << ", R:" << rightCnt << ") ";
        }
        return 1 + leftCnt + rightCnt;
    }

    // 5. Высота поддеревьев и вывод при неравенстве
    int checkHeightsRec(BSTNode* node) {
        if (!node) {
            return 0;
        }
        int leftH = checkHeightsRec(node->left);
        int rightH = checkHeightsRec(node->right);
        if (leftH != rightH) {
            cout << node->data << " (hL:" << leftH << ", hR:" << rightH << ") ";
        }
        return 1 + max(leftH, rightH);
    }

    // 6. Число вхождений X
    int countXRec(BSTNode* node, int x) {
        if (!node) {
            return 0;
        }
        return ((node->data == x) ? 1 : 0) + countXRec(node->left, x) + countXRec(node->right, x);
    }

    // 7. Максимальный элемент и число повторений
    void findMaxAndCount(BSTNode* node, int& maxVal, int& count) {
        if (!node) {
            return;
        }
        if (node->data > maxVal) {
            maxVal = node->data;
            count = 1;
        }
        else if (node->data == maxVal) {
            count++;
        }
        findMaxAndCount(node->left, maxVal, count);
        findMaxAndCount(node->right, maxVal, count);
    }

    // 10. Проверка структурной симметричности
    bool isMirror(BSTNode* t1, BSTNode* t2) {
        if (!t1 && !t2) {
            return true;
        }
        if (!t1 || !t2) {
            return false;
        }
        return isMirror(t1->left, t2->right) && isMirror(t1->right, t2->left);
    }

    // 11. Проверка, является ли дерево деревом поиска
    bool isBSTRec(BSTNode* node, long long minVal, long long maxVal) {
        if (!node) {
            return true;
        }
        if (node->data < minVal || node->data > maxVal) {
            return false;
        }
        return isBSTRec(node->left, minVal, (long long)node->data - 1) && isBSTRec(node->right, node->data, maxVal);
    }

    // 12. Листья в порядке возрастания
    void getLeavesRec(BSTNode* node, vector<int>& leaves) {
        if (!node) {
            return;
        }
        getLeavesRec(node->left, leaves);
        if (!node->left && !node->right) {
            leaves.push_back(node->data);
        }
        getLeavesRec(node->right, leaves);
    }

    // 13. Построение идеально сбалансированного дерева из отсортированного массива
    BSTNode* buildBalancedRec(const vector<int>& vals, int l, int r) {
        if (l > r) {
            return nullptr;
        }
        int mid = l + (r - l) / 2;
        BSTNode* node = new BSTNode(vals[mid]);
        node->left = buildBalancedRec(vals, l, mid - 1);
        node->right = buildBalancedRec(vals, mid + 1, r);
        return node;
    }

    // 14. Поиск минимального веса пути от корня до листа и печать путей
    void findMinPathWeight(BSTNode* node, int currSum, int& minSum) {
        if (!node) {
            return;
        }
        currSum += node->data;
        if (!node->left && !node->right) {
            minSum = min(minSum, currSum);
            return;
        }
        findMinPathWeight(node->left, currSum, minSum);
        findMinPathWeight(node->right, currSum, minSum);
    }

    void printPathsWithSum(BSTNode* node, int currSum, int targetSum, vector<int>& path) { // Находит и выводит на экран все пути от корня дерева до листьев, суммарный вес элементов которых равен заданному значению
        if (!node) {
            return;
        }
        currSum += node->data;
        path.push_back(node->data);
        if (!node->left && !node->right) {
            if (currSum == targetSum) {
                for (size_t i = 0; i < path.size(); i++) {
                    cout << path[i] << (i + 1 < path.size() ? " -> " : "");
                }
                cout << " (вес: " << targetSum << ")\n";
            }
        }
        else {
            printPathsWithSum(node->left, currSum, targetSum, path);
            printPathsWithSum(node->right, currSum, targetSum, path);
        }
        path.pop_back();
    }

    // 19. Минимальный и максимальный путь (в ребрах) между листьями
    int minLeafDistRec(BSTNode* node, int& minDist) {
        if (!node) {
            return -1;
        }
        if (!node->left && !node->right) {
            return 0;
        }

        int leftD = minLeafDistRec(node->left, minDist);
        int rightD = minLeafDistRec(node->right, minDist);

        if (leftD != -1 && rightD != -1) {
            minDist = min(minDist, leftD + rightD + 2);
            return min(leftD, rightD) + 1;
        }
        return (leftD != -1 ? leftD : rightD) + 1;
    }

    int maxLeafDistRec(BSTNode* node, int& maxDist) { // Находит максимальное расстояние (длину пути в рёбрах) между двумя любыми листьями бинарного дерева
        if (!node) {
            return -1;
        }
        if (!node->left && !node->right) {
            return 0;
        }

        int leftD = maxLeafDistRec(node->left, maxDist);
        int rightD = maxLeafDistRec(node->right, maxDist);

        if (leftD != -1 && rightD != -1) {
            maxDist = max(maxDist, leftD + rightD + 2);
        }
        return max(leftD, rightD) + 1;
    }

    // 20. Преобразование в строго бинарное дерево (удаление узлов с 1 потомком)
    BSTNode* makeStrictlyBinaryRec(BSTNode* node, int& deletedCount) {
        if (!node) {
            return nullptr;
        }
        node->left = makeStrictlyBinaryRec(node->left, deletedCount);
        node->right = makeStrictlyBinaryRec(node->right, deletedCount);

        if ((node->left && !node->right) || (!node->left && node->right)) {
            BSTNode* child = node->left ? node->left : node->right;
            delete node;
            deletedCount++;
            return child;
        }
        return node;
    }

    // 21. Обходы дерева
    void inorder(BSTNode* node) {
        if (!node) {
            return;
        }
        inorder(node->left);
        cout << node->data << " ";
        inorder(node->right);
    }
    void preorder(BSTNode* node) {
        if (!node) {
            return;
        }
        cout << node->data << " ";
        preorder(node->left);
        preorder(node->right);
    }
    void postorder(BSTNode* node) {
        if (!node) {
            return;
        }
        postorder(node->left);
        postorder(node->right);
        cout << node->data << " ";
    }

    void displayRec(BSTNode* node, int space) {
        if (!node) {
            return;
        }
        space += 8;
        displayRec(node->right, space);
        cout << endl;
        for (int i = 8; i < space; i++) {
            cout << " ";
        }
        cout << node->data << "\n";
        displayRec(node->left, space);
    }

    void collectAll(BSTNode* node, vector<int>& vals) {
        if (!node) {
            return;
        }
        collectAll(node->left, vals);
        vals.push_back(node->data);
        collectAll(node->right, vals);
    }

public:
    BST() : root(nullptr) {}
    void insert(int val) {
        root = insertRec(root, val); 
    }
    int getSum() { 
        return sumRec(root); 
    }
    long long getProdMod3() { 
        return prodMod3Rec(root); 
    }
    int countX(int x) { 
        return countXRec(root, x); 
    }

    void printUnequalSubtreeCounts() {
        cout << "4. Вершины (потомков слева != справа): ";
        checkSubtreeCountsRec(root);
        cout << endl;
    }

    void printUnequalHeights() {
        cout << "5. Вершины (высота слева != справа): ";
        checkHeightsRec(root);
        cout << endl;
    }

    void getMaxAndCount(int& maxVal, int& count) {
        maxVal = INT_MIN; count = 0;
        findMaxAndCount(root, maxVal, count);
    }

    // 8 и 9. Повторяющиеся элементы
    void analyzeDuplicates() {
        vector<int> vals;
        collectAll(root, vals);
        int maxFreq = 1, currFreq = 1;
        for (size_t i = 1; i < vals.size(); i++) {
            if (vals[i] == vals[i - 1]) {
                currFreq++;
                maxFreq = max(maxFreq, currFreq);
            }
            else {
                currFreq = 1;
            }
        }
        cout << "8. Есть ли хотя бы два одинаковых элемента: " << (maxFreq >= 2 ? "Да" : "Нет") << endl;
        cout << "9. Максимальное количество одинаковых элементов: " << (vals.empty() ? 0 : maxFreq) << endl;
    }

    bool isSymmetric() {
        if (!root) {
            return true;
        }
        return isMirror(root->left, root->right);
    }

    bool isBST() {
        return isBSTRec(root, LLONG_MIN, LLONG_MAX);
    }

    vector<int> getLeaves() {
        vector<int> leaves;
        getLeavesRec(root, leaves);
        return leaves;
    }

    // 13. Два идеально сбалансированных дерева
    void buildNegAndNonNegTrees(BST& negTree, BST& nonNegTree) {
        vector<int> vals, negs, nonNegs;
        collectAll(root, vals);
        for (int v : vals) {
            if (v < 0) {
                negs.push_back(v);
            }
            else {
                nonNegs.push_back(v);
            }
        }
        negTree.root = buildBalancedRec(negs, 0, (int)negs.size() - 1);
        nonNegTree.root = buildBalancedRec(nonNegs, 0, (int)nonNegs.size() - 1);
    }

    // 14. Минимальные пути от корня к листьям
    void printMinWeightPaths() {
        cout << "14. Пути от корня к листьям с минимальной суммой:\n";
        if (!root) {
            return;
        }
        int minSum = INT_MAX;
        findMinPathWeight(root, 0, minSum);
        vector<int> path;
        printPathsWithSum(root, 0, minSum, path);
    }

    // 15, 16, 17, 18. Анализ по уровням (BFS)
    void analyzeLevels() {
        if (!root) {
            return;
        }
        queue<BSTNode*> q;
        q.push(root);
        int level = 0;
        int lastPositiveLevel = -1;
        long long oddLevelsSum = 0;

        cout << "16-17. Статистика по уровням:\n";
        while (!q.empty()) {
            int sz = q.size();
            int levelMax = INT_MIN;
            int internalNodes = 0, leafNodes = 0;

            for (int i = 0; i < sz; i++) {
                BSTNode* curr = q.front();
                q.pop();

                if (curr->data > 0) {
                    lastPositiveLevel = level;
                }
                levelMax = max(levelMax, curr->data);
                if (level % 2 != 0) {
                    oddLevelsSum += curr->data;
                }

                if (!curr->left && !curr->right) {
                    leafNodes++;
                }
                else {
                    internalNodes++;
                }

                if (curr->left) {
                    q.push(curr->left);
                }

                if (curr->right) {
                    q.push(curr->right);
                }
            }
            cout << "   Уровень " << level << ": макс = " << levelMax
                << ", внутренних = " << internalNodes
                << ", листьев = " << leafNodes << endl;
            level++;
        }
        cout << "15. Последний уровень с положительными элементами: "
            << (lastPositiveLevel != -1 ? to_string(lastPositiveLevel) : "нет") << endl;
        cout << "18. Сумма элементов всех нечетных уровней: " << oddLevelsSum << endl;
    }

    // 19. Мин и макс пути между листьями
    void printLeafDistances() {
        int minDist = INT_MAX, maxDist = -1;
        minLeafDistRec(root, minDist);
        maxLeafDistRec(root, maxDist);
        cout << "19. Пути между листьями (в ребрах): ";
        if (maxDist == -1) {
            cout << "меньше двух листьев\n";
        }
        else {
            cout << "мин = " << minDist << ", макс = " << maxDist << endl;
        }
    }

    // 20. Строго бинарное дерево на копии
    BST createStrictlyBinaryCopy(int& deletedCount) {
        BST copy;
        copy.root = cloneRec(root);
        deletedCount = 0;
        copy.root = makeStrictlyBinaryRec(copy.root, deletedCount);
        return copy;
    }

    void printTraversals() {
        cout << "21а. Инфиксный обход: "; inorder(root); cout << endl;
        cout << "21б. Постфиксный обход: "; postorder(root); cout << endl;
        cout << "21в. Префиксный обход: "; preorder(root); cout << endl;
    }

    void display(const string& title = "Графическое представление BST") {
        cout << "\n--- " << title << " ---\n";
        if (!root) {
            cout << "(пусто)\n";
        }
        else {
            displayRec(root, 0);
        }
        cout << "--------------------------------------\n";
    }
};

// ==================== 2. B+ ДЕРЕВО (порядок m = 6) ====================
const int M = 6;
const int MAX_KEYS = M - 1;
const int MAX_CHILDREN = M;

struct BPlusNode {
    bool is_leaf;
    int keys[MAX_KEYS];
    int keyCount;
    BPlusNode* children[MAX_CHILDREN];
    int childCount;
    BPlusNode* next;

    BPlusNode(bool leaf) : is_leaf(leaf), keyCount(0), childCount(0), next(nullptr) {
        for (int i = 0; i < MAX_KEYS; i++) {
            keys[i] = 0;
        }
        for (int i = 0; i < MAX_CHILDREN; i++) {
            children[i] = nullptr;
        }
    }
};

class BPlusTree {
private:
    BPlusNode* root;

    void insertKey(BPlusNode* node, int key) {
        int pos = 0;
        while (pos < node->keyCount && node->keys[pos] < key) {
            pos++;
        }
        for (int i = node->keyCount; i > pos; i--) {
            node->keys[i] = node->keys[i - 1];
        }
        node->keys[pos] = key;
        node->keyCount++;
    }

    void insertChild(BPlusNode* node, int pos, BPlusNode* child) {
        for (int i = node->childCount; i > pos; i--) {
            node->children[i] = node->children[i - 1];
        }
        node->children[pos] = child;
        node->childCount++;
    }

    int splitNode(BPlusNode* node, BPlusNode*& rightNode) {
        rightNode = new BPlusNode(node->is_leaf);
        int mid = node->keyCount / 2;
        int promoteKey = node->keys[mid];

        if (node->is_leaf) {
            rightNode->keyCount = node->keyCount - mid;
            for (int i = 0; i < rightNode->keyCount; i++) {
                rightNode->keys[i] = node->keys[mid + i];
            }
            node->keyCount = mid;
            rightNode->next = node->next;
            node->next = rightNode;
        }
        else {
            rightNode->keyCount = node->keyCount - mid - 1;
            for (int i = 0; i < rightNode->keyCount; i++) {
                rightNode->keys[i] = node->keys[mid + 1 + i];
            }
            node->keyCount = mid;

            rightNode->childCount = node->childCount - mid - 1;
            for (int i = 0; i < rightNode->childCount; i++) {
                rightNode->children[i] = node->children[mid + 1 + i];
            }
            node->childCount = mid + 1;
        }
        return promoteKey;
    }

    void insertRec(BPlusNode* node, int key) {
        if (node->is_leaf) {
            insertKey(node, key);
            return;
        }
        int i = 0;
        while (i < node->keyCount && key >= node->keys[i]) {
            i++;
        }
        BPlusNode* child = node->children[i];

        if (child->keyCount == MAX_KEYS) {
            BPlusNode* rightNode = nullptr;
            int promoteKey = splitNode(child, rightNode);
            insertKey(node, promoteKey);
            insertChild(node, i + 1, rightNode);
            if (key >= promoteKey) child = rightNode;
        }
        insertRec(child, key);
    }

public:
    BPlusTree() : root(nullptr) {}

    void insert(int key) {
        if (!root) {
            root = new BPlusNode(true);
            root->keys[0] = key;
            root->keyCount = 1;
            return;
        }
        if (root->keyCount == MAX_KEYS) {
            BPlusNode* rightNode = nullptr;
            int promoteKey = splitNode(root, rightNode);
            BPlusNode* newRoot = new BPlusNode(false);
            newRoot->keys[0] = promoteKey;
            newRoot->keyCount = 1;
            newRoot->children[0] = root;
            newRoot->children[1] = rightNode;
            newRoot->childCount = 2;
            root = newRoot;
        }
        insertRec(root, key);
    }

    // Извлечение всех ключей из связного списка листьев для передачи в КЧ-дерево
    vector<int> getAllKeysFromLeaves() {
        vector<int> result;
        if (!root) {
            return result;
        }
        BPlusNode* curr = root;
        while (curr && !curr->is_leaf) {
            curr = curr->children[0];
        }
        while (curr) {
            for (int k = 0; k < curr->keyCount; k++) {
                result.push_back(curr->keys[k]);
            }
            curr = curr->next;
        }
        return result;
    }

    void display() {
        if (!root) return;
        cout << "\n--- 22. Структура B+ дерева (m=6) ---\n";
        queue<BPlusNode*> q;
        q.push(root);
        int level = 0;
        while (!q.empty()) {
            int sz = q.size();
            cout << "Уровень " << level << ": ";
            for (int i = 0; i < sz; i++) {
                BPlusNode* node = q.front();
                q.pop();
                cout << "[";
                for (int j = 0; j < node->keyCount; j++) {
                    cout << node->keys[j] << (j + 1 < node->keyCount ? "," : "");
                }
                cout << "] ";
                if (!node->is_leaf) {
                    for (int c = 0; c < node->childCount; c++) {
                        if (node->children[c]) {
                            q.push(node->children[c]);
                        }
                    }
                }
            }
            cout << endl;
            level++;
        }

        cout << "Связный список листьев: ";
        vector<int> leaves = getAllKeysFromLeaves();
        for (int val : leaves) {
            cout << val << " ";
        }

        cout << "\n-------------------------------------\n";
    }
};

// ==================== 3. КРАСНО-ЧЁРНОЕ ДЕРЕВО (Пункт 23) ====================
enum Color { RED, BLACK }; // перечисление (тип данных) для хранения цвета узла в красно-чёрном дереве

struct RBNode {
    int data;
    Color color;
    RBNode* left, * right, * parent;
    RBNode(int val) : data(val), color(RED), left(nullptr), right(nullptr), parent(nullptr) {}
};

class RBTree {
private:
    RBNode* root;

    void rotateLeft(RBNode*& ptr) { // левый поворот вокруг узла
        RBNode* rightChild = ptr->right;
        ptr->right = rightChild->left;
        if (ptr->right) {
            ptr->right->parent = ptr;
        }
        rightChild->parent = ptr->parent;
        if (!ptr->parent) {
            root = rightChild;
        }
        else if (ptr == ptr->parent->left) {
            ptr->parent->left = rightChild;
        }
        else {
            ptr->parent->right = rightChild;
        }
        rightChild->left = ptr;
        ptr->parent = rightChild;
    }

    void rotateRight(RBNode*& ptr) { // правый поворот вокруг узла
        RBNode* leftChild = ptr->left;
        ptr->left = leftChild->right;
        if (ptr->left) {
            ptr->left->parent = ptr;
        }
        leftChild->parent = ptr->parent;
        if (!ptr->parent) {
            root = leftChild;
        }
        else if (ptr == ptr->parent->left) {
            ptr->parent->left = leftChild;
        }

        else {
            ptr->parent->right = leftChild;
        }
        leftChild->right = ptr;
        ptr->parent = leftChild;
    }

    void fixViolation(RBNode*& ptr) { // восстанавливает свойства красно-чёрного дерева
        RBNode* parentPtr = nullptr;
        RBNode* grandParentPtr = nullptr;

        while ((ptr != root) && (ptr->color != BLACK) && (ptr->parent->color == RED)) {
            parentPtr = ptr->parent;
            grandParentPtr = ptr->parent->parent;

            if (parentPtr == grandParentPtr->left) {
                RBNode* unclePtr = grandParentPtr->right;
                if (unclePtr && unclePtr->color == RED) {
                    grandParentPtr->color = RED;
                    parentPtr->color = BLACK;
                    unclePtr->color = BLACK;
                    ptr = grandParentPtr;
                }
                else {
                    if (ptr == parentPtr->right) {
                        rotateLeft(parentPtr);
                        ptr = parentPtr;
                        parentPtr = ptr->parent;
                    }
                    rotateRight(grandParentPtr);
                    swap(parentPtr->color, grandParentPtr->color);
                    ptr = parentPtr;
                }
            }
            else {
                RBNode* unclePtr = grandParentPtr->left;
                if (unclePtr && unclePtr->color == RED) {
                    grandParentPtr->color = RED;
                    parentPtr->color = BLACK;
                    unclePtr->color = BLACK;
                    ptr = grandParentPtr;
                }
                else {
                    if (ptr == parentPtr->left) {
                        rotateRight(parentPtr);
                        ptr = parentPtr;
                        parentPtr = ptr->parent;
                    }
                    rotateLeft(grandParentPtr);
                    swap(parentPtr->color, grandParentPtr->color);
                    ptr = parentPtr;
                }
            }
        }
        root->color = BLACK;
    }

    void displayRec(RBNode* node, int space) {
        if (!node) {
            return;
        }
        space += 10;
        displayRec(node->right, space);
        cout << endl;
        for (int i = 10; i < space; i++) {
            cout << " ";
        }
        cout << node->data << (node->color == RED ? "[R]" : "[B]") << "\n";
        displayRec(node->left, space);
    }

public:
    RBTree() : root(nullptr) {}

    void insert(int val) {
        RBNode* newNode = new RBNode(val);
        if (!root) {
            newNode->color = BLACK;
            root = newNode;
            return;
        }
        RBNode* curr = root;
        RBNode* parent = nullptr;
        while (curr) {
            parent = curr;
            if (val < curr->data) {
                curr = curr->left;
            }
            else {
                curr = curr->right;
            }
        }
        newNode->parent = parent;
        if (val < parent->data) {
            parent->left = newNode;
        }
        else {
            parent->right = newNode;
        }

        fixViolation(newNode);
    }

    void display() {
        cout << "\n--- 23. Красно-чёрное дерево (из B+ дерева) ---\n";
        if (!root) {
            cout << "(пусто)\n";
        }
        else {
            displayRec(root, 0);
        }
        cout << "-----------------------------------------------\n";
    }
};

// ==================== ГЛАВНАЯ ПРОГРАММА ====================
int main() {
    setlocale(LC_ALL, "Russian");
    srand((unsigned)time(0));

    const int n = 16;
    const int D_min = -30;
    const int D_max = 150;
    const int X = 80;

    cout << "=== ЛАБОРАТОРНАЯ РАБОТА № 8 (Вариант 2) ===\n";
    cout << "Параметры: n=" << n << ", D=[" << D_min << ", " << D_max << "], X=" << X << ", m=6\n\n";

    int arr[n];
    cout << "Сгенерированный массив: ";
    for (int i = 0; i < n; i++) {
        arr[i] = D_min + rand() % (D_max - D_min + 1);
        cout << arr[i] << " ";
    }
    cout << "\n";

    // 1. Построение и вывод BST
    BST bst;
    for (int i = 0; i < n; i++) {
        bst.insert(arr[i]);
    }
    bst.display("1. Исходное бинарное дерево поиска (BST)");

    // 2 - 12. Базовая аналитика
    cout << "2. Сумма элементов: " << bst.getSum() << endl;
    cout << "3. Произведение элементов, кратных 3: " << bst.getProdMod3() << endl;
    bst.printUnequalSubtreeCounts();
    bst.printUnequalHeights();
    cout << "6. Число вхождений X (" << X << "): " << bst.countX(X) << endl;

    int maxVal, maxCount;
    bst.getMaxAndCount(maxVal, maxCount);
    cout << "7. Максимальный элемент: " << maxVal << ", повторений: " << maxCount << endl;

    bst.analyzeDuplicates();
    cout << "10. Дерево симметрично: " << (bst.isSymmetric() ? "Да" : "Нет") << endl;
    cout << "11. Является деревом поиска (BST): " << (bst.isBST() ? "Да" : "Нет") << endl;

    vector<int> leaves = bst.getLeaves();
    cout << "12. Листья в порядке возрастания: ";
    for (int l : leaves) {
        cout << l << " ";
    }
    cout << endl;

    // 13. Два идеально сбалансированных дерева
    BST negTree, nonNegTree;
    bst.buildNegAndNonNegTrees(negTree, nonNegTree);
    negTree.display("13а. Идеально сбалансированное дерево (отрицательные)");
    nonNegTree.display("13б. Идеально сбалансированное дерево (неотрицательные)");

    // 14 - 19. Пути и уровни
    bst.printMinWeightPaths();
    bst.analyzeLevels();
    bst.printLeafDistances();

    // 20. Строго бинарное дерево
    int deletedCount = 0;
    BST strictTree = bst.createStrictlyBinaryCopy(deletedCount);
    cout << "\n20. Удалено вершин для получения строго бинарного дерева: " << deletedCount << endl;
    strictTree.display("20. Строго бинарное дерево");

    // 21. Обходы
    bst.printTraversals();

    // 22. Построение B+ дерева
    BPlusTree bpt;
    for (int i = 0; i < n; i++) {
        bpt.insert(arr[i]);
    }
    bpt.display();

    // 23. Преобразование B+ дерева в красно-чёрное дерево
    RBTree rbt;
    vector<int> bptKeys = bpt.getAllKeysFromLeaves();
    for (int key : bptKeys) {
        rbt.insert(key);
    }
    rbt.display();

    return 0;
}