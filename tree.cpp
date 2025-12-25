#include "tree.h"

BinarySearchTree::BinarySearchTree() : root(nullptr) {
    name[0] = '\0';
}

BinarySearchTree::~BinarySearchTree() {
    clear();
}

void BinarySearchTree::setName(const char* n) {
    strcpy(name, n);
}

const char* BinarySearchTree::getName() const {
    return name;
}

BinarySearchTree::TreeNode* BinarySearchTree::insert(TreeNode* node, int value) {
    if (node == nullptr) {
        return new TreeNode(value);
    }
    
    if (value < node->data) {
        node->left = insert(node->left, value);
    } else if (value > node->data) {
        node->right = insert(node->right, value);
    }
    
    return node;
}

BinarySearchTree::TreeNode* BinarySearchTree::remove(TreeNode* node, int value) {
    if (node == nullptr) return nullptr;
    
    if (value < node->data) {
        node->left = remove(node->left, value);
    } else if (value > node->data) {
        node->right = remove(node->right, value);
    } else {
        if (node->left == nullptr) {
            TreeNode* rightChild = node->right;
            delete node;
            return rightChild;
        } else if (node->right == nullptr) {
            TreeNode* leftChild = node->left;
            delete node;
            return leftChild;
        } else {
            TreeNode* minNode = findMin(node->right);
            node->data = minNode->data;
            node->right = remove(node->right, minNode->data);
        }
    }
    return node;
}

BinarySearchTree::TreeNode* BinarySearchTree::findMin(TreeNode* node) {
    if (node == nullptr) return nullptr;
    while (node->left != nullptr) {
        node = node->left;
    }
    return node;
}

bool BinarySearchTree::search(TreeNode* node, int value) const {
    if (node == nullptr) return false;
    
    if (value == node->data) {
        return true;
    } else if (value < node->data) {
        return search(node->left, value);
    } else {
        return search(node->right, value);
    }
}

void BinarySearchTree::destroy(TreeNode* node) {
    if (node != nullptr) {
        destroy(node->left);
        destroy(node->right);
        delete node;
    }
}

void BinarySearchTree::inOrder(TreeNode* node, int* result, int& index) const {
    if (node != nullptr) {
        inOrder(node->left, result, index);
        result[index++] = node->data;
        inOrder(node->right, result, index);
    }
}

void BinarySearchTree::saveInOrder(TreeNode* node, ofstream& file) const {
    if (node != nullptr) {
        saveInOrder(node->left, file);
        file << node->data << " ";
        saveInOrder(node->right, file);
    }
}

int BinarySearchTree::countNodes(TreeNode* node) const {
    if (node == nullptr) return 0;
    return 1 + countNodes(node->left) + countNodes(node->right);
}

BinarySearchTree::TreeNode* BinarySearchTree::buildBalancedBST(int* arr, int start, int end) {
    if (start > end) return nullptr;
    
    int mid = (start + end) / 2;
    TreeNode* node = new TreeNode(arr[mid]);
    node->left = buildBalancedBST(arr, start, mid - 1);
    node->right = buildBalancedBST(arr, mid + 1, end);
    return node;
}

void BinarySearchTree::insert(int value) {
    root = insert(root, value);
}

bool BinarySearchTree::remove(int value) {
    int oldCount = countNodes(root);
    root = remove(root, value);
    return countNodes(root) < oldCount;
}

bool BinarySearchTree::search(int value) const {
    return search(root, value);
}

void BinarySearchTree::clear() {
    destroy(root);
    root = nullptr;
}

void BinarySearchTree::print() const {
    cout << "Бинарное дерево поиска " << name << ": ";
    
    // Вспомогательная функция для вывода
    struct Helper {
        static void printInOrder(TreeNode* node) {
            if (node != nullptr) {
                printInOrder(node->left);
                cout << node->data << " ";
                printInOrder(node->right);
            }
        }
    };
    
    Helper::printInOrder(root);
    cout << endl;
}

void BinarySearchTree::save(ofstream& file) const {
    int count = countNodes(root);
    file << count << " ";
    saveInOrder(root, file);
}

void BinarySearchTree::load(ifstream& file) {
    clear();
    
    int count;
    file >> count;
    
    if (count > 0) {
        // Читаем значения
        int* values = new int[count];
        for (int i = 0; i < count; i++) {
            file >> values[i];
        }
        
        // Сортируем значения
        for (int i = 0; i < count - 1; i++) {
            for (int j = 0; j < count - i - 1; j++) {
                if (values[j] > values[j + 1]) {
                    int temp = values[j];
                    values[j] = values[j + 1];
                    values[j + 1] = temp;
                }
            }
        }
        
        // Строим сбалансированное дерево
        root = buildBalancedBST(values, 0, count - 1);
        
        delete[] values;
    }
}
