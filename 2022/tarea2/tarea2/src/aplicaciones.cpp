/* 5184474 */ // sustituiir con los 7 dígitos de la cédul
#include "../include/aplicaciones.h"
#include "../include/cadena.h"
#include "../include/iterador.h"

TCadena insertarAlFinal(nat natural, double real, TCadena cad)
{
  TCadena aux = cad;
  if (cad == NULL)
    cad = insertarAlInicio(natural, real, cad);
  else
    aux = insertarAlInicio(natural, real, aux);
  return cad;
}

TCadena removerPrimero(TCadena cad)
{
  cad = removerDeCadena(natInfo(primeroEnCadena(cad)), cad);
  return cad;
}

TCadena copiaCadena(TCadena cad)
{
  TCadena copia = crearCadena();
  if (cantidadEnCadena(cad) != 0)
  {
    TCadena aux = cadenaSiguiente(cad);
    TInfo elem;
    if (cad != cadenaSiguiente(cad))
    {
      while (cad != aux)
      {
        elem = copiaInfo(primeroEnCadena(aux));
        copia = insertarAlFinal(natInfo(elem), realInfo(elem), copia);
        aux = cadenaSiguiente(aux);
        liberarInfo(elem);
      }
    }
    elem = copiaInfo(primeroEnCadena(cad));
    copia = insertarAlInicio(natInfo(elem), realInfo(elem), copia);
    liberarInfo(elem);
  }
  return copia;
}

void auxIt(nat elem, TIterador iter, TIterador &copia)
{
  if (estaDefinidaActual(iter))
  {
    elem = actualEnIterador(iter);
    avanzarIterador(iter);
    auxIt(elem, iter, copia);
    agregarAIterador(elem, copia);
  }
}

TIterador reversoDeIterador(TIterador iter)
{
  reiniciarIterador(iter);
  TIterador copia = crearIterador();
  nat elem = 0;
  auxIt(elem, iter, copia);
  return copia;
}