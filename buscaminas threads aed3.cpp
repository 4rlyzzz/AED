#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <thread>
#include <mutex>

int row = 10;
int column = 10;
int coor[8][2] = { {-1, -1}, {-1, 0}, {-1, 1},
                  {0, -1},           {0, 1},
                  {1, -1},  {1, 0},  {1, 1} };

//std::mutex mtx;

void foundArraySection(char matriz[10][10], int start_row, int end_row) {
    for (char* i = &matriz[0][0] + start_row * column; i < &matriz[0][0] + end_row * column; i += column) {
        for (char* j = i; j < i + column; j++) {
            if (*j == '*') {
                int i_t = (i - &matriz[0][0]) / column;
                int j_t = j - i;
                for (int t = 0; t < 8; t++) {
                    int new_row = i_t + coor[t][0];
                    int new_col = j_t + coor[t][1];
                    if (new_row >= 0 && new_row < row && new_col >= 0 && new_col < column) {
                        char* pos = &matriz[0][0] + (new_row * column + new_col);
                        //std::lock_guard<std::mutex> lock(mtx);
                        if (*pos != '*') {
                            (*pos)++;
                        }
                    }
                }
            }
        }
    }
}


int main() {
    srand(time(0));

    char matriz[10][10];
    for (int i = 0; i < row; i++) {
        for (int j = 0; j < column; j++) {
            matriz[i][j] = '0';
        }
    }

    int asteriscos;
    std::cout << "asteriscos: ";
    std::cin >> asteriscos;

    int temp = 0;
    while (temp < asteriscos) {
        int r = rand() % row;
        int c = rand() % column;
        if (matriz[r][c] != '*') {
            matriz[r][c] = '*';
            temp++;
        }
    }

    std::thread t1(foundArraySection, matriz, 0, 3);
    std::thread t2(foundArraySection, matriz, 3, 6);
    std::thread t3(foundArraySection, matriz, 6, 8);
    std::thread t4(foundArraySection, matriz, 8, 10);

    t1.join();
    t2.join();
    t3.join();
    t4.join();

    std::cout << "\narr:\n";
    for (int i = 0; i < row; i++) {
        for (int j = 0; j < column; j++) {
            std::cout << matriz[i][j] << ' ';
        }
        std::cout << '\n';
    }
}
