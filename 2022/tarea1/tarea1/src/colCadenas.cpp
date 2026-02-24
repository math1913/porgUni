/* 5184474 */ // sustituiir con los 7 dígitos de la cédula

#include "../include/colCadenas.h"
#include "../include/cadena.h"

struct _rep_colCadenas
{
  TCadena arreglo2[CANT_CADS];
};

TColCadenas crearColCadenas()
{
  TColCadenas lista2 = new _rep_colCadenas;
  for (int i = 0; i < CANT_CADS; i++)
  {
    (*lista2).arreglo2[i] = crearCadena();
  }
  return lista2;
}

/* en siguientes tareas
void liberarColCadenas(TColCadenas col) {
}
*/
nat cantidadColCadenas(nat pos, TColCadenas col)
{
  return cantidadEnCadena((*col).arreglo2[pos]);
}

bool estaEnColCadenas(nat natural, nat pos, TColCadenas col)
{
  return estaEnCadena(natural, (*col).arreglo2[pos]);
}

TColCadenas insertarEnColCadenas(nat natural, double real, nat pos, TColCadenas col)
{
  (*col).arreglo2[pos] = insertarAlInicio(natural, real, (*col).arreglo2[pos]);
  return col;
}

TInfo infoEnColCadenas(nat natural, nat pos, TColCadenas col)
{
  return infoCadena(natural, (*col).arreglo2[pos]);
}

TColCadenas removerDeColCadenas(nat natural, nat pos, TColCadenas col)
{
  (*col).arreglo2[pos] = removerDeCadena(natural, (*col).arreglo2[pos]);
  return col;
}
