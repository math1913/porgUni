#include "../include/colaDePrioridadPersona.h"
#include "../include/utils.h"
#include "../include/evento.h"

struct rep_colaDePrioridadPersona
{
  TPersona *arreglo;
  int tope;
  int max;
  TFecha *ids;
  bool menor;
};

TColaDePrioridadPersona crearCP(nat N)
{
  TColaDePrioridadPersona res = new rep_colaDePrioridadPersona;
  res->arreglo = new TPersona[N + 1];
  res->ids = new TFecha[N + 1];
  for (nat i = 0; i <= N; i++)
    res->arreglo[i] = NULL;
  for (nat j = 0; j <= N; j++)
    res->ids[j] = NULL;
  res->tope = 0;
  res->max = N;
  res->menor = true;
  return res;
}

TFecha fechaPrioridad(TPersona persona)
{
  return fechaTEvento(primerEventoDeTPersona(persona));
}
void filtrado_ascendente(int pos, TColaDePrioridadPersona &cp)
{
  if (pos <= cp->tope)
  {
    if (cp->menor)
    {
      if ((pos != 1) && (cp->arreglo[pos] != NULL) && (compararTFechas(fechaPrioridad(cp->arreglo[pos]), fechaPrioridad(cp->arreglo[pos / 2])) == -1))
      {
        TPersona aux = cp->arreglo[pos];
        cp->arreglo[pos] = cp->arreglo[pos / 2];
        cp->arreglo[pos / 2] = aux;
        filtrado_ascendente(pos / 2, cp);
      }
    }
    else
    {
      if ((pos != 1) && (cp->arreglo[pos] != NULL) && (compararTFechas(fechaPrioridad(cp->arreglo[pos]), fechaPrioridad(cp->arreglo[pos / 2])) == 1))
      {
        TPersona aux = cp->arreglo[pos];
        cp->arreglo[pos] = cp->arreglo[pos / 2];
        cp->arreglo[pos / 2] = aux;
        filtrado_ascendente(pos / 2, cp);
      }
    }
  }
}
void filtrado_descendente(int pos, TColaDePrioridadPersona &cp)
{
  if (cp->menor)
  {
    if ((2 * pos <= cp->tope) && ((cp->arreglo[pos] == NULL) || (compararTFechas(fechaPrioridad(cp->arreglo[pos]), fechaPrioridad(cp->arreglo[pos * 2])) == 1) || ((compararTFechas(fechaPrioridad(cp->arreglo[pos]), fechaPrioridad(cp->arreglo[pos * 2 + 1])) == 1))))
    {
      TPersona aux = cp->arreglo[pos];
      if ((2 * pos + 1 <= cp->tope) && (compararTFechas(fechaPrioridad(cp->arreglo[pos * 2]), fechaPrioridad(cp->arreglo[pos * 2 + 1])) == 1))
      {
        cp->arreglo[pos] = (cp->arreglo[pos * 2 + 1]);
        (cp->arreglo[pos * 2 + 1]) = aux;
        filtrado_descendente(pos * 2 + 1, cp);
        if (cp->arreglo[pos * 2 + 1] == NULL)
        {
          cp->arreglo[pos * 2 + 1] = cp->arreglo[cp->tope];
          filtrado_ascendente(pos * 2 + 1, cp);
        }
      }
      else
      {
        cp->arreglo[pos] = (cp->arreglo[pos * 2]);
        (cp->arreglo[pos * 2]) = aux;
        filtrado_descendente(pos * 2, cp);
        if (cp->arreglo[pos * 2] == NULL)
        {
          cp->arreglo[pos * 2] = cp->arreglo[cp->tope];
          filtrado_ascendente(pos * 2, cp);
        }
      }
    }
  }
  else
  {
    if ((2 * pos <= cp->tope) && ((cp->arreglo[pos] == NULL) || (compararTFechas(fechaPrioridad(cp->arreglo[pos]), fechaPrioridad(cp->arreglo[pos * 2])) == -1) || ((compararTFechas(fechaPrioridad(cp->arreglo[pos]), fechaPrioridad(cp->arreglo[pos * 2 + 1])) == -1))))
    {
      TPersona aux = cp->arreglo[pos];
      if ((2 * pos + 1 <= cp->tope) && (compararTFechas(fechaPrioridad(cp->arreglo[pos * 2]), fechaPrioridad(cp->arreglo[pos * 2 + 1])) == -1))
      {
        cp->arreglo[pos] = (cp->arreglo[pos * 2 + 1]);
        (cp->arreglo[pos * 2 + 1]) = aux;
        filtrado_descendente(pos * 2 + 1, cp);
        if (cp->arreglo[pos * 2 + 1] == NULL)
        {
          cp->arreglo[pos * 2 + 1] = cp->arreglo[cp->tope];
          filtrado_ascendente(pos * 2 + 1, cp);
        }
      }
      else
      {
        cp->arreglo[pos] = (cp->arreglo[pos * 2]);
        (cp->arreglo[pos * 2]) = aux;
        filtrado_descendente(pos * 2, cp);
        if (cp->arreglo[pos * 2] == NULL)
        {
          cp->arreglo[pos * 2] = cp->arreglo[cp->tope];
          filtrado_ascendente(pos * 2, cp);
        }
      }
    }
  }
}

void invertirPrioridad(TColaDePrioridadPersona &cp)
{
  cp->menor = !(cp->menor);
  int j = cp->tope;
  for (int i = 1; i <= cp->tope / 2; i++)
  {
    TPersona aux = cp->arreglo[i];
    cp->arreglo[i] = (cp->arreglo[j]);
    (cp->arreglo[j]) = aux;
    j--;
  }
  for (int k = 2; k <= cp->tope; k++)
    filtrado_ascendente(k, cp);
}

void liberarCP(TColaDePrioridadPersona &cp)
{
  for (int i = 1; i <= cp->tope; i++)
    liberarTPersona(cp->arreglo[i]);
  delete[] cp->arreglo;
  delete[] cp->ids;
  delete cp;
  cp = NULL;
}

void insertarEnCP(TPersona persona, TColaDePrioridadPersona &cp)
{
  if (cp->tope < cp->max)
  {
    cp->tope++;
    cp->arreglo[cp->tope] = persona;
    filtrado_ascendente(cp->tope, cp);
    cp->ids[idTPersona(persona)] = fechaPrioridad(persona);
  }
}

bool estaVaciaCP(TColaDePrioridadPersona cp)
{
  return (cp->tope == 0);
}

TPersona prioritaria(TColaDePrioridadPersona cp)
{
  return cp->arreglo[1];
}

void eliminarPrioritaria(TColaDePrioridadPersona &cp)
{
  if (cp->arreglo[1] != NULL)
  {
    nat id = idTPersona(cp->arreglo[1]);
    liberarTPersona(cp->arreglo[1]);
    cp->arreglo[1] = NULL;
    filtrado_descendente(1, cp);
    cp->arreglo[cp->tope] = NULL;
    cp->tope--;
    cp->ids[id] = NULL;
    // apuntar a null su lugar de ids
  }
}

bool estaEnCP(nat id, TColaDePrioridadPersona cp)
{
  return (cp->ids[id] != NULL);
}

TFecha prioridad(nat id, TColaDePrioridadPersona cp)
{
  return (cp->ids[id]);
}