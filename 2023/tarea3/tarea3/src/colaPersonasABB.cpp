#include "../include/colaPersonasABB.h"
#include "../include/personasLDE.h"

typedef struct rep_nodoAbb *TNodoAbb;
struct rep_nodoAbb
{
  TPersonasABB abb;
  TNodoAbb sig;
};
struct rep_colaPersonasABB
{
  nat cant;
  TNodoAbb prim;
  TNodoAbb ult;
};

TColaPersonasABB crearTColaPersonasABB()
{
  TColaPersonasABB c = new rep_colaPersonasABB;
  c->prim = NULL;
  c->ult = NULL;
  c->cant = 0;
  return c;
}

void liberarTColaPersonasABB(TColaPersonasABB &c)
{
  if (c->prim != NULL)
  {
    TNodoAbb aBorrar = c->prim;
    while (c->prim != c->ult)
    {
      c->prim = c->prim->sig;
      delete aBorrar;
      aBorrar = c->prim;
    }
    delete aBorrar;
  }
  delete c;
  c = NULL;
}

nat cantidadEnTColaPersonasABB(TColaPersonasABB c)
{
  return c->cant;
}

void encolarEnTColaPersonasABB(TPersonasABB t, TColaPersonasABB &c)
{
  TNodoAbb nodo = new rep_nodoAbb;
  nodo->abb = t;
  nodo->sig = NULL;
  if (c->prim == NULL)
    c->prim = nodo;
  else
    c->ult->sig = nodo;
  c->ult = nodo;
  c->cant++;
}

TPersonasABB frenteDeTColaPersonasABB(TColaPersonasABB c)
{
  return c->prim->abb;
}

void desencolarDeTColaPersonasABB(TColaPersonasABB &c)
{
  TNodoAbb aBorrar = c->prim;
  c->prim = c->prim->sig;
  delete aBorrar;
  c->cant--;
}
