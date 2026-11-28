#include "AsignacionIndexada.h"
#include "Constantes.h"

AsignacionIndexada::AsignacionIndexada(Disco * disco) : Asignador(disco)
{
}

string AsignacionIndexada::getNombre()
{
	return "indexada";
}

int AsignacionIndexada::calcularBloquesNecesarios(int tamanoKB)
{
	int tamanoBloque = this -> disco -> getTamanoBloqueKB();
	int punterosPorIndice = this -> disco -> getTamanoBloqueBytes() / TAM_PUNTERO;
	int datos = (tamanoKB + tamanoBloque - 1) / tamanoBloque;
	int indices = (datos + punterosPorIndice - 1) / punterosPorIndice;
	return datos + indices;
}

int AsignacionIndexada::calcularBloqueLogico(int posicionLogicaKB)
{
	return posicionLogicaKB / this -> disco -> getTamanoBloqueKB();
}

bool AsignacionIndexada::asignar(Archivo * a)
{
	int tamanoBloque = this -> disco -> getTamanoBloqueKB();
	int punterosPorIndice = this -> disco -> getTamanoBloqueBytes() / TAM_PUNTERO;
	int datos = (a -> getTamanoKB() + tamanoBloque - 1) / tamanoBloque;
	int indices = (datos + punterosPorIndice - 1) / punterosPorIndice;
	if (this -> disco -> getBloquesLibres() < datos + indices)
	{
		return false;
	}

	int asignados = 0;
	for (int i = 0; i < this -> disco -> getTotalBloques() && asignados < datos + indices; i++)
	{
		if (this -> disco -> estaLibre(i))
		{
			this -> disco -> ocupar(i, a -> getId());
			if (asignados < indices)
			{
				a -> agregarBloqueIndice(i);
			}
			else
			{
				a -> agregarBloque(i);
			}
			asignados++;
		}
	}
	return true;
}

int AsignacionIndexada::buscarBloque(Archivo * a, int posicionLogicaKB, int & accesos)
{
	int bloqueLogico = this -> calcularBloqueLogico(posicionLogicaKB);
	int punterosPorIndice = this -> disco -> getTamanoBloqueBytes() / TAM_PUNTERO;
	accesos = bloqueLogico / punterosPorIndice + 2;
	return a -> getBloques().at(bloqueLogico);
}
