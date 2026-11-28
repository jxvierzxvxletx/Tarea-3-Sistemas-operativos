#ifndef MONITOR_H
#define MONITOR_H
#include <vector>
#include <string>
#include "Asignador.h"
using namespace std;
class Monitor
{
	private:
		Disco * disco;
		Asignador * asignador;
		int archivosCreados;
		int archivosEliminados;
		int totalAccesos;
		int cantidadBusquedas;
		float sumaFragmentacion;
		float maximaFragmentacion;
		vector <float> historialFragmentacion;   // un valor por evento periódico
		int cantidadMuestras;
	public:
		Monitor(Disco * disco, Asignador * asignador);
		void registrarCreacion();
		void registrarEliminacion();
		void simularAcceso(vector <Archivo *> & archivos);
		void registrarFragmentacion();
		void mostrarEstado(int segundo, int cantidadArchivos);
		void mostrarEstadisticasFinales(int segundos, string motivo);
};
#endif
