#include <iostream>         // Incluir la librería estándar para entrada/salida
#include "SnackMachine.h"   // Incluir el encabezado de la clase SnackMachine 

int main() {
    SnackMachine maquina;  // Crear una instancia de la clase SnackMachine (máquina expendedora)
    double dinero;         // Variable para almacenar el dinero insertado por el usuario
    std::string codigo;    // Variable para almacenar el código del snack que el usuario desea comprar

    // Mensaje de bienvenida al usuario
    std::cout << "¡Bienvenido a la máquina expendedora!" << std::endl;
    
    while (true) {
        // Mostrar el inventario de snacks disponibles en la máquina
        maquina.mostrarInventario();

        // Solicitar al usuario que ingrese la cantidad de dinero que desea insertar
        std::cout << "Ingrese la cantidad de dinero: ";
        std::cin >> dinero;  // Leer el dinero ingresado por el usuario

        // Llamar a la función insertarDinero de la máquina para agregar el dinero insertado
        maquina.insertarDinero(dinero);

        // Solicitar al usuario que ingrese el código del snack que desea comprar
        std::cout << "Ingrese el código del snack que desea comprar: ";
        std::cin >> codigo;  // Leer el código del snack

        // Intentar seleccionar el snack correspondiente al código ingresado
        // Si no se encuentra el snack con el código proporcionado, se muestra un mensaje de error
        if (!maquina.seleccionarSnack(codigo)) {
            std::cout << "Intente nuevamente." << std::endl;  // Mensaje de error si el código no es válido
        }

        // Preguntar al usuario si desea hacer otra compra
        char continuar;
        std::cout << "¿Desea hacer otra compra? (S/N): ";
        std::cin >> continuar;  // Leer la respuesta del usuario

        // Si el usuario responde 'N' o 'n', se termina el ciclo y se sale del programa
        if (continuar == 'N' || continuar == 'n') break;
    }

    // Mensaje de despedida cuando el usuario decide no hacer más compras
    std::cout << "Gracias por usar la máquina expendedora. ¡Adiós!" << std::endl;

    return 0;  // Fin del programa
}
