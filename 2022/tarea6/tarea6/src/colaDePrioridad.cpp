/* 5184474 */ // sustituiir con los 7 dígitos de la cédula

#include "../include/colaDePrioridad.h"
#include "../include/info.h"

struct _rep_colaDePrioridad
{
  TInfo *heap;
  nat tope;
  nat *posiciones;
  nat max;
  bool mM;
};

TColaDePrioridad crearCP(nat N)
{
  TColaDePrioridad cp = new _rep_colaDePrioridad;
  cp->heap = new TInfo[N + 1];
  cp->tope = 0;
  cp->max = N;
  cp->mM = true;
  for (nat i = 0; i <= N; i++)
    cp->heap[i] = NULL;
  cp->posiciones = new nat[N + 1];
  for (nat i = 0; i <= N; i++)
    cp->posiciones[i] = 0;
  return cp;
}

void swap(nat a, nat b, TColaDePrioridad cp)
{
  TInfo aux = cp->heap[a];
  cp->heap[a] = cp->heap[b];
  cp->posiciones[natInfo(cp->heap[a])] = a;
  cp->heap[b] = aux;
  cp->posiciones[natInfo(cp->heap[b])] = b;
}
TColaDePrioridad invertirPrioridad(TColaDePrioridad cp)
{
  if (cp->mM)
  {
    nat j = cp->tope;
    while (j > 1 && j > (cp->tope / 2))
    {
      nat i = j;
      while ((i > 1) && (realInfo(cp->heap[i / 2]) < realInfo(cp->heap[i])))
      {
        swap(i / 2, i, cp);
        i = i / 2;
      }
      j--;
    }
    j = cp->tope;
    while (j > 1 && j >= (3 * cp->tope / 4))
    {
      nat i = j;
      while ((i > 1) && (realInfo(cp->heap[i / 2]) < realInfo(cp->heap[i])))
      {
        swap(i / 2, i, cp);
        i = i / 2;
      }
      j--;
    }
  }
  else
  {
    nat j = cp->tope;
    while (j > 1 && j > (cp->tope / 2))
    {
      nat i = j;
      while ((i > 1) && (realInfo(cp->heap[i / 2]) > realInfo(cp->heap[i])))
      {
        swap(i / 2, i, cp);
        i = i / 2;
      }
      j--;
    }
    j = cp->tope;
    while (j > 1 && j >= (3 * cp->tope / 4))
    {
      nat i = j;
      while ((i > 1) && (realInfo(cp->heap[i / 2]) > realInfo(cp->heap[i])))
      {
        swap(i / 2, i, cp);
        i = i / 2;
      }
      j--;
    }
  }
  cp->mM = !(cp->mM);
  return cp;
}

void liberarCP(TColaDePrioridad cp)
{
  for (nat i = 1; i <= cp->tope; i++)
  {
    liberarInfo(cp->heap[i]);
  }
  delete[] cp->posiciones;
  delete[] cp->heap;
  delete cp;
}

