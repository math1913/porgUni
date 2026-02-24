/* 5184474 */ // sustituiir con los 7 dígitos de la cédula

#include "../include/colCadenas.h"

struct _rep_colCadenas
{
  nat tope;
  TCadena *arreglo;
};

TColCadenas crearColCadenas(nat tamanio)
{
  TColCadenas lista = new _rep_colCadenas;
  lista->arreglo = new TCadena[tamanio];
  lista->tope = tamanio;
  for (nat i = 0; i < tamanio; i++)
  {
    lista->arreglo[i] = NULL;
  }
  return lista;
}

void liberarColCadenas(TColCadenas col)
{
  for (nat i = 0; i < col->tope; i++)
  {
    liberarCadena(col->arreglo[i]);
  }
  delete[] col->arreglo;
  delete col;
}

nat tamanioColCadenas(TColCadenas col)
{
  return col->tope;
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
