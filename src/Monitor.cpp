#include "Monitor.h"
#include <cstdlib>
#include <iostream>

Monitor::Monitor(Disco * disco, Asignador * asignador)
{
	this -> disco = disco;
	this -> asignador = asignador;
	this -> archivosCreados = 0;
	this -> archivosEliminados = 0;
	this -> totalAccesos = 0;
	this -> cantidadBusquedas = 0;
	this -> sumaFragmentacion = 0;
	this -> maximaFragmentacion = 0;
	this -> cantidadMuestras = 0;
}

void Monitor::registrarCreacion()
{
	this -> archivosCreados++;
}

void Monitor::registrarEliminacion()
{
	this -> archivosEliminados++;
}

void Monitor::simularAcceso(vector <Archivo *> & archivos)
{
	if (archivos.empty())
	{
		return;
	}
	Archivo * archivo = archivos.at(rand() % (int) archivos.size());
	int posicion = rand() % archivo -> getTamanoKB();
	int accesos = 0;
	int bloqueFisico = this -> asignador -> buscarBloque(archivo, posicion, accesos);
	int bloqueLogico = this -> asignador -> calcularBloqueLogico(posicion);
	cout << "Acceso simulado: archivo " << archivo -> getNombre() << ", posicion logica " << posicion
		<< " KB -> bloque logico " << bloqueLogico << " -> bloque fisico " << bloqueFisico
		<< ", accesos: " << accesos << endl;
	this -> totalAccesos += accesos;
	this -> cantidadBusquedas++;
}

void Monitor::registrarFragmentacion()
{
	float fragmentacion = this -> disco -> calcularFragmentacionExterna();
	cout << "Fragmentacion externa: " << fragmentacion << "%"
		<< " (bloques libres: " << this -> disco -> getBloquesLibres()
		<< ", mayor espacio libre continuo: " << this -> disco -> mayorHuecoLibre()
		<< " bloques)" << endl;
	this -> historialFragmentacion.push_back(fragmentacion);
	this -> sumaFragmentacion += fragmentacion;
	this -> cantidadMuestras++;
	if (fragmentacion > this -> maximaFragmentacion)
	{
		this -> maximaFragmentacion = fragmentacion;
	}
}

void Monitor::mostrarEstado(int segundo, int cantidadArchivos)
{
	cout << "Segundo: " << segundo << ", archivos activos: " << cantidadArchivos
		<< ", utilizacion: " << this -> disco -> calcularUtilizacion() << "%" << endl;
}

void Monitor::mostrarEstadisticasFinales(int segundos, string motivo)
{
	cout << "Estadisticas finales" << endl;
	cout << "Motivo de termino: " << motivo << endl;
	cout << "Tiempo: " << segundos << " segundos" << endl;
	cout << "Utilizacion final: " << this -> disco -> calcularUtilizacion() << "%" << endl;
	cout << "Archivos creados: " << this -> archivosCreados << endl;
	cout << "Archivos eliminados: " << this -> archivosEliminados << endl;
	cout << "Archivos activos: " << this -> archivosCreados - this -> archivosEliminados << endl;
	cout << "Fragmentacion final: " << this -> disco -> calcularFragmentacionExterna() << "%" << endl;
	float promedioFragmentacion = 0;
	if (this -> cantidadMuestras > 0)
	{
		promedioFragmentacion = this -> sumaFragmentacion / this -> cantidadMuestras;
	}
	cout << "Fragmentacion promedio: " << promedioFragmentacion << "%" << endl;
	cout << "Fragmentacion maxima: " << this -> maximaFragmentacion << "%" << endl;
	cout << "Historial de fragmentacion:";
	if (this -> historialFragmentacion.empty())
	{
		cout << " sin muestras";
	}
	for (int i = 0; i < (int) this -> historialFragmentacion.size(); i++)
	{
		cout << " " << this -> historialFragmentacion.at(i) << "%";
	}
	cout << endl;
	float promedioAccesos = 0;
	if (this -> cantidadBusquedas > 0)
	{
		promedioAccesos = (float) this -> totalAccesos / this -> cantidadBusquedas;
	}
	cout << "Promedio de accesos: " << promedioAccesos << endl;
}
