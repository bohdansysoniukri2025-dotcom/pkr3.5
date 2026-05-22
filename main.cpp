#include <iostream>
#include <fstream>
#include <cmath> 

struct Node {
    double data;
    Node* next;
};

Node* createNode(double value) {
    Node* newNode = new Node;
    newNode->data = value;
    newNode->next = nullptr;
    return newNode;
}

void push(Node*& top, double value) {
    Node* newNode = createNode(value);
    newNode->next = top;
    top = newNode; 
}

void loadStackFromFile(Node*& top, const char* filename) {
    std::ifstream file(filename);

    if (!file.is_open()) {
        std::cout << "Помилка: не вдалося відкрити файл " << filename << std::endl;
        return;
    }

    double value;

    while (file >> value) {
        push(top, value);
    }
    file.close();
}

void printStack(Node* top) {
    if (top == nullptr) {
        std::cout << "Стек порожній." << std::endl;
        return;
    }
    
    Node* current = top;
    std::cout << "Вершина стеку -> ";
    while (current != nullptr) {
        std::cout << "[" << current->data << "] ";
        current = current->next;
    }
    std::cout << "-> Дно стеку\n";
}

int countElements(Node* top) {
    int count = 0;
    Node* current = top;
    while (current != nullptr) {
        count++;
        current = current->next;
    }
    return count;
}


double calculateArithmeticMean(Node* top, int count) {
    if (count == 0) return 0.0;
    
    double sum = 0.0;
    Node* current = top;
    while (current != nullptr) {
        sum += current->data;
        current = current->next;
    }
    return sum / count; 
}


double calculateGeometricMean(Node* top, int count) {
    if (count == 0) return 0.0;
    
    double product = 1.0;
    Node* current = top;
    while (current != nullptr) {
        product *= current->data;
        current = current->next;
    }

    return std::pow(product, 1.0 / count);
}

void clearStack(Node*& top) {
    while (top != nullptr) {
        Node* nodeToDelete = top;
        top = top->next;    
        delete nodeToDelete; 
    }
}

int main() {
    Node* stackTop = nullptr; 

    const char* filename = "data.txt";
    loadStackFromFile(stackTop, filename);

    if (stackTop == nullptr) {
        std::cout << "Стек не було створено (можливо, файл порожній або відсутній)." << std::endl;
        return 1;
    }

    std::cout << "Вміст стеку:\n";
    printStack(stackTop);

    int count = countElements(stackTop);
    double arithMean = calculateArithmeticMean(stackTop, count);
    double geomMean = calculateGeometricMean(stackTop, count);

    std::cout << "\n--- Результати ---" << std::endl;
    std::cout << "Кількість елементів: " << count << std::endl;
    std::cout << "Середнє арифметичне: " << arithMean << std::endl;
    std::cout << "Середнє геометричне: " << geomMean << std::endl;

    clearStack(stackTop);

    return 0;
}