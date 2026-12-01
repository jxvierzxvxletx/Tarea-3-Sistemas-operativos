#include "Simulador.h"
#include "Constantes.h"
#include <cstdlib>
#include <unistd.h>
#include <iostream>
#include <string>

using namespace std;

Simulador::Simulador(Disco * disco, Asignador * asignador,
                     int minKB, int maxKB)
{
    this -> disco = disco;
    this -> asignador = asignador;
    this -> minKB = minKB;
    this -> maxKB = maxKB;
    this -> siguienteId = 1;
    this -> segundo = 0;
    this -> motivoTermino = "";
    this -> monitor = new Monitor(disco, asignador);
}

int Simulador::generarTamanoAleatorio()
{
    int x = minKB + rand() % (maxKB - minKB + 1);
    return x;
}

bool Simulador::crearArchivo()
{
    int id = this -> siguienteId;
    this -> siguienteId++;

    int tamano = generarTamanoAleatorio();
    string nombre = "archivo_" + to_string(id);

    Archivo * a = new Archivo(id, nombre, tamano);

    if (asignador -> asignar(a))
    {
        archivos.push_back(a);
        monitor -> registrarCreacion();

        cout << endl;
        cout << "Segundo " << segundo << endl;
        cout << "Archivo creado: " << nombre << endl;

        a -> mostrarInfo();

        return true;
    }

    int necesarios = asignador -> calcularBloquesNecesarios(tamano);
    int libres = disco -> getBloquesLibres();
    int mayor = disco -> mayorHuecoLibre();

    if (asignador -> getNombre() == "contigua" &&
        libres >= necesarios)
    {
        this -> motivoTermino = "Fragmentación externa";
    }
    else
    {
        this -> motivoTermino = "Sin espacio suficiente";
    }

    cout << endl;
    cout << "No se pudo asignar el archivo." << endl;
    cout << "Segundo: " << segundo << endl;
    cout << "Archivo: " << nombre << endl;
    cout << "Tamaño: " << tamano << " KB" << endl;
    cout << "Bloques necesarios: " << necesarios << endl;
    cout << "Bloques libres: " << libres << endl;
    cout << "Mayor hueco libre: " << mayor << endl;
    cout << "Motivo: " << motivoTermino << endl;

    delete a;

    return false;
}

void Simulador::eliminarArchivoAleatorio()
{
    if (archivos.empty())
    {
        return;
    }

    int pos = rand() % (int) archivos.size();

    Archivo * a = archivos[pos];

    string nombre = a -> getNombre();
    int cantidad = a -> getTotalBloquesUsados();

    asignador -> liberar(a);

    cout << endl;
    cout << "Archivo eliminado: " << nombre << endl;
    cout << "Bloques liberados: " << cantidad << endl;

    delete a;

    archivos.erase(archivos.begin() + pos);

    monitor -> registrarEliminacion();
}

void Simulador::mostrarTablaArchivos()
{
    cout << endl;
    cout << "========== ARCHIVOS ACTIVOS ==========" << endl;
    cout << "Cantidad de archivos: " << archivos.size() << endl;

    if (archivos.empty())
    {
        cout << "No hay archivos activos." << endl;
        return;
    }

    for (int i = 0; i < (int) archivos.size(); i++)
    {
        cout << "Nombre: " << archivos[i] -> getNombre() << " | ";

        archivos[i] -> mostrarInfo();

        int cantidad = archivos[i] -> getCantidadBloquesIndice();

        if (cantidad > 0)
        {
            cout << "Bloques índice: ";

            for (int j = 0; j < cantidad && j < 12; j++)
            {
                cout << archivos[i] -> getBloquesIndice()[j] << " ";
            }

            if (cantidad > 12)
            {
                cout << "...";
            }

            cout << endl;
        }
    }
}

void Simulador::iniciar()
{
    while (true)
    {
        sleep(1);

        this -> segundo++;

        if (segundo % SEGUNDOS_CREACION == 0)
        {
            if (!crearArchivo())
            {
                break;
            }
        }

        if (segundo >= SEGUNDO_INICIO_EVENTOS &&
            segundo % SEGUNDOS_EVENTOS == 0)
        {
            cout << endl;
           cout << "===== ELIMINACIÓN, ACCESO Y FRAGMENTACIÓN =====" << endl;
            cout << "Segundo: " << segundo << endl;

            eliminarArchivoAleatorio();

            monitor -> simularAcceso(archivos);

            monitor -> registrarFragmentacion();

            monitor -> mostrarEstado(segundo, (int) archivos.size());

            mostrarTablaArchivos();
        }
    }

    cout << endl;
    cout << "========== FIN DE LA SIMULACIÓN ==========" << endl;

    mostrarTablaArchivos();

    monitor -> mostrarEstadisticasFinales(segundo, motivoTermino);

    for (int i = 0; i < (int) archivos.size(); i++)
    {
        asignador -> liberar(archivos[i]);

        delete archivos[i];
    }

    archivos.clear();

    delete monitor;

    this -> monitor = nullptr;
}