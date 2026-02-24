#include "../include/pilaPersona.h"
#include "../include/personasLDE.h"

struct rep_pilaPersona
{
  TPersonasLDE lista;
};

TPilaPersona crearTPilaPersona()
{
  TPilaPersona p = new rep_pilaPersona;
  p->lista = crearTPersonasLDE();
  return p;
}

void liberarTPilaPersona(TPilaPersona &p)
{
  liberarTPersonasLDE(p->lista);
  delete p;
}

nat cantidadEnTPilaPersona(TPilaPersona p)
{
  return cantidadTPersonasLDE(p->lista);
}

void apilarEnTPilaPersona(TPilaPersona &p, TPersona persona)
{
  TPersona nuevo = copiarTPersona(persona);
  insertarInicioDeTPersonasLDE(p->lista, nuevo);
}

TPersona cimaDeTPilaPersona(TPilaPersona p)
{
  return obtenerInicioDeTPersonasLDE(p->lista);
}

void desapilarDeTPilaPersona(TPilaPersona &p)
{
  eliminarInicioTPersonasLDE(p->lista);
}
