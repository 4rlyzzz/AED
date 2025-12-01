#include <iostream>
#include <thread>
#include <mutex>
#include <vector>
#include <map>
#include<utility>

using namespace std;

mutex m;
map<pair<int, int>, int> mp;

void searchPattern(char matrix[10][10], int& total/*, int ini*/, int ini, int fin)
{

    int in_temp = 1;

    for (int i = ini; i <= fin; i++) {

        for (int j = 0; j < 10; j++) {
            if (j + in_temp <10 && i + in_temp < 10 && '#' == matrix[i][j] && '#' == matrix[i][j + in_temp] && '#' == matrix[i + in_temp][j] && j < 10) {

                //m.lock();

                mp[{i, j}] = 1;

                //cout << "(" << i << "," << j << ") ";
        
                //total++;
                //m.unlock();

                /*
                cout << "primer:   ";
                cout << i << " - " << j << " -> " << matrix[i][j] << "\n";
                cout << "seg:   ";
                cout << i << " - " << j+in_temp << " -> " << matrix[i][j] << "\n";
                cout << "ter:   ";
                cout << i + in_temp << " - " << j << " -> " << matrix[i][j] << "\n\n";
                */
            }
        }
    }
    //cout << "total: " << total << "\n";
}


int main()
{
    int totalPatterns = 0;
    char matrix[10][10] = {
        // 0    1    2    3    4    5    6    7    8    9
         {'.', '#', '#', '.', '.', '.', '#', '#', '.', '.'},
         {'.', '.', '.', '.', '.', '.', '#', '.', '#', '#'},
         {'.', '.', '#', '#', '.', '.', '.', '.', '#', '.'},
         {'.', '.', '#', '.', '.', '.', '.', '.', '.', '.'},
         {'#', '#', '.', '.', '#', '#', '.', '#', '#', '.'},
         {'.', '.', '.', '.', '#', '.', '.', '.', '.', '.'},
         {'.', '.', '.', '.', '.', '#', '#', '.', '.', '.'},
         {'.', '.', '.', '#', '#', '#', '.', '#', '#', '.'},
         {'.', '#', '#', '#', '.', '.', '.', '#', '.', '.'},
         {'.', '#', '.', '.', '.', '.', '.', '.', '#', '#'}
    };

    vector<thread>t;
    /*
    for (int i = 0; i < 6; i += 2) {
        int ini = i;

        //t(searchPattern, matrix, totalPatterns, ini);
    }
    */
    //searchPattern(matrix, totalPatterns);

    t.push_back(thread(searchPattern, matrix, ref(totalPatterns), 0, 2));
    t.push_back(thread(searchPattern, matrix, ref(totalPatterns), 2, 5));
    t.push_back(thread(searchPattern, matrix, ref(totalPatterns), 5, 7));
    t.push_back(thread(searchPattern, matrix, ref(totalPatterns), 7, 9));

    for (auto& th : t) th.join();

    for (auto i : mp) {
        std::cout << "(" << i.first.first << "," << i.first.second << ") ";
        totalPatterns++;
    }

    // Creación de threads aqui
    // para pasar la matriz a la funcion seria asi:
    // => searchPattern(matrix, /*otros parametros aqui*/ )


    std::cout << "\nTotal de patrones encontrados: " << totalPatterns << std::endl;

    return 0;
}