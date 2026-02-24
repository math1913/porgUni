#include "../include/aplicaciones.h"

TPilaPersona menoresQueElResto(TPersonasLDE lista)
{
    TPilaPersona res = crearTPilaPersona();
    if (cantidadTPersonasLDE(lista) != 0)
        while (cantidadTPersonasLDE(lista) != 0)
        {
            nat n = edadTPersona(obtenerInicioDeTPersonasLDE(lista));
            while((cantidadEnTPilaPersona(res) != 0) && (edadTPersona(cimaDeTPilaPersona(res)) > n))
                desapilarDeTPilaPersona(res);
            apilarEnTPilaPersona(res, obtenerInicioDeTPersonasLDE(lista));
            eliminarInicioTPersonasLDE(lista);
        }
    return res;
}

bool sumaPares(nat k, TConjuntoIds c)
{
    if (k == 0)
        return false;
    else if (k <= cantMaxTConjuntoIds(c))
    {
        nat i = k - 1;
        nat j = 1;
        while ((j < i) && !(perteneceTConjuntoIds(i, c) && perteneceTConjuntoIds(j, c)))
        {
            i--;
            j++;
        }
        return (j < i);
    }
    else
    {
        nat i = cantMaxTConjuntoIds(c);
        nat j = k - i;
        if (j > cantMaxTConjuntoIds(c))
            return false;
        else
        {
            while ((j < i) && !(perteneceTConjuntoIds(i, c) && perteneceTConjuntoIds(j, c)))
            {
                i--;
                j++;
            }
            return (j < i);
        }
    }
}
