#include "Asignador.h"
#include "Disco.h"

Asignador::Asignador(Disco * disco)
{
    this -> disco = disco;

}

void Asignador::liberar(Archivo * a)
{

    for (int i = 0 ; i < a ->getCantidadBloques(); i++ )
    {
         int pos = a -> getBloques()[i];
            disco -> liberar(pos);

        
    }

    for (int j = 0; j < a ->getCantidadBloquesIndice(); j++)
        {
            int pos = a -> getBloquesIndice()[j];
            disco -> liberar(pos);
            

        }

    


}