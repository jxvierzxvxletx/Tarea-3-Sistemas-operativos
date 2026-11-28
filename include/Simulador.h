#ifndef SIMULADOR_H
#define SIMULADOR_H
#include <vector>
#include "Monitor.h"
using namespace std;
class Simulador
{
	private:
		Disco * disco;
		Asignador * asignador;
		Monitor * monitor;
		vector <Archivo *> archivos;     // archivos activos
		int minKB;
		int maxKB;
		int siguienteId;
		int segundo;
		string motivoTermino;
	public:
		Simulador(Disco * disco, Asignador * asignador, int minKB, int maxKB);
		int generarTamanoAleatorio();
		bool crearArchivo();             // false si no se pudo asignar (fin)
		void eliminarArchivoAleatorio();
		void mostrarTablaArchivos();       // seguimiento: bloques de cada archivo activo
		void iniciar();                  // ciclo principal
};
#endif
