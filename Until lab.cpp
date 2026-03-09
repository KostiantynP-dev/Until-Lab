#include <functional>
#include <cassert>
#include <iostream>

int until(int x, std::function<int(int)> f, std::function<bool(int)> g) {
    while (!g(x)) {
        x = f(x);
    }
    return x;
}

int double_number(int x) {
    return 2 * x;
}

bool greater_than_100(int x) {
    return x > 100;
}

int add_three(int x) {
    return x + 3;
}

bool is_multiple_of_10(int x) {
    return x % 10 == 0;
}

int subtract_one(int x) {
    return x - 1;
}

bool is_zero(int x) {
    return x == 0;
}

int main() {
    {
        int result = until(1, double_number, greater_than_100);
        assert(result == 128);
    }

    {
        int result = until(2, double_number, greater_than_100);
        assert(result == 128);
    }

    {
        int result = until(1, add_three, is_multiple_of_10);
        assert(result == 10);
    }

    {
        int result = until(5, subtract_one, is_zero);
        assert(result == 0);
    }

    {
        int result = until(150, double_number, greater_than_100);
        assert(result == 150);
    }

    {
        int result = until(
            1,
            [](int x) { return x + 1; },
            [](int x) { return x >= 10; }
        );
        assert(result == 10);
    }

    std::cout << "All tests passed.\n";
    return 0;
}