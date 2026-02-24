#include "../include/aplicaciones.h"
#include "../include/colaDePrioridadPersona.h"

void listarEnOrden(TTablaPersonas t, char **nombres, nat n)
{
    TColaDePrioridadPersona cp = crearCP(MAX_ID);
    for (nat i = 0; i < n; i++)
        if (perteneceATTablaPersonas(t, nombres[i]))
            insertarEnCP(copiarTPersona(obtenerPersonaDeTTablaPersonas(t, nombres[i])), cp);
    while (!estaVaciaCP(cp))
    {
        imprimirTPersona(prioritaria(cp));
        eliminarPrioritaria(cp);
    }
    liberarCP(cp);
}