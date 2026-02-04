#include <iostream>
#include <thread>   // Para usar hilos y simular la espera de la animación de entrega
#include <chrono>   // Para manipular el tiempo (como el retraso de 500 ms)
#include <vector>
#include <string>
#include <limits>
#include <iomanip>  // Para controlar la precisión de los números decimales al imprimir

using namespace std;

// Estructura que representa un snack (producto)
struct Snack {
    string codigo;  // Código único del snack
    string nombre;  // Nombre del snack
    double precio;  // Precio del snack
    int stock;      // Cantidad disponible de ese snack
};

// Clase que representa la máquina expendedora de snacks
class SnackMachine {
public:
    // Constructor que inicializa algunos snacks predefinidos en la máquina
    SnackMachine() {
        // Lista de snacks disponibles con su código, nombre, precio y stock inicial
        snacks.push_back({"A1", "AGUA", 2500, 10});
        snacks.push_back({"A2", "PAN", 1300, 10});
        snacks.push_back({"A3", "JUGO", 2500, 10});
        snacks.push_back({"A4", "AVENA", 3100, 10});
        snacks.push_back({"A5", "CHIPS", 3500, 10});
        snacks.push_back({"B1", "CHICLES", 3000, 10});
        snacks.push_back({"B2", "MENTA", 2900, 10});
        snacks.push_back({"B3", "M&M", 2000, 10});
        snacks.push_back({"B4", "MANI", 1500, 10});
        snacks.push_back({"B5", "GOMITAS", 1600, 10});
    }

    // Método para mostrar los productos disponibles en la máquina
    void mostrarProductos() {
        // Imprime los encabezados de las columnas
        cout << "CODIGO\t \t SNACK\t \tPRECIO\t \tSTOCK" << endl;
        // Recorre la lista de snacks y muestra la información de cada uno
        for (const auto& snack : snacks) {
            cout << snack.codigo << "\t" "\t" << snack.nombre << "\t" "\t" 
                 << fixed << setprecision(2) << snack.precio << "\t" "\t"
                 << snack.stock << endl;
        }
    }

    // Método que maneja la compra de un producto
    void comprarProducto() {
        string codigoSeleccionado;  // Almacena el código del snack seleccionado por el usuario
        double dineroInsertado;     // Almacena el dinero que el usuario ha insertado

        // Muestra los productos disponibles
        mostrarProductos();

        // Solicita al usuario que ingrese el código del producto que desea comprar
        cout << "\nSeleccione el codigo del producto que desea comprar: ";
        cin >> codigoSeleccionado;

        // Busca el producto correspondiente al código ingresado
        Snack* snackSeleccionado = nullptr;  // Apunta al snack seleccionado, si se encuentra
        for (auto& snack : snacks) {
            if (snack.codigo == codigoSeleccionado) {
                snackSeleccionado = &snack;
                break;  // Sale del bucle cuando se encuentra el snack
            }
        }

        // Si no se encontró el producto con ese código, muestra un mensaje de error
        if (!snackSeleccionado) {
            cout << "Producto no encontrado!" << endl;
            return;
        }

        // Verifica si el snack tiene stock disponible
        if (snackSeleccionado->stock <= 0) {
            cout << "Lo siento, no hay stock disponible de " << snackSeleccionado->nombre << endl;
            return;
        }

        // Solicita al usuario que ingrese el dinero para la compra
        cout << "Ingrese el dinero para comprar " << snackSeleccionado->nombre << " ($" 
             << fixed << setprecision(2) << snackSeleccionado->precio << "): ";
        cin >> dineroInsertado;

        // Verifica si el dinero ingresado es suficiente
        if (dineroInsertado < snackSeleccionado->precio) {
            cout << "No tiene suficiente dinero. Se le devolverá todo su dinero." << endl;
            return;
        }

        // Realiza la compra: reduce el stock del producto
        snackSeleccionado->stock--;  
        double cambio = dineroInsertado - snackSeleccionado->precio;  // Calcula el cambio a devolver

        // Simula la animación de la entrega del producto
        cout << "\nEntregando el producto..." << endl;
        for (int i = 0; i < 3; ++i) {
            cout << ".";
            std::this_thread::sleep_for(std::chrono::milliseconds(500));  // Espera de 500 ms entre cada punto
        }

        // Muestra un mensaje final de entrega
        cout << "\n¡Disfruta tu " << snackSeleccionado->nombre << "!" << endl;

        // Si el usuario tiene cambio, lo muestra
        if (cambio > 0) {
            cout << "Tu cambio es: $" << fixed << setprecision(2) << cambio << endl;
        }
    }

private:
    vector<Snack> snacks;  // Contenedor de los snacks disponibles en la máquina
};

// Función principal que ejecuta el programa
int main() {
    SnackMachine maquina;  // Crea una instancia de la máquina expendedora
    int opcion = 0;  // Almacena la opción seleccionada por el usuario

    // Bucle principal que muestra el menú y permite interactuar con la máquina
    do {
        cout << "\nBienvenido a la maquina expendedora!" << endl;
        cout << "1. Comprar producto" << endl;
        cout << "2. Salir" << endl;
        cout << "Seleccione una opcion: ";
        cin >> opcion;

        switch (opcion) {
            case 1:  // Si el usuario elige comprar un producto
                maquina.comprarProducto();
                break;
            case 2:  // Si el usuario elige salir
                cout << "¡Gracias por usar la maquina expendedora!" << endl;
                break;
            default:  // Si el usuario ingresa una opción no válida
                cout << "Opcion no valida. Intente nuevamente." << endl;
                break;
        }
    } while (opcion != 2);  // El bucle se repite hasta que el usuario elige salir

    return 0;  // Finaliza la ejecución del programa
}
