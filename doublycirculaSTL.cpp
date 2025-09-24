#include <iostream>
#include <list>

class CircularDoublyList {
private:n
    std::list<int> cdlist;

public:
    void insert(int value) {
        cdlist.push_back(value);
    }

    void displayCircularForward(int steps) {
        std::cout << "Circular Forward Traversal (" << steps << " steps): ";
        if (cdlist.empty()) return;

        auto it = cdlist.begin();
        for (int i = 0; i < steps; ++i) {
            std::cout << *it << " ";
            ++it;
            if (it == cdlist.end()) it = cdlist.begin(); // Loop back
        }
        std::cout << '\n';
    }

    void displayCircularBackward(int steps) {
        std::cout << "Circular Backward Traversal (" << steps << " steps): ";
        if (cdlist.empty()) return;

        auto it = cdlist.end();
        --it; // Start from last element

        for (int i = 0; i < steps; ++i) {
            std::cout << *it << " ";
            if (it == cdlist.begin()) {
                it = cdlist.end();
                --it;
            } else {
                --it;
            }
        }
        std::cout << '\n';
    }
};

int main() {
    CircularDoublyList cl;
    cl.insert(10);
    cl.insert(20);
    cl.insert(30);

    cl.displayCircularForward(7);   // Output: 10 20 30 10 20 30 10
    cl.displayCircularBackward(7);  // Output: 30 20 10 30 20 10 30

    return 0;
}
