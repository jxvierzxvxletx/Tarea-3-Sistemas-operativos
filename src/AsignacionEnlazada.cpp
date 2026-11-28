#include "AsignacionEnlazada.h"
#include "Constantes.h"

AsignacionEnlazada::AsignacionEnlazada(Disco * disco) : Asignador(disco)
{
}

string AsignacionEnlazada::getNombre()
{
	return "enlazada";
}

int AsignacionEnlazada::calcularBloquesNecesarios(int tamanoKB)
{
	long long bytesUtiles = this -> disco -> getTamanoBloqueBytes() - TAM_PUNTERO;
	long long bytesArchivo = (long long) tamanoKB * 1024;
	return (int) ((bytesArchivo + bytesUtiles - 1) / bytesUtiles);
}

int AsignacionEnlazada::calcularBloqueLogico(int posicionLogicaKB)
{
	int bytesUtiles = this -> disco -> getTamanoBloqueBytes() - TAM_PUNTERO;
	return (int) (((long long) posicionLogicaKB * 1024) / bytesUtiles);
}

bool AsignacionEnlazada::asignar(Archivo * a)
{
	int necesarios = this -> calcularBloquesNecesarios(a -> getTamanoKB());
	if (this -> disco -> getBloquesLibres() < necesarios)
	{
		return false;
	}

	int asignados = 0;
	for (int i = 0; i < this -> disco -> getTotalBloques() && asignados < necesarios; i++)
	{
		if (this -> disco -> estaLibre(i))
		{
			this -> disco -> ocupar(i, a -> getId());
			a -> agregarBloque(i);
			if (asignados == 0)
			{
				a -> setBloqueInicial(i);
			}
			asignados++;
		}
	}
	return true;
}

int AsignacionEnlazada::buscarBloque(Archivo * a, int posicionLogicaKB, int & accesos)
{
	int bloqueLogico = this -> calcularBloqueLogico(posicionLogicaKB);
	accesos = bloqueLogico + 1;
	return a -> getBloques().at(bloqueLogico);
}
