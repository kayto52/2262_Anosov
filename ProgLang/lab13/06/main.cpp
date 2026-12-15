#include <iostream>
#include <vector>
#include <algorithm>
#include "extbox.cpp"

int main() {
    std::vector<box*> boxes = {
        new box(10, 8, 5),
        new extbox(10, 8, 5, 2),
        new box(3, 4, 5),
        new extbox(8, 6, 4, 1),
        new box(12, 10, 4),
        new extbox(12, 10, 6, 1),
        new box(2, 3, 4),
        new extbox(7, 7, 7, 1)
    };

    std::sort(boxes.begin(), boxes.end(), [](box* a, box* b) {
        return a->volume() < b->volume();
    });

    for (box* b : boxes) {
        b->print();
        std::cout << " | volume = " << b->volume() << std::endl;
    }

    for (box* b : boxes) {
        delete b;
    }
    return 0;
}
