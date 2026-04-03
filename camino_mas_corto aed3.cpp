#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <queue>
#include <utility>

int row = 10;
int column = 10;
int coor[8][2] = { {-1, -1}, {-1, 0}, {-1, 1},  // arriba-izq, arriba, arriba-der
                    {0, -1},           {0, 1},   // izquierda, derecha
                    {1, -1},  {1, 0},  {1, 1}    // abajo-izq, abajo, abajo-der
};

void found(char arr[10][10]) {
    std::queue < std::pair<int, int>> q;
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



    std::cout << "\narr:\n";
    for (int i = 0; i < row; i++) {
        for (int j = 0; j < column; j++) {
            std::cout << matriz[i][j] << ' ';
        }
        std::cout << '\n';
    }
}