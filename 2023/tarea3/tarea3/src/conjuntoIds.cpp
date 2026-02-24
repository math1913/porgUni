#include "../include/conjuntoIds.h"

struct rep_conjuntoIds
{
	nat cant;
	nat cantMax;
	bool *pertenece;
};

TConjuntoIds crearTConjuntoIds(nat cantMax)
{
	TConjuntoIds res = new rep_conjuntoIds;
	res->pertenece = new bool[cantMax + 1];
	for (nat i = 0; i < (cantMax + 1); i++)
		res->pertenece[i] = false;
	res->cant = 0;
	res->cantMax = cantMax;
	return res;
};

bool esVacioTConjuntoIds(TConjuntoIds c)
{
	return (c->cant == 0);
};

void insertarTConjuntoIds(nat id, TConjuntoIds &c)
{
	if ((id > 0) && (id < (c->cantMax + 1)))
	{
		c->pertenece[id] = true;
		c->cant++;
	}
};

void borrarTConjuntoIds(nat id, TConjuntoIds &c)
{
	c->pertenece[id] = false;
	c->cant--;
};

bool perteneceTConjuntoIds(nat id, TConjuntoIds c)
{
	if ((id > 0) && (id < (c->cantMax + 1) && (c->pertenece[id])))
		return true;
	else
		return false;
};

nat cardinalTConjuntoIds(TConjuntoIds c)
{
	return c->cant;
};

nat cantMaxTConjuntoIds(TConjuntoIds c)
{
	return c->cantMax;
};

void imprimirTConjuntoIds(TConjuntoIds c)
{
	for (nat i = 0; i < (c->cantMax + 1); i++)
		if (c->pertenece[i])
			printf("%d ", i);
	printf("\n");
};

void liberarTConjuntoIds(TConjuntoIds &c)
{
	if (c->pertenece != NULL)
		delete[] c->pertenece;
	delete c;
	c = NULL;
};

TConjuntoIds unionTConjuntoIds(TConjuntoIds c1, TConjuntoIds c2)
{
	TConjuntoIds res = crearTConjuntoIds(c1->cantMax);
	for (nat i = 0; i < (c1->cantMax + 1); i++)
		if ((c2->pertenece[i]) || (c1->pertenece[i]))
			res->pertenece[i] = true;
	return res;
};

TConjuntoIds interseccionTConjuntoIds(TConjuntoIds c1, TConjuntoIds c2)
{
	TConjuntoIds res = crearTConjuntoIds(c1->cantMax);
	for (nat i = 0; i < (c1->cantMax + 1); i++)
		if ((c2->pertenece[i]) && (c1->pertenece[i]))
			res->pertenece[i] = true;
	return res;
};

TConjuntoIds diferenciaTConjuntoIds(TConjuntoIds c1, TConjuntoIds c2)
{
	TConjuntoIds res = crearTConjuntoIds(c1->cantMax);
	for (nat i = 0; i < (c1->cantMax + 1); i++)
		if ((c1->pertenece[i]) && !(c2->pertenece[i]))
			res->pertenece[i] = true;
	return res;
};
