#ifndef ASIGNADOR_H
#define ASIGNADOR_H
#include "Disco.h"
#include "Archivo.h"
class Asignador
{
	protected:
		Disco * disco;
	public:
		Asignador(Disco * disco);
		virtual ~Asignador() {}
		virtual string getNombre() = 0;
		// bloques totales que gasta un archivo (datos + punteros/índice)
		virtual int calcularBloquesNecesarios(int tamanoKB) = 0;
		// bloque lógico (0, 1, 2...) que contiene una posición lógica dada en KB
		virtual int calcularBloqueLogico(int posicionLogicaKB) = 0;
		// ocupa bloques y llena el Archivo. false si no hay espacio (sin ocupar nada)
		virtual bool asignar(Archivo * a) = 0;
		// devuelve el bloque FÍSICO de la posición lógica y deja en 'accesos' el costo
		virtual int buscarBloque(Archivo * a, int posicionLogicaKB, int & accesos) = 0;
		// común a los 3: libera datos e índice del archivo
		void liberar(Archivo * a);
};
#endif
