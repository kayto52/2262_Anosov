#include <vector>
#include <iostream>
#include <string>


template <typename T, typename P>
std::vector<T> filter(const std::vector<T>& v, P pred) {
    std::vector<T> ans;
    for (auto& x:v) {
        if (pred(x)) {
            ans.push_back(x);
        }
    }
    return ans;
}
bool odd(int x) {
    return x%2==1;
}

int main() {
    auto v = filter(std::vector<int>({-1, 4, 0, 9, 13, -8, -5, 7, 6, 11}),
                    [](int x) {return x>0;});
    for (auto x:v) {
        std::cout<<x<<" ";
    }
    std::cout << std::endl;
    auto w = filter(v,odd);
    for (auto x:w) {
        std:: cout << x << " ";
    }
    std::cout << std::endl;
    auto t = filter(std::vector<std::string>({"hello","world","goodbye","home"}),
                    [](std::string x) {return x.size()<=5;});
    for (auto x:t) {
        std:: cout << x << " ";
    }
}
