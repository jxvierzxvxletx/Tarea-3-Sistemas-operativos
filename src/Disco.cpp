#include "Disco.h"
#include "Constantes.h"

Disco::Disco(int tamanoMB, int tamanoBloqueKB)
{
    this-> tamanoMB = tamanoMB;
    this -> tamanoBloqueKB = tamanoBloqueKB;
    this -> totalBloques = (tamanoMB * 1024) / tamanoBloqueKB;
    this -> bloquesLibres = totalBloques;
    this -> bloques.resize(totalBloques, LIBRE);


}
int Disco::getTamanoMB()
{
    int x = this -> tamanoMB;
    return x;
}


int Disco::getTamanoBloqueKB()
{
    int x = this -> tamanoBloqueKB;
    return x;


}
int Disco::getTamanoBloqueBytes()
{
    int x = this -> tamanoBloqueKB * 1024;
    return x;


}

int Disco::getTotalBloques()
{
    int x = this -> totalBloques;
    return x;

}

int Disco::getBloquesLibres()
{
    int x = this -> bloquesLibres;
    return x;

}

int Disco::getBloquesOcupados()
{
    int total = this -> totalBloques - this -> bloquesLibres;
    return total;

}


bool Disco::estaLibre(int pos)
{
    if  (pos < 0 || pos >= totalBloques)
    {
        return false;
    }
    
    if (bloques[pos] == LIBRE)
    {
       return true;
    }

    return false;
  

}

int Disco::getDuenoBloque(int pos)
{

    if(pos < 0 || pos >= totalBloques)
    {
        return LIBRE;
    }

    return bloques[pos];


}

bool Disco::ocupar(int pos, int idArchivo)
{
     if (!estaLibre(pos))
    {
       return false;
    }

    bloques[pos]= idArchivo;
bloquesLibres --;
    return true;

}

void Disco::liberar(int pos)
{
   if(pos < 0 || pos >= totalBloques)
    {
       return;
    }
      if ( bloques[pos] == LIBRE)
    {
       return;

    }

    bloques[pos]=-1;
    bloquesLibres++;



}

int Disco::buscarHuecoContiguo(int cantidad)
{
    int cont = 0;

    for (int i = 0; i < totalBloques; i++)
    {
        if (bloques[i] == -1)
        {
           
            cont ++;

            if (cont == cantidad)
            {
                  return i - cantidad + 1;
            }
        }
        else if (bloques[i] != -1)
        {
            cont = 0;




        }
    }

    return -1;
}
int Disco::mayorHuecoLibre()
{
    int cont = 0;
    int mayor = 0;

    for (int i= 0; i < totalBloques; i++)
    {
        if(bloques[i] == -1)
        {
            cont ++;
        
        if ( cont > mayor)
        {
            mayor = cont;
        }
        }
        else if (bloques[i] != -1)
        {
            cont = 0;

        }

    }

    return mayor;


}

float Disco::calcularFragmentacionExterna()
{
    
    float a = mayorHuecoLibre();
    float b = getBloquesLibres();

    if(b == 0)
    {
        return 0;
    }

    float fra = (1-(a/b))*100;
    return fra;

}
float Disco::calcularUtilizacion()
{

    
    float x = getBloquesOcupados();
    float z = getTotalBloques();

    if(z== 0)
    {
        return 0;
    }

    float u =(x/z)*100;
    return u;

}

void Disco::mostrarResumen()
{
    cout << "Tamaño del disco: " << tamanoMB << " MB" << endl;
    cout << "Tamaño del bloque: " << tamanoBloqueKB << " KB" << endl;
    cout << "Bloques totales: " << totalBloques << endl;
    cout << "Bloques libres: " << bloquesLibres << endl;
    cout << "Bloques ocupados: " << getBloquesOcupados() << endl;
    cout << "Utilizacion: " << calcularUtilizacion() << "%" << endl;
    cout << "Fragmentacion externa: " << calcularFragmentacionExterna() << "%" << endl;
}

void Disco::mostrarMapa()
{
    if (totalBloques > 2048)
    {
        cout << "El mapa no se muestra porque el disco tiene mas de 2048 bloques." << endl;
        return;
    }

    for (int i = 0; i < totalBloques; i++)
    {
        if (estaLibre(i))
        {
            cout << ".";
        }
        else
        {
            char letra = 'A' + (bloques[i] % 26);
            cout << letra;
        }
        if ((i + 1) % 64 == 0)
        {
            cout << endl;
        }
    }

    if (totalBloques % 64 != 0)
    {
        cout << endl;
    }
}
