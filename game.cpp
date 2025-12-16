#include <iostream>
#include <queue>
#include <ctime>
#include <algorithm>
using namespace std;

// Tamaño máximo del laberinto
const int MAX = 101; //es impar porque recorre en 2 espacios


/*
colas: es una estructura de datos que usa el formato FIFO
Backtracking: explora, retrocede y prueba otras opciones genera el laberinto.
BFS: explora por niveles, encuentra automáticamente el camino más corto usando una cola.
*/

// Estructura para guardar posiciones en el laberinto
struct Posicion {
    int fila, columna;
};


char laberinto[MAX][MAX];         // matriz del laberinto
bool visitado[MAX][MAX];          // matriz para marcar celdas visitadas
Posicion padre[MAX][MAX];         // matriz para guardar el padre de cada celda

// --------------------------------------------------
// BACKTRACKING: genera el laberinto de forma recursiva

/*
swap:intercambia los valores de dos variables.
rand: devuelve un numero aldeatorio
*/
// --------------------------------------------------
void generarLaberinto(char lab[MAX][MAX], int fila, int columna, int tamaño) {
    lab[fila][columna] = '*'; // marca la celda actual como camino

    // Desplazamientos posibles: derecha, izquierda, abajo, arriba
    int desplazFila[] = {0, 0, 2, -2};
    int desplazColumna[] = {2, -2, 0, 0};

    int direcciones[] = {0, 1, 2, 3}; // índices de las direcciones
    for(int i=0; i<4; i++)
        swap(direcciones[i], direcciones[rand()%4]); // mezclar direcciones aleatoriamente

    for(int i=0; i<4; i++){
        int nuevaFila = fila + desplazFila[direcciones[i]];       // fila vecina
        int nuevaColumna = columna + desplazColumna[direcciones[i]]; // columna vecina

        // Verificar que esté dentro del laberinto y sea pared
        if(nuevaFila >= 0 && nuevaFila < tamaño && nuevaColumna >=0 && nuevaColumna < tamaño &&
           lab[nuevaFila][nuevaColumna]=='#'){
            // Romper la pared intermedia
            lab[fila + desplazFila[direcciones[i]]/2][columna + desplazColumna[direcciones[i]]/2] = '*';
            // Llamada recursiva a la nueva posición
            generarLaberinto(lab, nuevaFila, nuevaColumna, tamaño);
        }
    }
}

// --------------------------------------------------
// BFS: resuelve el laberinto automáticamente
// --------------------------------------------------
void resolverBFS(char lab[MAX][MAX], int tamaño) {
    queue<Posicion> cola;           // cola para BFS
    cola.push({0,0});               // comenzar desde la entrada (0,0)

    // Inicializar matrices visitado y padre
    for(int i=0; i<tamaño; i++)
        for(int j=0; j<tamaño; j++){
            visitado[i][j] = false;
            padre[i][j] = {-1,-1};
        }

    visitado[0][0] = true;          // marcar la entrada como visitada

    int dx[] = {0,0,1,-1};          // desplazamientos filas: derecha, izquierda, abajo, arriba
    int dy[] = {1,-1,0,0};          // desplazamientos columnas: derecha, izquierda, abajo, arriba

    // BFS: explorar celdas
    while(!cola.empty()){
        Posicion actual = cola.front(); cola.pop(); // sacar primera celda de la cola
        //front es para meter el primer elemento
        //pop es eliminar
        //empty significa es vacio
        if(actual.fila == tamaño-1 && actual.columna == tamaño-1)
            break; // llegó a la salida

        // Revisar las 4 direcciones
        for(int i=0; i<4; i++){
            int filaVecina = actual.fila + dx[i];
            int columnaVecina = actual.columna + dy[i];

            // Si la celda vecina es válida, no es pared y no fue visitada
            if(filaVecina>=0 && filaVecina<tamaño && columnaVecina>=0 && columnaVecina<tamaño &&
               !visitado[filaVecina][columnaVecina] && lab[filaVecina][columnaVecina]!='#'){
                visitado[filaVecina][columnaVecina] = true;   // marcar visitada
                padre[filaVecina][columnaVecina] = actual;   // guardar padre
                cola.push({filaVecina, columnaVecina});      // agregar a la cola
            }
        }
    }

    // Reconstruir el camino desde la salida hasta la entrada
    Posicion p = {tamaño-1, tamaño-1};
    while(!(p.fila==0 && p.columna==0)){
        if(lab[p.fila][p.columna]!='S')  // si no es la salida
            lab[p.fila][p.columna] = '.'; // marcar camino
        p = padre[p.fila][p.columna];      // retroceder al padre
    }
}




// --------------------------------------------------
// PROGRAMA PRINCIPAL
// --------------------------------------------------
int main() {
    int tamaño;

    cout << "Tamaño del laberinto: ";
    cin >> tamaño;

    if(tamaño % 2 == 0) tamaño++;   // asegurar tamaño impar
    srand(time(NULL));              // inicializar semilla aleatoria

    // Inicializar laberinto con paredes
    for(int i=0; i<tamaño; i++)
        for(int j=0; j<tamaño; j++)
            laberinto[i][j] = '#';

    // Generar el laberinto
    generarLaberinto(laberinto, 0, 0, tamaño);

    // Marcar entrada y salida
    laberinto[0][0] = 'E';
    laberinto[tamaño-1][tamaño-1] = 'S';

    // Resolver automáticamente con BFS
    resolverBFS(laberinto, tamaño);

    // Mostrar laberinto resuelto
    cout << "\nLaberinto resuelto automaticamente:\n\n";
    for(int i=0; i<tamaño; i++){
        for(int j=0; j<tamaño; j++)
            cout << laberinto[i][j] << " ";
        cout << endl;
    }

    return 0;
}
