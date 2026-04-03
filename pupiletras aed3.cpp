#include <iostream>
#include <vector>
#include <string>
#include <cctype>

int const row = 10;
int const column = 10;

int search(char matriz[row][column], std::string word, int& word_found) {
    int size = word.size();

    for (char* i = &matriz[0][0]; i < &matriz[0][0] + (row * column); i += column) {
        for (char* j = i; j < i + column; j++) {

            int i_t = (i - &matriz[0][0]) / column;
            int j_t = j - i;

            if (*j == word[0]) {

                //horizontal ->
                if (j_t + size <= column) { // cabe?
                    char* temp = j;
                    bool found = true;
                    for (char* p = &word[0]; p < &word[0] + size; p++) {
                        if (*temp != *p) {
                            found = false;
                            break;
                        }
                        temp++;
                    }
                    if (found) word_found++;
                }

                //horizontal <-
                if (j_t >= size - 1) { // cabe? 
                    char* temp = j;
                    bool found = true;
                    for (char* p = &word[0]; p < &word[0] + size; p++) {
                        if (*temp != *p) {
                            found = false;
                            break;
                        }
                        temp--;
                    }
                    if (found) word_found++;
                }

                //vertical abajo
                if (i_t + size <= row) { // cabe? 
                    char* temp = j;
                    bool found = true;
                    for (char* p = &word[0]; p < &word[0] + size; p++) {
                        if (*temp != *p) {
                            found = false;
                            break;
                        }
                        temp += column;
                    }
                    if (found) word_found++;
                }

                //vertical arriba
                if (i_t >= size - 1) { // cabe? 
                    char* temp = j;
                    bool found = true;
                    for (char* p = &word[0]; p < &word[0] + size; p++) {
                        if (*temp != *p) {
                            found = false;
                            break;
                        }
                        temp -= column;
                    }
                    if (found) word_found++;
                }
            }
        }
    }
    return word_found;
}


int main()
{
    char matriz[row][column] = {
    {'T', 'P', 'P', 'A', 'P', 'T', 'P', 'Z', 'R', 'T'},
    {'O', 'P', 'A', 'T', 'A', 'P', 'O', 'Z', 'O', 'J'},
    {'S', 'A', 'T', 'A', 'T', 'O', 'T', 'A', 'Z', 'I'},
    {'A', 'T', 'A', 'P', 'A', 'D', 'A', 'T', 'O', 'S'},
    {'P', 'A', 'T', 'A', 'N', 'O', 'D', 'O', 'T', 'N'},
    {'T', 'A', 'A', 'P', 'A', 'T', 'I', 'P', 'A', 'P'},
    {'R', 'R', 'N', 'A', 'D', 'O', 'T', 'A', 'P', 'O'},
    {'E', 'D', 'N', 'T', 'A', 'P', 'O', 'T', 'A', 'T'},
    {'N', 'I', 'I', 'A', 'T', 'I', 'T', 'A', 'P', 'A'},
    {'P', 'S', 'S', 'N', 'T', 'T', 'T', 'P', 'A', 'P'} };
    // pato, tapa, papa, pato, pata

    std::string word;
    do {
        std::cout << "palabra: ";
        std::cin >> word;
    } while (word.size() == 0 || word.size() > 10);

    for (char& c : word) {
        c = std::toupper(c);
    }

    int word_found = 0;


    std::cout << "\nMatriz:\n";
    for (auto& fila : matriz) {
        for (auto& col : fila) {
            std::cout << col << " ";
        }
        std::cout << std::endl;
    }

    search(matriz, word, word_found);

    std::cout << "\n==============================\n";
    std::cout << "Palabra: \"" << word << "\"" << std::endl;
    std::cout << "Total encontradas: " << word_found << std::endl;
    std::cout << "==============================\n";


}