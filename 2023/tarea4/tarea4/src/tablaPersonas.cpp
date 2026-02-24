#include "../include/tablaPersonas.h"

struct rep_tablaPersonas
{
    TPersonasLDE *arreglo;
    int max;
};
/*queremos un arreglo de listas, */
nat funcionDeDispersion(const char nombre[100])
{
    nat res = 0;
    int i = 0;
    while (i < 100 && nombre[i] != '\0')
    {
        res += int(nombre[i]);
        i++;
    }
    return res;
}

TTablaPersonas crearTTablaPersonas(int max)
{
    TTablaPersonas tabla = new rep_tablaPersonas;
    tabla->max = max;
    tabla->arreglo = new TPersonasLDE[max];
    for (int i = 0; i < max; i++)
        tabla->arreglo[i] = crearTPersonasLDE();
    return tabla;
}

void insertarPersonaEnTabla(TTablaPersonas &tabla, TPersona persona)
{
    nat pos = (funcionDeDispersion(nombreTPersona(persona)) % tabla->max);
    insertarInicioDeTPersonasLDE(tabla->arreglo[pos], persona);
}

void eliminarPersonaDeTTablaPersonas(TTablaPersonas &tabla, const char nombre[100])
{
    nat pos = (funcionDeDispersion(nombre) % tabla->max);
    eliminarPersonaConNombreTPersonasLDE(tabla->arreglo[pos], nombre);
}

bool perteneceATTablaPersonas(TTablaPersonas tabla, const char nombre[100])
{
    nat pos = (funcionDeDispersion(nombre) % tabla->max);
    return estaPersonaConNombreEnTPersonasLDE(tabla->arreglo[pos], nombre);
}

TPersona obtenerPersonaDeTTablaPersonas(TTablaPersonas tabla, const char nombre[100])
{
    nat pos = (funcionDeDispersion(nombre) % tabla->max);
    return obtenerPersonaConNombreTPersonasLDE(tabla->arreglo[pos], nombre);
}

void liberarTTablaPersonas(TTablaPersonas &tabla)
{
    for (int i = 0; i < tabla->max; i++)
        liberarTPersonasLDE(tabla->arreglo[i]);
    delete[] tabla->arreglo;
    delete tabla;
    tabla = NULL;
}

void imprimirTTablaPersonas(TTablaPersonas tabla)
{
    for (int i = 0; i < tabla->max; i++)
        imprimirTPersonasLDE(tabla->arreglo[i]);
}