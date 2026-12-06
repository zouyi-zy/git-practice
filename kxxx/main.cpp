#include "klist.h"
#include "kvector.h"

#include <cstddef>
#include <iostream>
#include <stdexcept>

void print_vector(KVector& values) {
    for (KVector::Iterator it = const_cast<KVector&>(values).begin();
         it != const_cast<KVector&>(values).end(); ++it) {
        std::cout << *it << ' ';
    }
    std::cout << '\n';
}

void print_list(KList& values) {
    for (KList::Iterator it = values.begin(); it != values.end(); ++it) {
        std::cout << *it << ' ';
    }
    std::cout << '\n';
}

void test_vector() {
    std::cout << "===== KVector<int> tests =====\n";

    KVector values;
    std::cout << "Initially empty: " << (values.empty() ? "true" : "false") << '\n';

    std::cout << "push_back: ";
    for (int i = 1; i <= 5; ++i) {
        values.push_back(i * 10);
    }
    print_vector(values);

    std::cout << "size: " << values.size() << '\n';
    std::cout << "at(2): " << values.at(2) << '\n';

    values.at(2) = 35;
    std::cout << "after at(2) = 35: ";
    print_vector(values);

    KVector::Iterator first = values.begin();
    KVector::Iterator last = values.end();
    std::cout << "iterator distance: " << last - first << '\n';
    std::cout << "iterator random access *(begin + 3): " << *(first + 3) << '\n';

    values.pop_back();
    std::cout << "after pop_back: ";
    print_vector(values);

    try {
        values.at(values.size());
    } catch (const std::out_of_range& error) {
        std::cout << "out-of-range at handled: " << error.what() << '\n';
    }

    while (!values.empty()) {
        values.pop_back();
    }
    std::cout << "empty after removing all elements: "
              << (values.empty() ? "true" : "false") << '\n';

    try {
        values.pop_back();
    } catch (const std::out_of_range& error) {
        std::cout << "pop_back on empty handled: " << error.what() << '\n';
    }

    std::cout << '\n';
}

void test_list() {
    std::cout << "===== KList<int> tests =====\n";

    KList values;
    std::cout << "Initially empty: " << (values.empty() ? "true" : "false") << '\n';

    std::cout << "push_front 10, 20, 30: ";
    values.push_front(10);
    values.push_front(20);
    values.push_front(30);
    print_list(values);

    std::cout << "size: " << values.size() << '\n';

    KList::Iterator first = values.begin();
    *first = 35;
    std::cout << "after modifying first element: ";
    print_list(values);

    values.pop_front();
    std::cout << "after pop_front: ";
    print_list(values);

    while (!values.empty()) {
        values.pop_front();
    }
    std::cout << "empty after removing all elements: "
              << (values.empty() ? "true" : "false") << '\n';

    try {
        values.pop_front();
    } catch (const std::out_of_range& error) {
        std::cout << "pop_front on empty handled: " << error.what() << '\n';
    }

    std::cout << '\n';
}

int main() {
    test_vector();
    test_list();
    std::cout << "All KVector and KList tests completed.\n";
    return 0;
}

