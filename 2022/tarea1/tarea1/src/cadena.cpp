/* 5184474 */ // sustituiir con los 7 dígitos de la cédula

#include "../include/cadena.h"
#include "../include/info.h"

// los elementos se mantienen entre 0 y cantidad - 1, incluidos
struct _rep_cadena
{
  TInfo arreglo[L];
  int tope;
};

typedef _rep_cadena *TCadena;

TCadena crearCadena()
{
  TCadena lista = new _rep_cadena;
  (*lista).tope = 0;
  return lista;
}

/* en siguientes tareas
void liberarCadena(TCadena cad) {
}
*/

nat cantidadEnCadena(TCadena cad)
{

  return (*cad).tope;
}

bool estaEnCadena(nat natural, TCadena cad)
{
  int i = 0;
  while ((i < (*cad).tope) && (natInfo((*cad).arreglo[i]) != natural))
  {
    i++;
  }
  return (i < (*cad).tope);
}

TCadena insertarAlInicio(nat natural, double real, TCadena cad)
{
  TInfo elem = crearInfo(natural, real);
  if ((*cad).tope != 0)
  {
    int i = ((*cad).tope - 1);
    while (i >= 0)
    {
      (*cad).arreglo[i + 1] = (*cad).arreglo[i];
      i--;
    }
  }
  (*cad).tope++;
  (*cad).arreglo[0] = elem;
  elem = NULL;
  return cad;
}

TInfo infoCadena(nat natural, TCadena cad)
{
  int i = 0;
  while (natInfo((*cad).arreglo[i]) != natural)
  {
    i++;
  }
  return ((*cad).arreglo[i]);
}

TCadena removerDeCadena(nat natural, TCadena cad)
{
  int i = 0;
  while (natInfo((*cad).arreglo[i]) != natural)
  {
    i++;
  }
  int j = i;
  while (j < (*cad).tope - 1)
  {
    (*cad).arreglo[j] = (*cad).arreglo[j + 1];
    j++;
  }
  ((*cad).tope)--;
  return cad;
}

void imprimirCadena(TCadena cad)
{
  if (cantidadEnCadena(cad) == 0)
  {
    printf("\n");
  }
  else
  {
    for (int i = 0; i < ((*cad).tope); i++)
    {
      imprimirInfo((*cad).arreglo[i]);
    }
    printf("\n");
  }
}