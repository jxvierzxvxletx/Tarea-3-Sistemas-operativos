#include "Archivo.h"

Archivo::Archivo(int id, string nombre, int tamanoKB)
{
    this -> id = id;
    this -> nombre = nombre;
    this -> tamanoKB = tamanoKB;
    this -> bloqueInicial = -1;
}

int Archivo:: getId()
{
    int x = this -> id;
    return x;
}

string Archivo::getNombre()
{
    string x =  this -> nombre;
    return x;
}

int Archivo::getTamanoKB()
{

    int x = this -> tamanoKB;
    return x;
}

int Archivo::getBloqueInicial()
{
    int z  = this -> bloqueInicial;
    return z;
}
void Archivo::setBloqueInicial(int pos)
{
    this -> bloqueInicial = pos;
}

void Archivo::agregarBloque(int pos)
{
    bloques.push_back(pos);
}

void Archivo::agregarBloqueIndice(int pos)
{
    bloquesIndice.push_back(pos);
}

vector<int> & Archivo::getBloques()
{
    return bloques;

}

vector<int> & Archivo::getBloquesIndice()
{
    return bloquesIndice;

}
int Archivo::getCantidadBloques()
{
   int cb = bloques.size();
   return cb;
}

int Archivo::getCantidadBloquesIndice()
{
    int cbi = bloquesIndice.size();
    return cbi;
}

int Archivo::getTotalBloquesUsados()
{
    int cb = bloques.size();
    int cbi = bloquesIndice.size();
    int suma = cb + cbi;
    return suma;
}

void Archivo::mostrarInfo()
{
    int cantidad = this -> getCantidadBloques();

    cout << "ID: " << this -> id;
    cout << " | Tamano: " << this -> tamanoKB << " KB";
    cout << " | Bloques: ";

    for (int i = 0; i < cantidad && i < 12; i++)
    {
        cout << this -> bloques[i] << " ";
    }

    if (cantidad > 12)
    {
        cout << "...";
    }

    cout << endl;
}



