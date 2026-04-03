#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>

int row = 10;
int column = 10;
int coor[8][2] = {  {-1, -1}, {-1, 0}, {-1, 1},  // arriba-izq, arriba, arriba-der
                    {0, -1},           {0, 1},   // izquierda, derecha
                    {1, -1},  {1, 0},  {1, 1}    // abajo-izq, abajo, abajo-der
};

void foundArray(char arr[10][10]) {
    for (char* i = &arr[0][0]; i < &arr[0][0] + (row * column); i += column) {
        for (char* j = i; j < i + column; j++) {

            if (*j == '*') {
                int i_t = (i - &arr[0][0]) / column;
                int j_t = j - i;
                for (int t = 0; t < 8; t++) {
                    int new_row = i_t + coor[t][0];
                    int new_col = j_t + coor[t][1];
                    if (new_row >= 0 && new_row < row && new_col >= 0 && new_col < column) {
                        if (arr[new_row][new_col] != '*') {
                            arr[new_row][new_col]++;
                        }
                    }
                }
            }
        }
    }
}

void found(std::vector<std::vector<char>>& vec) {
    for (char* i = &vec[0][0]; i < &vec[0][0] + (row * column); i += column) {
        for (char* j = i; j < i + column; j++) {
            if (*j == '*') {
                int i_t = (i - &vec[0][0]) / column;
                int j_t = j - i;
                for (int t = 0; t < 8; t++) {
                    int new_row = i_t + coor[t][0];
                    int new_col = j_t + coor[t][1];
                    if (new_row >= 0 && new_row < row && new_col >= 0 && new_col < column) {
                        if (vec[new_row][new_col] != '*') {
                            vec[new_row][new_col]++;
                        }
                    }
                }
            }
        }
    }
}

void foundVector(std::vector<std::vector<char>>& vec) {
    for (int fila = 0; fila < row; fila++) {
        for (char* j = &vec[fila][0]; j < &vec[fila][0] + column; j++) {
            if (*j == '*') {
                int i_t = fila;
                int j_t = j - &vec[fila][0];
                for (int t = 0; t < 8; t++) {
                    int new_row = i_t + coor[t][0];
                    int new_col = j_t + coor[t][1];
                    if (new_row >= 0 && new_row < row && new_col >= 0 && new_col < column) {
                        if (vec[new_row][new_col] != '*') {
                            vec[new_row][new_col]++;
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
    std::vector<std::vector<char>> vec(row, std::vector<char>(column, '0'));


    int asteriscos;
    std::cout << "asteriscos: ";
    std::cin >> asteriscos;

    int temp = 0;
    while (temp < asteriscos) {
        int r = rand() % row;
        int c = rand() % column;
        if (matriz[r][c] != '*') {
            matriz[r][c] = '*';
            vec[r][c] = '*';
            temp++;
        }
    }


    foundArray(matriz);

    std::cout << "\narr:\n";
    for (int i = 0; i < row; i++) {
        for (int j = 0; j < column; j++) {
            std::cout << matriz[i][j] << ' ';
        }
        std::cout << '\n';
    }


    //foundVector(vec);
    found(vec);

    std::cout << "\nvec:\n";
    for (int i = 0; i < row; i++) {
        for (int j = 0; j < column; j++) {
            std::cout << vec[i][j] << ' ';
        }
        std::cout << '\n';
    }
}