
#include <iostream>
#include <vector>
#include <queue>
#include <string>
#include <algorithm>
#include <limits>
#include <iomanip>
#include <functional>
#include <utility>

using namespace std;

const long long INF = numeric_limits<long long>::max();

const string RESET   = "\033[0m";
const string RED     = "\033[91m";
const string GREEN   = "\033[92m";
const string YELLOW  = "\033[93m";
const string BLUE    = "\033[94m";
const string MAGENTA = "\033[95m";
const string CYAN    = "\033[96m";

// ============================================
// ESTRUCTURA DE UNA CARRETERA
// ============================================

struct Carretera {
    int destino;
    int distancia;
};

// ============================================
// CLASE GRAFO
// ============================================

class Grafo {

private:

    vector<string> ciudades;
    vector<vector<Carretera>> adyacencia;

public:

    int cantidad() const {
        return static_cast<int>(ciudades.size());
    }

    bool valida(int ciudad) const {
        return ciudad >= 0 && ciudad < cantidad();
    }

    void agregarCiudad(const string& nombre) {

        ciudades.push_back(nombre);
        adyacencia.push_back({});
    }

    void conectar(int origen, int destino, int km) {

        if (!valida(origen) || !valida(destino)
            || origen == destino || km <= 0) {

            cout << RED << "Conexion invalida.\n" << RESET;
            return;
        }

        // Grafo no dirigido

        adyacencia[origen].push_back({destino, km});
        adyacencia[destino].push_back({origen, km});
    }

    void mostrarCiudades() const {

        cout << CYAN << "\n===== CIUDADES =====\n" << RESET;

        for (int i = 0; i < cantidad(); i++) {

            cout << YELLOW << "[" << i + 1 << "] "
                 << RESET << ciudades[i] << '\n';
        }
    }

    void mostrarConexiones() const {

        cout << MAGENTA
             << "\n===== RED DE CARRETERAS =====\n"
             << RESET;

        for (int i = 0; i < cantidad(); i++) {

            cout << CYAN << ciudades[i]
                 << RESET << ":\n";

            for (const auto& carretera : adyacencia[i]) {

                cout << "  |-- "
                     << ciudades[carretera.destino]
                     << GREEN << " (" << carretera.distancia
                     << " km)" << RESET << '\n';
            }

            cout << '\n';
        }
    }

    // ========================================
    // ALGORITMO DE DIJKSTRA
    // ========================================

    void rutaMasCorta(int origen, int destino) const {

        if (!valida(origen) || !valida(destino)) {

            cout << RED << "Ciudad invalida.\n" << RESET;
            return;
        }

        int n = cantidad();

        vector<long long> distancia(n, INF);
        vector<int> anterior(n, -1);

        using Nodo = pair<long long, int>;

        priority_queue<
            Nodo,
            vector<Nodo>,
            greater<Nodo>
        > cola;

        distancia[origen] = 0;
        cola.push({0, origen});

        while (!cola.empty()) {

            auto [distanciaActual, actual] = cola.top();

            cola.pop();

            if (distanciaActual > distancia[actual])
                continue;

            if (actual == destino)
                break;

            for (const auto& carretera : adyacencia[actual]) {

                int vecino = carretera.destino;

                long long nuevaDistancia =
                    distanciaActual + carretera.distancia;

                if (nuevaDistancia < distancia[vecino]) {

                    distancia[vecino] = nuevaDistancia;
                    anterior[vecino] = actual;

                    cola.push({nuevaDistancia, vecino});
                }
            }
        }

        if (distancia[destino] == INF) {

            cout << RED
                 << "\nNo existe una ruta disponible.\n"
                 << RESET;

            return;
        }

        // Reconstruccion del camino

        vector<int> ruta;

        for (int i = destino; i != -1; i = anterior[i]) {

            ruta.push_back(i);
        }

        reverse(ruta.begin(), ruta.end());

        cout << GREEN
             << "\n====================================\n"
             << "        RUTA OPTIMA ENCONTRADA       \n"
             << "====================================\n"
             << RESET;

        cout << "\nOrigen:  " << ciudades[origen];
        cout << "\nDestino: " << ciudades[destino];

        cout << CYAN << "\n\nRECORRIDO:\n" << RESET;

        for (size_t i = 0; i < ruta.size(); i++) {

            cout << YELLOW << ciudades[ruta[i]] << RESET;

            if (i + 1 < ruta.size())
                cout << " ---> ";
        }

        cout << GREEN
             << "\n\nDistancia total: "
             << distancia[destino] << " km\n"
             << RESET;

        cout << "Ciudades recorridas: "
             << ruta.size() << '\n';

        double velocidad = 60.0;

        double tiempo = distancia[destino] / velocidad;

        cout << fixed << setprecision(2);

        cout << "Tiempo teorico a 60 km/h: "
             << tiempo << " horas\n";

        cout << defaultfloat;
    }

    // ========================================
    // MATRIZ DE ADYACENCIA
    // ========================================

