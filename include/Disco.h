#ifndef DISCO_H
#define DISCO_H
#include <iostream>
#include <vector>
#include "Constantes.h"
using namespace std;
class Disco
{
	private:
		int tamanoMB;
		int tamanoBloqueKB;
		int totalBloques;
		int bloquesLibres;
		vector <int> bloques;           // LIBRE (-1) o el id del archivo dueño
	public:
		Disco(int tamanoMB, int tamanoBloqueKB);
		int getTamanoMB();
		int getTamanoBloqueKB();
		int getTamanoBloqueBytes();
		int getTotalBloques();
		int getBloquesLibres();
		int getBloquesOcupados();
		bool estaLibre(int pos);
		int getDuenoBloque(int pos);
		bool ocupar(int pos, int idArchivo);    // false si ya estaba ocupado
		void liberar(int pos);
		int buscarHuecoContiguo(int cantidad);  // primer ajuste; -1 si no hay
		int mayorHuecoLibre();
		float calcularFragmentacionExterna();   // en %
		float calcularUtilizacion();            // en %
		void mostrarResumen();                  // MB, KB por bloque y total de bloques
		void mostrarMapa();                     // un carácter por bloque: . libre, A..Z dueño
};
#endif
