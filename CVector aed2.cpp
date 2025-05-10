
#include <iostream>

template <class T>
struct CVector {

	T* arr;
	int size;
	int cont;
	CVector(int size_t) {
		size = size_t;
		arr = new T[size];
		cont = 0;
	}

	void redimensionar() {
		int new_size = size + size / 2;
		T* new_arr = new T[new_size];
		for (int i = 0; i < cont; i++) {
			new_arr[i] = arr[i];
		}
		delete[] arr;
		arr = new_arr;
		size = new_size;
	}
	void push_front(T val) {
		if (cont == size) redimensionar();
		for (int i = cont; i > 0; i--) {
			arr[i] = arr[i - 1];
		}
		*arr = val;
		cont++;
	}
	void push_back(T val) {
		if (cont == size) {
			redimensionar();

		}
		*(arr + cont) = val;
		cont++;
	}
	bool pop_front(T& val_return) {
		if (cont == 0) return false;
		val_return = *arr;
		for (int i = 0; i < cont - 1; i++) {
			std::swap(arr[i], arr[i + 1]);
		}
		cont--;
		return true;
	}
	bool pop_back(T& val_return) {
		if (cont == 0) return false;
		val_return = arr[cont - 1];
		cont--;
		return true;
	}
	T& operator[]() {

	}
	void print() {
		std::cout << "vector: [ ";
		for (T* i = arr; i < arr + cont; i++) {
			std::cout << *i << " ";
		}
		std::cout << "] " << std::endl;

	}
};

int main()
{
	CVector<int> Vector(5);
	int valor;

	Vector.push_front(3);
	Vector.print();
	Vector.push_back(2);
	Vector.print();
	Vector.push_back(5);
	Vector.print();
	Vector.push_back(9);
	Vector.print();
	Vector.push_front(1);
	Vector.print();
	Vector.push_front(4);
	Vector.print();
	Vector.pop_front(valor); std::cout << "pop front: " << valor << std::endl;
	Vector.print();
	Vector.pop_back(valor); std::cout << "pop back: " << valor << std::endl;
	Vector.print();
}
