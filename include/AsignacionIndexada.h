#ifndef ASIGNACIONINDEXADA_H
#define ASIGNACIONINDEXADA_H
#include "Asignador.h"
class AsignacionIndexada : public Asignador
{
	public:
		AsignacionIndexada(Disco * disco);
		string getNombre();
		int calcularBloquesNecesarios(int tamanoKB);
		int calcularBloqueLogico(int posicionLogicaKB);
		bool asignar(Archivo * a);
		int buscarBloque(Archivo * a, int posicionLogicaKB, int & accesos);
};
#endif
