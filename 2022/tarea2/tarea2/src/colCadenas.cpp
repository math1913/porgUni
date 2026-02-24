/* 5184474 */ // sustituiir con los 7 dígitos de la cédula

#include "../include/colCadenas.h"

struct _rep_colCadenas
{
  TCadena arreglo[CANT_CADS];
};

TColCadenas crearColCadenas()
{
  TColCadenas lista = new _rep_colCadenas;
  for (int i = 0; i < CANT_CADS; i++)
  {
    lista->arreglo[i] = NULL;
  }
  return lista;
}

void liberarColCadenas(TColCadenas col)
{
  for (int i = 0; i < CANT_CADS; i++)
  {
    liberarCadena(col->arreglo[i]);
  }
  delete col;
}

TCadena cadenaDeColCadenas(nat pos, TColCadenas col)
{
  return col->arreglo[pos];
}

nat cantidadColCadenas(nat pos, TColCadenas col)
{
  return cantidadEnCadena(col->arreglo[pos]);
}

bool estaEnColCadenas(nat natural, nat pos, TColCadenas col)
{
  return estaEnCadena(natural, col->arreglo[pos]);
}

TColCadenas insertarEnColCadenas(nat natural, double real, nat pos, TColCadenas col)
{
  col->arreglo[pos] = insertarAlInicio(natural, real, col->arreglo[pos]);
  return col;
}

TInfo infoEnColCadenas(nat natural, nat pos, TColCadenas col)
{
  return infoCadena(natural, col->arreglo[pos]);
}

TColCadenas removerDeColCadenas(nat natural, nat pos, TColCadenas col)
{
  col->arreglo[pos] = removerDeCadena(natural, col->arreglo[pos]);
  return col;
}
