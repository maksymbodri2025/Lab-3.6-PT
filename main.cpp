#include <iostream>
#include <fstream>
#include <cstdlib>
#include <ctime>

using namespace std;

struct Node {
    int data;
    Node* next;
};

struct Queue {
    Node* head;
    Node* tail;
};

void initializeQueue(Queue& q) {
    q.head = nullptr;
    q.tail = nullptr;
}

bool isQueueEmpty(const Queue& q) {
    return q.head == nullptr;
}

void enqueue(Queue& q, int value) {
    Node* newNode = new Node;
    newNode->data = value;
    newNode->next = nullptr;

    if (isQueueEmpty(q)) {
        q.head = newNode;
        q.tail = newNode;
    }
    else {
        q.tail->next = newNode;
        q.tail = newNode;
    }
}

bool dequeue(Queue& q, int& value) {
    if (isQueueEmpty(q)) {
        return false;
    }

    Node* temp = q.head;
    value = temp->data;
    q.head = q.head->next;

    if (q.head == nullptr) {
        q.tail = nullptr;
    }

    delete temp;
    return true;
}

void printQueue(const Queue& q) {
    if (isQueueEmpty(q)) {
        cout << "[Черга порожня]" << endl;
        return;
    }

    Node* current = q.head;
    while (current != nullptr) {
        cout << current->data << " ";
        current = current->next;
    }
    cout << endl;
}

bool fillQueueFromFile(Queue& q, const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        return false;
    }

    int value;
    while (file >> value) {
        enqueue(q, value);
    }

    file.close();
    return true;
}

void clearQueue(Queue& q) {
    int dummy;
    while (dequeue(q, dummy)) {
    }
}

void processRandomOperations(Queue& q, int operationsCount) {
    for (int i = 0; i < operationsCount; ++i) {
        int action = rand() % 2;

        if (action == 0) {
            int removedValue;
            if (dequeue(q, removedValue)) {
                cout << "-> Згенеровано 0: з черги вилучено елемент [" << removedValue << "]" << endl;
            }
            else {
                cout << "-> Згенеровано 0: черга порожня, вилучення неможливе." << endl;
            }
        }
        else {
            int newValue;
            cout << "-> Згенеровано 1: введіть ціле число для додавання у чергу: ";
            cin >> newValue;
            enqueue(q, newValue);
        }
    }
}

int main() {
    srand(static_cast<unsigned int>(time(nullptr)));

    Queue myQueue;
    initializeQueue(myQueue);

    string filename = "input.txt";

    if (!fillQueueFromFile(myQueue, filename)) {
        cout << "Помилка! Не вдалося відкрити файл " << filename << endl;
        cout << "Створіть файл та додайте до нього кілька чисел." << endl;
        return 1;
    }

    cout << "=== Вхідна черга (з файлу) ===" << endl;
    printQueue(myQueue);
    cout << "------------------------------\n" << endl;

    int opsCount;
    cout << "Скільки випадкових операцій (0 або 1) потрібно виконати? ";
    cin >> opsCount;
    cout << endl;

    processRandomOperations(myQueue, opsCount);

    cout << "\n=== Результуюча черга після перетворень ===" << endl;
    printQueue(myQueue);
    cout << "===========================================" << endl;

    clearQueue(myQueue);

    return 0;
}