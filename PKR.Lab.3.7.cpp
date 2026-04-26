// PKR.Lab.3.7.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <fstream>
#include <cmath>

using namespace std;

struct Node {
    int info;
    Node* link;
};


void appendNode(Node*& first, Node*& last, int value) {
    Node* tmp = new Node;
    tmp->info = value;
    tmp->link = nullptr;

    if (last != nullptr) {
        last->link = tmp;
    }
    last = tmp;

    if (first == nullptr) {
        first = tmp;
    }
}

void printList(Node* first) {
    if (first == nullptr) {
        cout << "[Список порожнiй]" << endl;
        return;
    }
    Node* current = first;
    cout << "[ ";
    while (current != nullptr) {
        cout << current->info << " ";
        current = current->link;
    }
    cout << "]" << endl;
}

void freeList(Node*& first) {
    Node* current = first;
    while (current != nullptr) {
        Node* tmp = current;
        current = current->link;
        delete tmp;
    }
    first = nullptr;
}

bool isPerfectSquare(int n) {
    if (n < 0) return false;
    int root = round(sqrt(n));
    return (root * root == n);
}

bool isPerfectCube(int n) {
    int root = round(cbrt(n));
    return (root * root * root == n);
}


bool isSquareAndCube(int n) {
    return isPerfectSquare(n) && isPerfectCube(n);
}

void createFromFile(Node*& first, Node*& last, string filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Помилка: не вдалося вiдкрити файл '" << filename << "'!" << endl;
        return;
    }
    int number;
    while (file >> number) {
        appendNode(first, last, number);
    }
    file.close();
}

Node* createFilteredList(Node* inputFirst) {
    Node* outFirst = nullptr;
    Node* outLast = nullptr;
    Node* current = inputFirst;

    while (current != nullptr) {
        if (isSquareAndCube(current->info)) {
            appendNode(outFirst, outLast, current->info);
        }
        current = current->link; 
    }

    return outFirst;
}

int main() {
    setlocale(LC_ALL, "Ukrainian");

    Node* inputFirst = nullptr;
    Node* inputLast = nullptr;
    string filename = "numbers.txt";

    cout << "--- Зчитування даних з файлу ---" << endl;
    createFromFile(inputFirst, inputLast, filename);

    if (inputFirst == nullptr) {
        cout << "Роботу завершено." << endl;
        return 1;
    }

    cout << "Вхiдний список:" << endl;
    printList(inputFirst);

    cout << "\n--- Формування вихiдного списку (квадрати ТА куби) ---" << endl;
    Node* outputFirst = createFilteredList(inputFirst);

    cout << "Вихiдний список:" << endl;
    printList(outputFirst);

    freeList(inputFirst);
    freeList(outputFirst);

    return 0;
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
