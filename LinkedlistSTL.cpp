#include <iostream>
#include <forward_list>
#include <algorithm> // for std::reverse
#include <csignal>
#include <cstdlib>

class LinkedList {
private:
    std::forward_list<int> list;

public:
    static void signalHandler(int signalNum) {
        std::cout << "Caught signal " << signalNum << " (Segmentation Fault)" << '\n';
        exit(signalNum);
    }

    void createLinkedList();
    void insertAtEnd(int value);
    void insertAtFirst(int value);
    void insertAtPosition(int pos, int value);
    void deleteFirst();
    void deleteLast();
    void deleteAtPosition(int pos);
    void reverseList();
    void displayLinkedList();
};

void LinkedList::createLinkedList() {
    for (int i = 10; i >= 1; --i) {
        list.push_front(i);
    }
}

void LinkedList::insertAtEnd(int value) {
    auto it = list.before_begin();
    for (auto next = list.begin(); next != list.end(); ++next) {
        ++it;
    }
    list.insert_after(it, value);
}

void LinkedList::insertAtFirst(int value) {
    list.push_front(value);
}

void LinkedList::insertAtPosition(int pos, int value) {
    if (pos <= 0) {
        insertAtFirst(value);
        return;
    }

    auto it = list.before_begin();
    for (int i = 0; i < pos && std::next(it) != list.end(); ++i) {
        ++it;
    }
    list.insert_after(it, value);
}

void LinkedList::deleteFirst() {
    if (!list.empty()) {
        list.pop_front();
    } else {
        std::cout << "List is already empty.\n";
    }
}

void LinkedList::deleteLast() {
    if (list.empty()) {
        std::cout << "List is already empty.\n";
        return;
    }

    auto it = list.before_begin();
    auto next = list.begin();

    if (std::next(next) == list.end()) {
        list.pop_front();
        return;
    }

    while (std::next(next) != list.end()) {
        ++it;
        ++next;
    }

    list.erase_after(it);
}

void LinkedList::deleteAtPosition(int pos) {
    if (list.empty()) {
        std::cout << "List is already empty.\n";
        return;
    }

    if (pos <= 0) {
        deleteFirst();
        return;
    }

    auto it = list.before_begin();
    for (int i = 0; i < pos - 1 && std::next(it) != list.end(); ++i) {
        ++it;
    }

    if (std::next(it) != list.end()) {
        list.erase_after(it);
    } else {
        std::cout << "Position out of bounds.\n";
    }
}

void LinkedList::reverseList() {
    list.reverse(); // STL method to reverse forward_list
}

void LinkedList::displayLinkedList() {
    std::cout << "Displaying Linked List:" << '\n';
    for (int val : list) {
        std::cout << val << '\n';
    }
}

int main() {
    signal(SIGSEGV, LinkedList::signalHandler);

    LinkedList link;
    link.createLinkedList();
    link.insertAtEnd(11);
    link.insertAtFirst(0);
    link.insertAtPosition(5, 99);
    link.deleteFirst();
    link.deleteLast();
    link.deleteAtPosition(5);
    link.reverseList(); // Reverses the list
    link.displayLinkedList();

    return 0;
}
