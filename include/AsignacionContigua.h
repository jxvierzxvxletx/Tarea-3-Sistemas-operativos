#ifndef ASIGNACIONCONTIGUA_H
#define ASIGNACIONCONTIGUA_H
#include "Asignador.h"
class AsignacionContigua : public Asignador
{
	public:
		AsignacionContigua(Disco * disco);
		string getNombre();
		int calcularBloquesNecesarios(int tamanoKB);
		int calcularBloqueLogico(int posicionLogicaKB);
		bool asignar(Archivo * a);
		int buscarBloque(Archivo * a, int posicionLogicaKB, int & accesos);
};
#endif
