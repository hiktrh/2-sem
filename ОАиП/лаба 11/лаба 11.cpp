#include <iostream>

using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;
};

void insert(Node*& root, int value) {
    if (root == nullptr) {
        root = new Node{ value, nullptr, nullptr };
        return;
    }
    if (value > root->data)
        insert(root->right, value);
    else
        insert(root->left, value);
}

Node* findMin(Node* root) {
    while (root->left != nullptr)
        root = root->left;
    return root;
}

Node* remove(Node* root, int value) {
    if (root == nullptr)
        return root;

    if (value < root->data)
        root->left = remove(root->left, value);
    else if (value > root->data)
        root->right = remove(root->right, value);
    else {

        if (root->left == nullptr) {
            Node* temp = root->right;
            delete root;
            return temp;
        }
        else if (root->right == nullptr) {
            Node* temp = root->left;
            delete root;
            return temp;
        }
        Node* temp = findMin(root->right);
        root->data = temp->data;
        root->right = remove(root->right, temp->data);
    }
    return root;
}

int countRightLeaves(Node* p1) {
    if (p1 == nullptr) return 0;

    int count = 0;

    if (p1->right && p1->right->left == nullptr && p1->right->right == nullptr)
        count++;

    count += countRightLeaves(p1->left);
    count += countRightLeaves(p1->right);

    return count;
}

void printTree(Node* root, int level = 0) {
    if (root != nullptr) {
        printTree(root->right, level + 1);
        for (int i = 0; i < level; i++) cout << "   ";
        cout << root->data << endl;
        printTree(root->left, level + 1);
    }
}

int main() {
    setlocale(LC_CTYPE, "Russian");
    Node* p1 = nullptr;
    int choice, value;

    do {
        cout << "\nМеню:\n";
        cout << "1. Добавить элемент\n";
        cout << "2. Удалить элемент\n";
        cout << "3. Вывести дерево\n";
        cout << "4. Подсчитать листья, являющиеся правыми дочерними вершинами\n";
        cout << "5. Выход\n";
        cout << "Выберите действие: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Введите число: ";
            cin >> value;
            insert(p1, value);
            break;
        case 2:
            cout << "Введите число для удаления: ";
            cin >> value;
            p1 = remove(p1, value);
            break;
        case 3:
            cout << "Ваше бинарное дерево:\n";
            printTree(p1);
            break;
        case 4:
            cout << "Количество правых дочерних листьев: " << countRightLeaves(p1) << endl;
            break;
        case 5:
            cout << "Выход из программы.\n";
            break;
        default:
            cout << "Некорректный ввод. Попробуйте снова.\n";
        }
    } while (choice != 5);

    return 0;
}
