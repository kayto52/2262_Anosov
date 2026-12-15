#include <iostream>
#include <vector>
#include "package.cpp"

int main() {
    std::vector<box*> items = {
        new box(10, 8, 5),
        new extbox(10, 8, 5, 1),
        new package(10, 8, 5, 1, 500, 2),
        new box(4, 3, 2),
        new package(6, 5, 4, 1, 300, 1),
        new extbox(8, 6, 4, 1)
    };

    int box_cnt = 0, ext_cnt = 0, pkg_cnt = 0;
    for (box* item : items) {
        if (dynamic_cast<package*>(item)) {
            pkg_cnt++;
        } else if (dynamic_cast<extbox*>(item)) {
            ext_cnt++;
        } else {
            box_cnt++;
        }
    }

    std::cout << "box:     " << box_cnt << std::endl;
    std::cout << "extbox:  " << ext_cnt << std::endl;
    std::cout << "package: " << pkg_cnt << std::endl;

    for (box* item : items) {
        delete item;
    }
    return 0;
}
