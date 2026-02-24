/* 5184474 */ // sustituiir con los 7 dígitos de la cédula

#include "../include/aplicaciones.h"
#include "../include/colCadenas.h"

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
bool esHojaONull(TAbb abb)
{
  bool res = true;
  if (abb != NULL)
    res = ((derecho(abb) == NULL) && (izquierdo(abb) == NULL));
  return res;
}
bool esAvl(TAbb abb)
{
  bool res = true;
  if (!esHojaONull(abb))
  {
    if ((izquierdo(abb) == NULL) && (derecho(abb) != NULL))
      res = esHojaONull(derecho(abb));
    else if ((izquierdo(abb) != NULL) && (derecho(abb) == NULL))
      res = esHojaONull(izquierdo(abb));
    else
    {
      int dif = altura(izquierdo(abb)) - altura(derecho(abb));
      res = (esAvl(derecho(abb)) && esAvl(izquierdo(abb)) && ((dif == -1) || (dif == 0) || (dif == 1)));
    }
  }
  return res;
}

nat n(nat h)
{
  if (h >= 3)
    return (1 + n(h - 1) + n(h - 2));
  else if (h == 2)
    return 2;
  else
    return 1;
}
nat Raiz(nat h)
{
  if (h == 1)
    return 1;
  else
    return n(h - 1) + 1;
}
TAbb avlMinAux(nat h, nat incremento)
{
  if (h == 1)
    return consAbb(crearInfo(1 + incremento, 0), NULL, NULL);
  else if (h == 2)
  {
    TAbb izq = consAbb(crearInfo(1 + incremento, 0), NULL, NULL);
    return consAbb(crearInfo(2 + incremento, 0), izq, NULL);
  }
  else
    return consAbb(crearInfo(Raiz(h) + incremento, 0), avlMinAux(h - 1, incremento), avlMinAux(h - 2, Raiz(h) + incremento));
}
TAbb avlMin(nat h)
{
  return avlMinAux(h, 0);
}

TCadena filtradaOrdenada(TCadena cad, TIterador it)
{
  TCadena res = crearCadena();
  reiniciarIterador(it);
  if (estaDefinidaActual(it) && (cad != NULL))
  {
    nat cont = 0;
    while (estaDefinidaActual(it))
    {
      cont = cont + 1;
      avanzarIterador(it);
    }
    TColCadenas datos = crearColCadenas(cont);
    TCadena prim = cad;
    do
    {
      nat resto = (natInfo(primeroEnCadena(cad))) % cont;
      datos = insertarEnColCadenas(natInfo(primeroEnCadena(cad)), realInfo(primeroEnCadena(cad)), resto, datos);
      cad = cadenaSiguiente(cad);
    } while (cad != prim);
    reiniciarIterador(it);
    while (estaDefinidaActual(it) || (datos == NULL))
    {
      nat valor = actualEnIterador(it);
      nat indice = valor % cont;
      bool esta = estaEnColCadenas(valor, indice, datos);
      bool estaba = esta;
      double r = 0;
      while (esta)
      {
        TInfo aAgregar = copiaInfo(infoEnColCadenas(valor, indice, datos));
        r = r + realInfo(aAgregar);
        datos = removerDeColCadenas(valor, indice, datos);
        liberarInfo(aAgregar);
        esta = estaEnColCadenas(valor, indice, datos);
      }
      if (estaba)
        res = insertarAlFinal(valor, r, res);
      avanzarIterador(it);
    }
    liberarColCadenas(datos);
  }
  return res;
}

bool estaOrdenada(TCadena cad)
{
  bool r = true;
  TCadena primero = cad;
  while (r && (cadenaSiguiente(cad)) != primero)
  {
    r = r && (natInfo(primeroEnCadena(cad)) < natInfo(primeroEnCadena(cadenaSiguiente(cad))));
    cad = cadenaSiguiente(cad);
  }
  return r;
}