TColaDePrioridad actualizarInfo(nat elem, double valor, TColaDePrioridad cp)
{
  nat pos = cp->posiciones[elem];
  liberarInfo(cp->heap[pos]);
  cp->heap[pos] = crearInfo(elem, valor);
  if (cp->mM)
  {
    while ((pos > 1) && (valor < realInfo(cp->heap[pos / 2])))
    {
      swap(pos, pos / 2, cp);
      pos = pos / 2;
    }
    while ((2 * pos < cp->max) && (cp->heap[2 * pos] != NULL))
    {
      TInfo menor = NULL;
      if ((2 * pos + 1 <= cp->max) && (cp->heap[2 * pos + 1] != NULL) && (realInfo(cp->heap[pos * 2]) > realInfo(cp->heap[pos * 2 + 1])))
        menor = cp->heap[pos * 2 + 1];
      else
        menor = cp->heap[pos * 2];
      if (realInfo(menor) < valor)
      {
        swap(cp->posiciones[natInfo(menor)], cp->posiciones[elem], cp);
        pos = cp->posiciones[elem];
      }
      else
        break;
    }
  }
  else
  {
    while ((pos > 1) && (valor > realInfo(cp->heap[pos / 2])))
    {
      swap(pos, pos / 2, cp);
      pos = pos / 2;
    }
    while ((2 * pos < cp->max) && (cp->heap[2 * pos] != NULL))
    {
      TInfo mayor = NULL;
      if ((2 * pos + 1 <= cp->max) && (cp->heap[2 * pos + 1] != NULL) && (realInfo(cp->heap[pos * 2]) < realInfo(cp->heap[pos * 2 + 1])))
        mayor = cp->heap[pos * 2 + 1];
      else
        mayor = cp->heap[pos * 2];
      if (realInfo(mayor) > valor)
      {
        swap(cp->posiciones[natInfo(mayor)], cp->posiciones[elem], cp);
        pos = cp->posiciones[elem];
      }
      else
        break;
    }
  }
  return cp;
}
TColaDePrioridad insertarEnCP(nat elem, double valor, TColaDePrioridad cp)
{
  if ((elem > 0) && (elem <= cp->max))
  {
    if (estaEnCP(elem, cp))
    {
      if (valor != realInfo(cp->heap[cp->posiciones[elem]]))
        cp = actualizarInfo(elem, valor, cp);
    }
    else if (cp->tope < cp->max)
    {
      if (cp->heap[1] == NULL)
      {
        cp->heap[1] = crearInfo(elem, valor);
        cp->posiciones[elem] = 1;
        cp->tope++;
      }
      else
      {
        if (cp->mM)
        {
          nat pos = cp->tope + 1;
          do
            if (realInfo(cp->heap[pos / 2]) > valor)
            {
              cp->heap[pos] = cp->heap[pos / 2];
              cp->posiciones[natInfo(cp->heap[pos])] = pos;
              pos = pos / 2;
            }
            else
            {
              cp->heap[pos] = crearInfo(elem, valor);
              cp->posiciones[elem] = pos;
            }
          while ((pos != 1) && (realInfo(cp->heap[pos]) > valor));
          if (pos == 1)
          {
            cp->heap[pos] = crearInfo(elem, valor);
            cp->posiciones[elem] = pos;
          }
        }
        else
        {
          nat pos = cp->tope + 1;
          do
            if (realInfo(cp->heap[pos / 2]) < valor)
            {
              cp->heap[pos] = cp->heap[pos / 2];
              cp->posiciones[natInfo(cp->heap[pos])] = pos;
              pos = pos / 2;
            }
            else
            {
              cp->heap[pos] = crearInfo(elem, valor);
              cp->posiciones[elem] = pos;
            }
          while ((pos != 1) && (realInfo(cp->heap[pos]) < valor));
          if (pos == 1)
          {
            cp->heap[pos] = crearInfo(elem, valor);
            cp->posiciones[elem] = pos;
          }
        }
        cp->tope++;
      }
    }
  }
  return cp;
}

bool estaVaciaCP(TColaDePrioridad cp)
{
  return (cp->heap[1] == NULL);
}

nat prioritario(TColaDePrioridad cp)
{
  return natInfo(cp->heap[1]);
}

TColaDePrioridad eliminarPrioritario(TColaDePrioridad cp)
{
  if (cp->heap[1] != NULL)
  {
    TInfo aBorrar = cp->heap[1];
    if (cp->tope != 1)
    {
      cp->heap[1] = cp->heap[cp->tope];
      cp->posiciones[natInfo(cp->heap[1])] = 1;
      cp->heap[cp->tope] = NULL;
      cp->posiciones[natInfo(aBorrar)] = 0;
      cp = actualizarInfo(natInfo(cp->heap[1]), realInfo(cp->heap[1]), cp);
    }
    else
    {
      cp->heap[1] = NULL;
      cp->posiciones[natInfo(aBorrar)] = 0;
    }
    liberarInfo(aBorrar);
    cp->tope--;
  }
  return cp;
}

bool estaEnCP(nat elem, TColaDePrioridad cp)
{
  if ((elem > 0) && (elem <= cp->max))
    return (cp->posiciones[elem] != 0);
  else
    return false;
}

double prioridad(nat elem, TColaDePrioridad cp)
{
  return (realInfo(cp->heap[cp->posiciones[elem]]));
}