    void mostrarMatriz() const {

        int n = cantidad();

        vector<vector<int>> matriz(
            n, vector<int>(n, 0)
        );

        for (int i = 0; i < n; i++) {

            for (const auto& carretera : adyacencia[i]) {

                int& peso = matriz[i][carretera.destino];

                if (peso == 0 || carretera.distancia < peso)
                    peso = carretera.distancia;
            }
        }

        cout << CYAN
             << "\n===== MATRIZ DE ADYACENCIA =====\n\n"
             << RESET;

        cout << setw(5) << " ";

        for (int i = 0; i < n; i++)
            cout << setw(5) << i + 1;

        cout << '\n';

        for (int i = 0; i < n; i++) {

            cout << YELLOW << setw(5) << i + 1 << RESET;

            for (int j = 0; j < n; j++) {

                if (matriz[i][j] != 0)
                    cout << GREEN;
                else
                    cout << BLUE;

                cout << setw(5) << matriz[i][j] << RESET;
            }

            cout << '\n';
        }
    }
};

// ============================================
// VALIDACION DE ENTRADAS
// ============================================

int leerEntero(const string& mensaje) {

    int numero;

    while (true) {

        cout << mensaje;

        if (cin >> numero)
            return numero;

        if (cin.eof())
            return -1;

        cin.clear();

        cin.ignore(
            numeric_limits<streamsize>::max(), '\n'
        );

        cout << RED
             << "Introduzca un numero entero.\n"
             << RESET;
    }
}

// ============================================
// MENU PRINCIPAL
// ============================================

void mostrarMenu() {

    cout << CYAN << R"(

    +==========================================+
    |                                          |
    |              J A K E S Y S               |
    |                                          |
    |        GRAPH NAVIGATION SYSTEM           |
    |               VERSION 1.0                |
    |                                          |
    +==========================================+

)" << RESET;

    cout << GREEN   << "[1] " << RESET
         << "Calcular ruta mas corta\n";

    cout << GREEN   << "[2] " << RESET
         << "Mostrar ciudades\n";

    cout << GREEN   << "[3] " << RESET
         << "Mostrar conexiones\n";

    cout << GREEN   << "[4] " << RESET
         << "Mostrar matriz de adyacencia\n";

    cout << GREEN   << "[5] " << RESET
         << "Agregar ciudad\n";

    cout << GREEN   << "[6] " << RESET
         << "Agregar carretera\n";

    cout << RED     << "[0] " << RESET
         << "Salir del sistema\n\n";
}

// ============================================
// PROGRAMA PRINCIPAL
// ============================================

int main() {

    Grafo costaRica;

    costaRica.agregarCiudad("San Jose");
    costaRica.agregarCiudad("Alajuela");
    costaRica.agregarCiudad("Heredia");
    costaRica.agregarCiudad("Cartago");
    costaRica.agregarCiudad("Puriscal");
    costaRica.agregarCiudad("Puntarenas");
    costaRica.agregarCiudad("Quepos");
    costaRica.agregarCiudad("Liberia");
    costaRica.agregarCiudad("Limon");

    // Carreteras y distancias ilustrativas

    costaRica.conectar(0, 1, 22);
    costaRica.conectar(0, 2, 12);
    costaRica.conectar(0, 3, 25);
    costaRica.conectar(0, 4, 45);
    costaRica.conectar(1, 2, 15);
    costaRica.conectar(1, 5, 110);
    costaRica.conectar(4, 6, 95);
    costaRica.conectar(5, 6, 145);
    costaRica.conectar(5, 7, 130);
    costaRica.conectar(3, 8, 155);
    costaRica.conectar(6, 8, 170);

    int opcion;

    do {

        mostrarMenu();

        opcion = leerEntero("Seleccione una opcion: ");

        if (cin.eof())
            break;

        switch (opcion) {

            case 1: {

                costaRica.mostrarCiudades();

                int origen = leerEntero("\nCiudad de origen: ");
                int destino = leerEntero("Ciudad de destino: ");

                if (origen >= 1 && origen <= costaRica.cantidad()
                    && destino >= 1 && destino <= costaRica.cantidad()) {

                    costaRica.rutaMasCorta(origen - 1, destino - 1);

                } else {

                    cout << RED << "Ciudad invalida.\n" << RESET;
                }

                break;
            }

            case 2:

                costaRica.mostrarCiudades();
                break;

            case 3:

                costaRica.mostrarConexiones();
                break;

            case 4:

                costaRica.mostrarMatriz();
                break;

            case 5: {

                string nombre;

                cout << "Nombre de la nueva ciudad: ";

                getline(cin >> ws, nombre);

                if (!nombre.empty()) {

                    costaRica.agregarCiudad(nombre);

                    cout << GREEN
                         << "Ciudad agregada correctamente.\n"
                         << RESET;
                }

                break;
            }

            case 6: {

                costaRica.mostrarCiudades();

                int a = leerEntero("Primera ciudad: ");
                int b = leerEntero("Segunda ciudad: ");
                int km = leerEntero("Distancia en km: ");

                if (a >= 1 && a <= costaRica.cantidad()
                    && b >= 1 && b <= costaRica.cantidad()
                    && a != b && km > 0) {

                    costaRica.conectar(a - 1, b - 1, km);

                    cout << GREEN
                         << "Carretera agregada correctamente.\n"
                         << RESET;

                } else {

                    cout << RED << "Datos invalidos.\n" << RESET;
                }

                break;
            }

            case 0:

                cout << MAGENTA
                     << "\nJAKESYS OFFLINE\n"
                     << RESET;

                break;

            default:

                cout << RED
                     << "Opcion invalida.\n"
                     << RESET;
        }

    } while (opcion != 0);

    return 0;
}