TCadena mezclaCadenas(TCadena cad1, TCadena cad2)
{
  nat cant1 = cantidadEnCadena(cad1);
  nat cant2 = cantidadEnCadena(cad2);
  if ((cant1 == 0) || (cant2 == 0))
    if (cant1 != 0)
      return copiaCadena(cad1);
    else
      return copiaCadena(cad2);
  else
  {
    TCadena res = crearCadena();
    TCadena aux1 = cad1;
    TCadena aux2 = cad2;
    nat pos1 = 0;
    nat pos2 = 0;
    while ((pos1 < cant1) && (pos2 < cant2))
      if (natInfo(primeroEnCadena(aux1)) <= natInfo(primeroEnCadena(aux2)))
      {
        res = insertarAlFinal(natInfo(primeroEnCadena(aux1)), realInfo(primeroEnCadena(aux1)), res);
        if (natInfo(primeroEnCadena(aux1)) == natInfo(primeroEnCadena(aux2)))
        {
          aux2 = cadenaSiguiente(aux2);
          pos2++;
        }
        aux1 = cadenaSiguiente(aux1);
        pos1++;
      }
      else
      {
        res = insertarAlFinal(natInfo(primeroEnCadena(aux2)), realInfo(primeroEnCadena(aux2)), res);
        aux2 = cadenaSiguiente(aux2);
        pos2++;
      }
    if ((pos1 < cant1) || (pos2 < cant2))
    {
      while (pos2 < cant2)
      {
        res = insertarAlFinal(natInfo(primeroEnCadena(aux2)), realInfo(primeroEnCadena(aux2)), res);
        aux2 = cadenaSiguiente(aux2);
        pos2++;
      }
      while (pos1 < cant1)
      {
        res = insertarAlFinal(natInfo(primeroEnCadena(aux1)), realInfo(primeroEnCadena(aux1)), res);
        aux1 = cadenaSiguiente(aux1);
        pos1++;
      }
    }
    return res;
  }
}

TAbb crearBalanceadoAux(TInfo *arreglo, int inicio, int fin)
{
  if (inicio == fin)
    return consAbb(copiaInfo(arreglo[inicio]), NULL, NULL);
  else if (inicio < fin)
  {
    int mid = (inicio + fin) / 2;
    TAbb der = crearBalanceadoAux(arreglo, mid + 1, fin);
    TAbb izq = crearBalanceadoAux(arreglo, inicio, mid - 1);
    return consAbb(copiaInfo(arreglo[mid]), izq, der);
  }
  else
    return NULL;
}
TAbb crearBalanceado(TInfo *arreglo, nat n)
{
  if (n != 0)
    return crearBalanceadoAux(arreglo, 0, n - 1);
  else
    return NULL;
}

TAbb unionAbbs(TAbb abb1, TAbb abb2)
{
  TAbb res = crearAbb();
  if ((abb1 != NULL) || (abb2 != NULL))
  {
    TCadena cad1 = linealizacion(abb1);
    TCadena cad2 = linealizacion(abb2);
    TCadena mezcla = mezclaCadenas(cad1, cad2);
    int cant = cantidadEnCadena(mezcla);
    TInfo *arreglo = new TInfo[cant];
    for (int i = 0; i < cant; i++)
    {
      arreglo[i] = copiaInfo(primeroEnCadena(mezcla));
      mezcla = cadenaSiguiente(mezcla);
    }
    res = crearBalanceado(arreglo, cant);
    liberarCadena(mezcla);
    liberarCadena(cad1);
    liberarCadena(cad2);
    for (int j = 0; j < cant; j++)
      liberarInfo(arreglo[j]);
    delete[] arreglo;
  }
  return res;
}

