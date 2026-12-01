#include "AsignacionContigua.h"

AsignacionContigua::AsignacionContigua(Disco * disco) : Asignador(disco)
{

}

string AsignacionContigua::getNombre()
{
    return "contigua";
}

int AsignacionContigua::calcularBloquesNecesarios(int tamanoKB)
{

    int tb =  disco-> getTamanoBloqueKB();
    int x = tamanoKB / tb;

    if (tamanoKB % tb != 0)
    {
        x++;

    }

    return x;


}

int AsignacionContigua::calcularBloqueLogico(int posicionLogicaKB)
{

    int tb = disco ->getTamanoBloqueKB();
    int x = posicionLogicaKB/tb;
    return x;

}

bool AsignacionContigua::asignar(Archivo * a)
{
    int t = a ->getTamanoKB();
    int c = calcularBloquesNecesarios(t);
    int buscar = disco ->buscarHuecoContiguo(c);

    if(buscar == -1)
    {
        return false;
    }

    a -> setBloqueInicial(buscar);

    for (int i = 0; i < c;  i++)
    {
        int pos = buscar + i;
        disco -> ocupar(pos, a -> getId());
        a -> agregarBloque(pos);
    }

    return true;

}

int AsignacionContigua::buscarBloque(Archivo * a, int posicionLogicaKB, int & accesos)
{
    if (posicionLogicaKB < 0 || posicionLogicaKB >= a -> getTamanoKB())
    {
        accesos = 0;
        return -1;
    }

    int x = calcularBloqueLogico(posicionLogicaKB);
    int b = a ->getBloqueInicial();
    int pos = x+b;

    accesos = 1;
    return pos;


}


