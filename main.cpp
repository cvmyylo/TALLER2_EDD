#include <iostream>
#include <string>
#include <vector>
#include "Grafo.h"
#include "ListaAdyacencia.h"

using namespace std;

int main() {
    ListaAdyacencia lista;

    if (!lista.cargarDesdeArchivos("articulos.txt", "enlaces.txt")) {
        cout << "Error: no se pudieron abrir articulos.txt o enlaces.txt\n";
        return 1;
    }

    // Usamos un puntero a la clase base para probar el polimorfismo
    Grafo* grafo = &lista;

    int totalVertices = grafo->cantidadVertices();
    cout << "Total de vertices cargados: " << totalVertices << "\n";

    // Probar traduccion articulo <-> indice
    string prueba = "Tyrannosaurus";
    int idx = grafo->obtenerIndice(prueba);
    cout << "Indice de '" << prueba << "': " << idx << "\n";
    if (idx != -1) {
        cout << "Articulo en indice " << idx << ": '" << grafo->obtenerArticulo(idx) << "'\n";
    }

    // Revisar algunos vecinos salientes de un articulo conocido
    if (idx != -1) {
        vector<int> vecinos = grafo->obtenerVecinos(idx);
        cout << "Cantidad de enlaces salientes desde '" << prueba << "': " << vecinos.size() << "\n";
        int limite = (vecinos.size() < 5) ? static_cast<int>(vecinos.size()) : 5;
        for (int i = 0; i < limite; i++) {
            int v = vecinos[i];
            cout << "  -> [" << v << "] " << grafo->obtenerArticulo(v) << "\n";
        }
    }

    // Probar un articulo inexistente
    cout << "Indice de articulo inexistente: " << grafo->obtenerIndice("Articulo_Que_No_Existe") << "\n";

    return 0;
}
}
