#include <iostream>
#include <queue>

class CSortedQueue
{
public:
    void pushx(int x);
    void popx();
    int frontx();
    void remx(int x);
    void printx();
    std::queue<int> q;
    int tam = 0;
};

void CSortedQueue::pushx(int x)
{
    bool insertado = false;
    if (q.empty()) {
        q.push(x);
        return;
    }

    else {
        int cont = 0;
        for (; cont < q.size(); cont++) {
            if (q.front() >= x && insertado == false) {
                q.push(x);
                cont++;
                insertado = true;
            }
            q.push(q.front());
            q.pop();

        }
        if (q.back() <= x) {
            q.push(x);
        }
    }
}

void CSortedQueue::popx()
{
    return q.pop();
}

int CSortedQueue::frontx()
{
    return q.front();
}

void CSortedQueue::remx(int x)
{
    int cont = 0;

    for (; cont < q.size();) {
        if (q.front() == x) {
            q.pop();

            continue;
        }
        q.push(q.front());
        q.pop();
        cont++;
    }
}

void CSortedQueue::printx()
{
    int cont = 0;
    for (; cont < q.size();) {
        std::cout << q.front() << " ";
        q.push(q.front());
        q.pop();
        cont++;
    }
    std::cout << std::endl;
}

int main()
{
    CSortedQueue sq;
    sq.pushx(40); sq.printx();
    sq.pushx(23); sq.printx();
    sq.pushx(51); sq.printx();
    sq.pushx(12); sq.printx();
    sq.pushx(30); sq.printx();
    sq.pushx(5);  sq.printx();
    sq.pushx(40); sq.printx();
    sq.pushx(18); sq.printx();



    std::cout << "\nfront => " << sq.frontx(); sq.popx();
    std::cout << "\nfront => " << sq.frontx() << std::endl; sq.popx();
    sq.printx();

    sq.remx(40);
    sq.printx();

}

