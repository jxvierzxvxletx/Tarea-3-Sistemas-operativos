#include <iostream>
#include <string>
#include <sstream>
#include <cstdlib>
#include <ctime>

#include "Disco.h"
#include "Asignador.h"
#include "AsignacionContigua.h"
#include "AsignacionEnlazada.h"
#include "AsignacionIndexada.h"
#include "Simulador.h"

using namespace std;

int leerEntero(string mensaje, int minimo, int maximo)
{
    int valor;
    string entrada;
    char extra;

    while (true)
    {
        cout << mensaje;

        if (!getline(cin, entrada))
        {
            cout << "Entrada finalizada." << endl;
            exit(EXIT_FAILURE);
        }

        istringstream lectura(entrada);

        if ((lectura >> valor) && !(lectura >> extra))
        {
            if (valor >= minimo && valor <= maximo)
            {
                return valor;
            }
        }

        cout << "Error: ingrese un número entero entre "
             << minimo << " y " << maximo << "." << endl;
    }
}

void ingresarParametros(int & tamanoMB, int & tamanoBloqueKB,
                        string & mecanismo, int & minKB, int & maxKB)
{
    cout << "========================================" << endl;
    cout << " SIMULADOR DE ASIGNACIÓN DE ARCHIVOS" << endl;
    cout << "========================================" << endl;

    tamanoMB = leerEntero(
        "Ingrese el tamaño del disco en MB: ", 1, 1024);

    int capacidadKB = tamanoMB * 1024;

    tamanoBloqueKB = leerEntero(
        "Ingrese el tamaño del bloque en KB: ", 1, capacidadKB);

    while (true)
    {
        cout << endl;
        cout << "Mecanismos de asignación disponibles:" << endl;
        cout << "- contigua" << endl;
        cout << "- enlazada" << endl;
        cout << "- indexada" << endl;
        cout << "Ingrese el mecanismo: ";

        if (!getline(cin, mecanismo))
        {
            cout << "Entrada finalizada." << endl;
            exit(EXIT_FAILURE);
        }

        if (mecanismo == "contigua" ||
            mecanismo == "enlazada" ||
            mecanismo == "indexada")
        {
            break;
        }

        cout << "Error: mecanismo de asignación inválido." << endl;
    }

    minKB = leerEntero(
        "Ingrese el tamaño mínimo de archivo en KB: ",
        1, capacidadKB);

    maxKB = leerEntero(
        "Ingrese el tamaño máximo de archivo en KB: ",
        minKB, capacidadKB);
}

Asignador * crearAsignador(string mecanismo, Disco * disco)
{
    if (mecanismo == "contigua")
    {
        return new AsignacionContigua(disco);
    }

    if (mecanismo == "enlazada")
    {
        return new AsignacionEnlazada(disco);
    }

    if (mecanismo == "indexada")
    {
        return new AsignacionIndexada(disco);
    }

    return nullptr;
}

int main()
{
    srand(time(NULL));

    int tamanoMB;
    int tamanoBloqueKB;
    int minKB;
    int maxKB;
    string mecanismo;

    ingresarParametros(tamanoMB, tamanoBloqueKB,
                       mecanismo, minKB, maxKB);

    Disco * disco = new Disco(tamanoMB, tamanoBloqueKB);

    cout << endl;
    cout << "========== CONFIGURACIÓN ==========" << endl;

    disco -> mostrarResumen();

    Asignador * asignador = crearAsignador(mecanismo, disco);

    if (asignador == nullptr)
    {
        cout << "Error al crear el asignador." << endl;
        delete disco;
        return 1;
    }

    cout << "Mecanismo: " << asignador -> getNombre() << endl;
    cout << "Tamaño mínimo: " << minKB << " KB" << endl;
    cout << "Tamaño máximo: " << maxKB << " KB" << endl;

    Simulador * simulador = new Simulador(
        disco, asignador, minKB, maxKB);

    cout << endl;
    cout << "========== INICIO SIMULACIÓN ==========" << endl;

    simulador -> iniciar();

    delete simulador;
    delete asignador;
    delete disco;

    return 0;
}