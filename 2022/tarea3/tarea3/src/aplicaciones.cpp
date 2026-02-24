/* 5184474 */ // sustituiir con los 7 dígitos de la cédula

#include "../include/aplicaciones.h"

TCadena conCat(TCadena cad1, TCadena cad2)
{
  while (cad1 != NULL)
  {
    while (natInfo(primeroEnCadena(cad1)) < natInfo(primeroEnCadena(cadenaSiguiente(cad1))))
    {
      cad1 = cadenaSiguiente(cad1);
    }
    cad2 = insertarAlInicio(natInfo(primeroEnCadena(cad1)), realInfo(primeroEnCadena(cad1)), cad2);
    cad1 = removerDeCadena(natInfo(primeroEnCadena(cad1)), cad1);
  }
  return cad2;
}
TCadena linealizacion(TAbb abb)
{
  TCadena cad = crearCadena();
  if (abb != NULL)
  {
    if ((izquierdo(abb) == NULL) && (derecho(abb) == NULL))
      cad = insertarAlInicio(natInfo(raiz(abb)), realInfo(raiz(abb)), cad);
    else if ((izquierdo(abb) == NULL) && (derecho(abb) != NULL))
    {
      cad = conCat(cad, linealizacion(derecho(abb)));
      cad = insertarAlInicio(natInfo(raiz(abb)), realInfo(raiz(abb)), cad);
    }
    else if ((izquierdo(abb) != NULL) && (derecho(abb) == NULL))
    {
      cad = insertarAlInicio(natInfo(raiz(abb)), realInfo(raiz(abb)), cad);
      cad = conCat(linealizacion(izquierdo(abb)), cad);
    }
    else if ((izquierdo(abb) != NULL) && (derecho(abb) != NULL))
    {
      cad = conCat(cad, linealizacion(derecho(abb)));
      cad = insertarAlInicio(natInfo(raiz(abb)), realInfo(raiz(abb)), cad);
      cad = conCat(linealizacion(izquierdo(abb)), cad);
    }
  }
  return cad;
}

void imprimir(TAbb abb, int nivel)
{
  for (int i = 0; i < nivel; i++)
  {
    printf("-");
  }
  imprimirInfo(raiz(abb));
  printf("\n");
}
void imprimirAbbAux(TAbb abb, int nivel)
{
  if (abb != NULL)
  {
    if ((izquierdo(abb) == NULL) && (derecho(abb) == NULL))
    {
      imprimir(abb, nivel);
    }
    else if ((izquierdo(abb) == NULL) && (derecho(abb) != NULL))
    {
      imprimirAbbAux(derecho(abb), nivel + 1);
      imprimir(abb, nivel);
    }
    else if ((izquierdo(abb) != NULL) && (derecho(abb) == NULL))
    {
      imprimir(abb, nivel);
      imprimirAbbAux(izquierdo(abb), nivel + 1);
    }
    else if ((izquierdo(abb) != NULL) && (derecho(abb) != NULL))
    {
      imprimirAbbAux(derecho(abb), nivel + 1);
      imprimir(abb, nivel);
      imprimirAbbAux(izquierdo(abb), nivel + 1);
    }
  }
}
void imprimirAbb(TAbb abb)
{
  nat a = 0;
  imprimirAbbAux(abb, a);
}

int max(int x, int y)
{
  if (x > y)
    return x;
  else
    return y;
}
int altura(TAbb abb)
{
  if (abb == NULL)
    return 0;
  else
    return 1 + max(altura(derecho(abb)), altura(izquierdo(abb)));
}
bool esPerfecto(TAbb abb)
{
  if (abb != NULL)
  {
    if (((izquierdo(abb) == NULL) && (derecho(abb) == NULL)) || ((izquierdo(abb) != NULL) && (derecho(abb) != NULL)))
    {
      if ((izquierdo(abb) != NULL) && (derecho(abb) != NULL))
        return ((esPerfecto(izquierdo(abb)) && esPerfecto(derecho(abb))) && (altura(izquierdo(abb)) == (altura(derecho(abb)))));
      else
        return true;
    }
    else
      return false;
  }
  else
    return true;
}

TAbb menores(double limite, TAbb abb)
{
  if (abb != NULL)
  {
    TAbb izq = menores(limite, izquierdo(abb));
    TAbb der = menores(limite, derecho(abb));
    if (realInfo(raiz(abb)) < limite)
    {
      return consAbb(copiaInfo(raiz(abb)), izq, der);
    }
    else
    {
      if (izq != NULL)
      {
        TInfo copia = copiaInfo(mayorEnAbb(izq));
        izq = removerDeAbb(natInfo(mayorEnAbb(izq)), izq);
        return consAbb(copia, izq, der);
      }
      else if (der != NULL)
        return der;
      return NULL;
    }
  }
  else
    return NULL;
}

TIterador caminoAscendenteAux(nat clave, nat &k, TAbb abb, TIterador iter)
{
  if (natInfo(raiz(abb)) == clave)
  {
    agregarAIterador(natInfo(raiz(abb)), iter);
    k = k - 1;
  }
  else if (natInfo(raiz(abb)) > clave)
  {
    iter = caminoAscendenteAux(clave, k, izquierdo(abb), iter);
    if (k > 0)
    {
      agregarAIterador(natInfo(raiz(abb)), iter);
      k = k - 1;
    }
  }
  else if (natInfo(raiz(abb)) < clave)
  {
    iter = caminoAscendenteAux(clave, k, derecho(abb), iter);
    if (k > 0)
    {
      agregarAIterador(natInfo(raiz(abb)), iter);
      k = k - 1;
    }
  }
  return iter;
}
TIterador caminoAscendente(nat clave, nat k, TAbb abb)
{
  TIterador iter = crearIterador();
  if (k != 0)
  {
    iter = caminoAscendenteAux(clave, k, abb, iter);
  }
  return iter;
}

void imprimirPalabrasCortasAux(nat cont, nat k, TPalabras palabras, ArregloChars arreglo)
{
  if (cont <= k)
  {
    if (letra(palabras) == '\0')
    {
      arreglo[cont] = '\0';
      printf("%s\n", arreglo);
    }
    else
    {
      arreglo[cont] = letra(palabras);
      imprimirPalabrasCortasAux(cont + 1, k, subarboles(palabras), arreglo);
    }
    if (siguientes(palabras) != NULL)
      imprimirPalabrasCortasAux(cont, k, siguientes(palabras), arreglo);
  }
}
void imprimirPalabrasCortas(nat k, TPalabras palabras)
{
  if (subarboles(palabras) != NULL)
  {
    nat cont = 0;
    char arreglo[k + 1];
    imprimirPalabrasCortasAux(cont, k, subarboles(palabras), arreglo);
  }
}

TPalabras buscarFinPrefijo(ArregloChars prefijo, TPalabras palabras, nat pos)
{
  if (letra(palabras) == prefijo[pos])
  {
    if (prefijo[pos + 1] == '\0')
    {
      return palabras;
    }
    else
      return buscarFinPrefijo(prefijo, subarboles(palabras), pos + 1);
  }
  else if (siguientes(palabras) != NULL)
  {
    return buscarFinPrefijo(prefijo, siguientes(palabras), pos);
  }

  return NULL;
}
TPalabras buscarFinPrefijo(ArregloChars prefijo, TPalabras palabras)
{
  return buscarFinPrefijo(prefijo, subarboles(palabras), 0);
}
