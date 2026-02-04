#ifndef SNACKMACHINE_H
#define SNACKMACHINE_H

#include <iostream>
#include <string>
#include <vector>
#include <iomanip> // Para alinear el texto en las columnas

struct Snack {
    std::string codigo;
    std::string nombre;
    double precio;
    int stock;
    
    Snack(std::string _codigo, std::string _nombre, double _precio, int _stock) 
        : codigo(_codigo), nombre(_nombre), precio(_precio), stock(_stock) {}//estructura 
};

class SnackMachine {
private:
    std::vector<Snack> inventario;
    double dineroIngresado;

public:
    SnackMachine(); // Constructor
    void mostrarInventario(); // Muestra los snacks disponibles
    void insertarDinero(double cantidad); // Inserta dinero en la máquina
    bool seleccionarSnack(std::string codigo); // Selecciona un snack por código
    void devolverCambio(); // Devuelve el cambio restante
    void animacionEntrega(std::string nombre); // Simula la animación de entrega
};

#endif // SNACKMACHINE_H
