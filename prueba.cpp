#include <iostream> // libreria para cout y cin
#include <cstdlib> // libreria para rand() y srand()
#include <ctime>   // libreria para time()

using namespace std;

// --------------------- Estructuras ---------------------
struct Celda { int x, y; }; // realizo una estructura que guarda coordenadas

// --------------------- Funciones ---------------------
int hacerImpar(int num) { return (num % 2 == 0) ? num + 1 : num; }          // creo una funcion que se asegure que los numeros sean impares

void crearCaminoDFS(int **matriz, int filas, int columnas, int x, int y) {  // creo una funcion que abra caminos en el laberinto
    Celda direcciones[4] = { {2,0}, {-2,0}, {0,2}, {0,-2} };
    Celda pila[1000]; // Pila fija
    int tope = 0;

    pila[tope++] = {x, y};
    matriz[y][x] = 0;                                                       // marco la celda inicial y la guardo como camino

    while (tope > 0) {                                                      // mientras la pila no este vacia
        Celda actual = pila[--tope];                                        // toma la ultima celda guardada

        for (int i = 0; i < 4; i++) {                                       // mezcla el orden para que el laberinto sea aleatorio
            int r = rand() % 4;
            Celda tmp = direcciones[i];
            direcciones[i] = direcciones[r];
            direcciones[r] = tmp;
        }

        for (int i = 0; i < 4; i++) {                                                       // utilizo una condicional para recorrer las 4 direcciones
            int nx = actual.x + direcciones[i].x;
            int ny = actual.y + direcciones[i].y;                                           // calcula un posible movimiento
            if (nx > 0 && nx < columnas-1 && ny > 0 && ny < filas-1 && matriz[ny][nx]==1) { // y se verifica si es valido
                matriz[ny][nx] = 0;                                                         // marca la nueva celda como camino
                matriz[ny - direcciones[i].y/2][nx - direcciones[i].x/2] = 0;               // abre un camio en medio
                pila[tope++] = {nx, ny};                                                    // guarda la nueva celda en la pila
            }
        }
    }
}

int** generarLaberinto(int filas, int columnas) {                                           // creo la matriz del laberinto
    int **matriz = new int*[filas];
    for (int i=0; i<filas; i++) {
        matriz[i] = new int[columnas];
        for (int j=0; j<columnas; j++) matriz[i][j]=1;                                      // creo filas y columnas para las paredes; matriz[i][j]=1: 1 = pared
    }
    crearCaminoDFS(matriz, filas, columnas, 2, 2);                                          //  abre caminos desde (2,2)
    return matriz;
}

bool encontrarCaminoBFS(int **matriz, int filas, int columnas, int x, int y, int fx, int fy) {  // busqueda en anchura para encontrar el camino (BFS)
    Celda cola[1000]; int inicio=0, fin=0;                                                      // simula una cola
    cola[fin++] = {x, y}; matriz[y][x]=2;                                                       // agrega el incio a la cola y lo marca como visitado (2 = visitado)
    Celda dir[4] = {{1,0},{-1,0},{0,1},{0,-1}};                                               

    while (inicio < fin) {
        Celda actual = cola[inicio++];
        if (actual.x==fx && actual.y==fy) return true;                                          // con una condicional verifico si llego al final y retorna true
    
        for (int i=0; i<4; i++) {                                                               // se mueve por caminos 
            int nx = actual.x + dir[i].x;
            int ny = actual.y + dir[i].y;
            if (nx>=0 && nx<columnas && ny>=0 && ny<filas && matriz[ny][nx]==0) {
                matriz[ny][nx]=2;
                cola[fin++] = {nx, ny};
            }
        }
    }
    return false;
}

void imprimirLaberinto(int filas, int columnas, int **matriz, int ix, int iy, int fx, int fy) { //creo una funcion que imprima el laberinto
    for (int i=0;i<filas;i++){
        for (int j=0;j<columnas;j++){                                                          // recorre la matriz
            if(i==iy && j==ix) cout<<" ";
            else if(i==fy && j==fx) cout<<"O ";                                                // marca el inicio y el final con 'O'
            else if(matriz[i][j]==2) cout<<"x ";                                               // si la celda vale 2 significa camino encontrado por BFS
            else if(matriz[i][j]==1) cout<<(char)178<<(char)178;                               // si la celda vale 1 significa pared
            else cout<<"  ";                                                                   // si la celda vale 0 significa camino libre
        }
        cout<<"\n";
    }
}

// --------------------- Main ---------------------
int main() {
    srand(time(0));

    int filas, columnas;

    cout << "Ingrese la cantidad de filas: ";
    cin >> filas;

    cout << "Ingrese la cantidad de columnas: ";
    cin >> columnas;

    filas = hacerImpar(filas);
    columnas = hacerImpar(columnas);

    int ix = 2, iy = 2;
    int fx = columnas - 3, fy = filas - 3;

    int **matriz = generarLaberinto(filas, columnas);

    if (!encontrarCaminoBFS(matriz, filas, columnas, ix, iy, fx, fy))
        cout << "No se encontró un camino\n";

    imprimirLaberinto(filas, columnas, matriz, ix, iy, fx, fy);

    for (int i = 0; i < filas; i++)
        delete[] matriz[i];
    delete[] matriz;
}