#include "Event.h"
#include "diGraph.h"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <iostream>
#include <vector>

int main() {
    // 1. Leer el archivo de entrada
    std::vector<event> bitacora = vectorizeCSV("Resultado2.csv");

    if (bitacora.empty()) {
        std::cerr << "Error: No se pudieron leer registros o el archivo esta vacio.\n";
        return 1;
    }

    // 2. Generar el grafo dirigido como lista de adyacencias
    Digraph<ip> grafo;
    ip ip_vacia{ 0, 0, 0, 0 }; // Representa el "-" en el CSV

    for (const auto& registro : bitacora) {
        // Solo agregamos la arista si tanto la IP origen como la destino son validas
        if (!(registro.ip_o == ip_vacia) && !(registro.ip_d == ip_vacia)) {
            grafo.add_edge(registro.ip_o, registro.ip_d);
        }
    }

    // (Opcional) Si deseas imprimir toda la lista de adyacencias, descomenta la siguiente linea:
    // grafo.print();

    // 3. Determinar e imprimir el nodo con el grado de salida mas alto
    int max_conexiones = 0;
    ip ip_mayor_salida = grafo.get_max_out_degree(max_conexiones);

    std::cout << "IP con el mayor grado de salida: " << ip_mayor_salida << "\n";
    std::cout << "Cantidad de conexiones salientes (nodos destino distintos): " << max_conexiones << "\n";

    return 0;
}