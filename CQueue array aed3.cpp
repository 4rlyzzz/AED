#include <iostream>

template<class T>
struct cola {
    T ar[10];
    T* head = nullptr;
    T* tail = nullptr;
    bool vacio();
    bool lleno(); //leno cuando tail == ar+9
    bool push(T a);
    bool pop(T& a);
    void print();
};

template<class T>
bool cola<T>::vacio() { return !head; }

template<class T>
bool cola<T>::lleno() { 
    if (tail == ar + 9) {
        return ar == head;
    } else {
        return (tail + 1) == head;
    }
}

template<class T>
bool cola<T>::push(T a) {
    if (lleno()) return false;
    if (vacio()) {
        head = tail = ar;
        *tail = a;
        return true;
    }
    else {

        if (tail == ar + 9 && head != ar) {
            tail = ar;
            *tail = a;
            return true;
        }
        else if (head < tail || tail < head) {
            tail++;
            *tail = a;
            return true;
        }
        else if (tail == head) {
            tail++;
            *tail = a;
            return true;
        }
    }
}

template<class T>
bool cola<T>::pop(T& a) {
    if (vacio()) return false;
    else {
        a = *head;
        if (head == ar + 9) {
            head = ar;
        }
        else {
            head++;
        }
    }
    return true;
}

template<class T>
void cola<T>::print() {
    T* i = head;
    while (true) {
        std::cout << *i << "\t";
        if (i == tail) break;
        if (i == ar + 9) i = ar;
        else i++;
    }
    std::cout << std::endl;
}
int main()
{
    cola<int> r;
    r.push(44);
    r.push(15);
    r.push(5);
    r.push(234);
    r.push(12);
    r.push(65);
    r.push(87);
    r.push(12);
    r.push(14);
    r.push(8);
    r.print();

    int val;
    r.pop(val);
    std::cout << "delete: " << val << "\n";
    r.print();

    r.push(1);
    r.print();
}
