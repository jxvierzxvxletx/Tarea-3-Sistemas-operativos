#ifndef ARCHIVO_H
#define ARCHIVO_H
#include <iostream>
#include <string>
#include <vector>
using namespace std;
class Archivo
{
	private:
		int id;
		string nombre;
		int tamanoKB;
		int bloqueInicial;              // -1 si no corresponde
		vector <int> bloques;           // bloques de DATOS, en orden lógico
		vector <int> bloquesIndice;     // solo indexada
	public:
		Archivo(int id, string nombre, int tamanoKB);
		int getId();
		string getNombre();
		int getTamanoKB();
		int getBloqueInicial();
		void setBloqueInicial(int pos);
		void agregarBloque(int pos);
		void agregarBloqueIndice(int pos);
		vector <int> & getBloques();
		vector <int> & getBloquesIndice();
		int getCantidadBloques();           // solo datos
		int getCantidadBloquesIndice();
		int getTotalBloquesUsados();        // datos + índice
		void mostrarInfo();                 // compacto: id, tamaño y bloques (máx. 12 y luego ...)
};
#endif
