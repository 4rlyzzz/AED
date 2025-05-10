#include <iostream>

#include <array>
#include <vector>
#include <forward_list>
#include <list>
#include <deque>
#include <stack>
#include <queue>

void stl_array() {
    std::array<int, 5> ar = { 4, 6, 12, 7 };

    ar[1] = 9;
    ar[4] = 6;

    std::cout << "array: ";
    for (int val : ar) {
        std::cout << val << " ";
    }
    std::cout << std::endl;
}

void stl_vector() {
    std::vector<int> vec = { 5, 7, 1 };
    vec.push_back(9);
    vec.push_back(3);
    vec.push_back(1);
    vec.pop_back();
    vec.insert(vec.begin() + 1, 99);
    vec.erase(vec.begin() + 2);

    std::cout << "vector: ";
    for (int val : vec) {
        std::cout << val << " ";
    }
    std::cout << std::endl;
}

void stl_forward_lis() {
    std::forward_list<int> fl = { 3, 4, 5 };
    fl.push_front(2);
    fl.push_front(1);
    fl.pop_front();

    std::cout << "forward_list: ";
    for (int val : fl) {
        std::cout << val << " ";
    }
    std::cout << std::endl;
}

void stl_lis() {
    std::list<int> li = { 10, 20, 30 };
    li.push_back(40);
    li.push_front(5);
    li.pop_back();
    li.pop_front();

    std::cout << "list: ";
    for (int val : li) {
        std::cout << val << " ";
    }
    std::cout << std::endl;
}

void stl_deque() {
    std::deque<int> dq = { 10, 20, 30 };
    dq.push_back(40);
    dq.push_front(5);
    dq.pop_back();
    dq.pop_front();

    std::cout << "deque: ";
    for (int val : dq) {
        std::cout << val << " ";
    }
    std::cout << std::endl;
}

void stl_stack() {
    std::stack<int> st;
    st.push(1);
    st.push(2);
    st.push(3);

    std::cout << "stack: ";
    while (!st.empty()) {
        std::cout << st.top() << " ";
        st.pop();
    }
    std::cout << std::endl;
}

void stl_queue() {
    std::queue<int> q;
    q.push(10);
    q.push(20);
    q.push(30);

    std::cout << "queue: ";
    while (!q.empty()) {
        std::cout << q.front() << " ";
        q.pop();
    }
    std::cout << std::endl;
}

int main()
{
    stl_array();
    stl_vector();
    stl_forward_lis();
    stl_lis();
    stl_deque();
    stl_stack();
    stl_queue();
}
