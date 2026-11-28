#ifndef ASIGNACIONENLAZADA_H
#define ASIGNACIONENLAZADA_H
#include "Asignador.h"
class AsignacionEnlazada : public Asignador
{
	public:
		AsignacionEnlazada(Disco * disco);
		string getNombre();
		int calcularBloquesNecesarios(int tamanoKB);
		int calcularBloqueLogico(int posicionLogicaKB);
		bool asignar(Archivo * a);
		int buscarBloque(Archivo * a, int posicionLogicaKB, int & accesos);
};
#endif
