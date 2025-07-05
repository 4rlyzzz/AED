#include <iostream>
#include <vector>
#include <list>
#include <utility>

using namespace std;

class CSMatrix
{
private:
   int dimx, dimy;
   int table_size;
   
public:
   std::vector< std::list< std::pair< std::pair<int,int>, int > > > h;  //  ( (x, y), valor )

   CSMatrix(int dx, int dy, int ts)
   {
       dimx = dx;
       dimy = dy;
       table_size = ts;
       
       h.resize(ts);
   }
   
   int fun(int  y){
   		return y%table_size;
   }
   
   bool find(int x, int y, typename std::list< std::pair< std::pair<int,int>, int > >::iterator &it ){
   	
   		int i = fun(y);

   		for(it = h[i].begin(); it != h[i].end(); it++){
   			if((*it).first.first == x && (*it).first.second == y) return true;
		}
		return false;
   }
   
   ////////////////
   
   int get(int x, int y)
   {
		if(x >= dimx || y >= dimy) return 0;
		
		typename std::list< std::pair< std::pair<int,int>, int > >::iterator it;
		if(find(x,y, it)) {
			return (*it).second;
		}
    	return 0;
   }
   
   void set(int x, int y, int v)
   {
   		int i = fun(y);
   		
   		typename std::list< std::pair< std::pair<int,int>, int > >::iterator it;	
   		if(find(x,y, it)){
   			if(v == 0){
   				h[i].erase(it);
   				return;
			}
			(*it).second = v;
		} 
		else{
			h[i].push_back({{x,y},v});
		}
   }
   
   void print()
   {
       for (int i = 0; i < dimx; i++)
       {
           for (int j = 0; j < dimy; j++)
           {
               cout << get(i, j) << "\t";
           }
           cout << endl;
       }
   }
};

int main()
{
   CSMatrix m(5, 5, 7); // Matriz 5x5 con tabla hash de tamaño 7
   
   cout << "1. Matriz inicial (vacía):" << endl;
   m.print();
   cout << endl;

   cout << "2. Insertando nuevos elementos:" << endl;
   m.set(0, 0, 5);  // Esquina superior izquierda
   m.set(4, 4, 8);  // Esquina inferior derecha
   m.set(2, 2, 3);  // Centro
   m.set(1, 3, 6);  // Posición arbitraria
   m.print();
   cout << endl;

   cout << "3. Modificando elementos existentes:" << endl;
   m.set(0, 0, 9);  // Cambiar 5 por 9
   m.set(2, 2, 7);  // Cambiar 3 por 7
   m.print();
   cout << endl;

   cout << "4. Eliminando elementos (poniendo 0):" << endl;
   m.set(0, 0, 0);  // Eliminar el 9
   m.set(2, 2, 0);  // Eliminar el 7
   m.print();
   cout << endl;

   cout << "5. Intentando eliminar elementos en posiciones vacías:" << endl;
   m.set(3, 3, 0);  // Intentar eliminar en posición vacía
   m.print();
   cout << endl;

   cout << "6. Operaciones mixtas:" << endl;
   m.set(1, 1, 2);  // Insertar nuevo
   m.set(1, 1, 4);  // Modificar existente
   m.set(1, 1, 0);  // Eliminar existente
   m.set(1, 1, 0);  // Intentar eliminar ya eliminado
   m.print();
   cout << endl;

   return 0;
}

