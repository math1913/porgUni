/* 5184474 */ // sustituiir con los 7 dígitos de la cédula

#include "../include/mapping.h"
#include "../include/cadena.h"

struct _rep_mapping
{
    nat tope;
    nat cant;
    TCadena *arreglo;
};

TMapping crearMap(nat M)
{
    TMapping lista = new _rep_mapping;
    lista->arreglo = new TCadena[M];
    lista->tope = M;
    lista->cant = 0;
    for (nat i = 0; i < M; i++)
    {
        lista->arreglo[i] = NULL;
    }
    return lista;
}

void liberarMap(TMapping map)
{
    for (nat i = 0; i < map->tope; i++)
        liberarCadena(map->arreglo[i]);
    delete[] map->arreglo;
    delete map;
}

TMapping asociarEnMap(nat clave, double valor, TMapping map)
{
    nat pos = clave % map->tope;
    map->arreglo[pos] = insertarAlInicio(clave, valor, map->arreglo[pos]);
    map->cant = map->cant + 1;
    return map;
}

TMapping desasociarEnMap(nat clave, TMapping map)
{
    nat pos = clave % map->tope;
    map->arreglo[pos] = removerDeCadena(clave, map->arreglo[pos]);
    map->cant = map->cant - 1;
    return map;
}

bool esClaveEnMap(nat clave, TMapping map)
{
    nat pos = clave % map->tope;
    return estaEnCadena(clave, map->arreglo[pos]);
}

double valorEnMap(nat clave, TMapping map)
{
    nat pos = clave % map->tope;
    return realInfo(infoCadena(clave, map->arreglo[pos]));
}

bool estaLlenoMap(TMapping map)
{
    return (map->cant == map->tope);
}