TCola ordenadaPorModulo(nat p, TCadena cad)
{
  TCola res = crearCola();
  if (cad != NULL)
  {
    nat cant = cantidadEnCadena(cad);
    TCadena revcad = crearCadena();
    for (nat i = 0; i < cant; i++)
    {
      revcad = insertarAlInicio(natInfo(primeroEnCadena(cad)), realInfo(primeroEnCadena(cad)), revcad);
      cad = cadenaSiguiente(cad);
    }
    TColCadenas datos = crearColCadenas(p);
    for (nat j = 0; j < cant; j++)
    {
      nat r = (natInfo(primeroEnCadena(revcad))) % p;
      datos = insertarEnColCadenas(natInfo(primeroEnCadena(revcad)), realInfo(primeroEnCadena(revcad)), r, datos);
      revcad = cadenaSiguiente(revcad);
    }
    for (nat k = 0; k <= p - 1; k++)
    {
      TCadena subcad = cadenaDeColCadenas(k, datos);
      nat cant2 = cantidadEnCadena(subcad);
      for (nat g = 0; g < cant2; g++)
      {
        res = encolar(primeroEnCadena(subcad), res);
        subcad = cadenaSiguiente(subcad);
      }
    }
    liberarCadena(revcad);
    liberarColCadenas(datos);
  }
  return res;
}

TPila menoresQueElResto(TCadena cad, nat cantidad)
{
  TPila res = crearPila();
  if (cad != NULL)
  {
    TCadena primero = cad;
    TCadena aux = cad;
    for (nat i = 0; i < cantidad; i++)
    {
      nat valor = natInfo(primeroEnCadena(aux));
      cad = cadenaSiguiente(aux);
      while ((valor < natInfo(primeroEnCadena(cad))) && (cad != primero))
        cad = cadenaSiguiente(cad);
      if (cad == primero)
        res = apilar(primeroEnCadena(aux), res);
      aux = cadenaSiguiente(aux);
    }
  }
  return res;
}

void linealizacionAux(TAbb abb, TCadena &cad)
{
  if (abb != NULL)
  {
    if ((izquierdo(abb) == NULL) && (derecho(abb) == NULL))
      cad = insertarAlInicio(natInfo(raiz(abb)), realInfo(raiz(abb)), cad);
    else
    {
      linealizacionAux(derecho(abb), cad);
      cad = insertarAlInicio(natInfo(raiz(abb)), realInfo(raiz(abb)), cad);
      linealizacionAux(izquierdo(abb), cad);
    }
  }
}
TCadena linealizacion(TAbb abb)
{
  TCadena cad = crearCadena();
  linealizacionAux(abb, cad);
  return cad;
}

void imprimir(TAbb abb, int nivel)
{
  for (int i = 0; i < nivel; i++)
    printf("-");
  imprimirInfo(raiz(abb));
  printf("\n");
}
void imprimirAbbAux(TAbb abb, int nivel)
{
  if (abb != NULL)
  {
    if ((izquierdo(abb) == NULL) && (derecho(abb) == NULL))
      imprimir(abb, nivel);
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

bool esPerfecto(TAbb abb)
{
  if (abb != NULL)
    if (((izquierdo(abb) == NULL) && (derecho(abb) == NULL)) || ((izquierdo(abb) != NULL) && (derecho(abb) != NULL)))
      if ((izquierdo(abb) != NULL) && (derecho(abb) != NULL))
        return ((esPerfecto(izquierdo(abb)) && esPerfecto(derecho(abb))) && (altura(izquierdo(abb)) == (altura(derecho(abb)))));
      else
        return true;
    else
      return false;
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
      return consAbb(copiaInfo(raiz(abb)), izq, der);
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
    iter = caminoAscendenteAux(clave, k, abb, iter);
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
    if (prefijo[pos + 1] == '\0')
      return palabras;
    else
      return buscarFinPrefijo(prefijo, subarboles(palabras), pos + 1);
  else if (siguientes(palabras) != NULL)
    return buscarFinPrefijo(prefijo, siguientes(palabras), pos);
  return NULL;
}
TPalabras buscarFinPrefijo(ArregloChars prefijo, TPalabras palabras)
{
  return buscarFinPrefijo(prefijo, subarboles(palabras), 0);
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
