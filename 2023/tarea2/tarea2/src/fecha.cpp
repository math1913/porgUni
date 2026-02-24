#include "../include/fecha.h"

struct rep_fecha
{
    nat dia, mes, anio;
};

TFecha crearTFecha(nat dia, nat mes, nat anio)
{
    TFecha nuevaFecha = new rep_fecha;
    nuevaFecha->dia = dia;
    nuevaFecha->mes = mes;
    nuevaFecha->anio = anio;
    return nuevaFecha;
}

void liberarTFecha(TFecha &fecha)
{
    delete fecha;
    fecha = NULL;
}

void imprimirTFecha(TFecha fecha)
{
    printf("%d/%d/%d\n", fecha->dia, fecha->mes, fecha->anio);
}

bool esBisiesto(nat anio)
{
    return ((anio % 4) == 0);
}
nat diasMes(nat mes, nat anio)
{
    if (mes < 8)
    {
        if ((mes % 2) == 1)
            return 31;
        else if (mes != 2)
            return 30;
        else
        {
            if (esBisiesto(anio))
                return 29;
            else
                return 28;
        }
    }
    else if ((mes % 2) == 1)
        return 30;
    else
        return 31;
}
void aumentarTFecha(TFecha &fecha, nat dias)
{
    fecha->dia += dias;
    while (fecha->dia > diasMes(fecha->mes, fecha->anio))
    {
        fecha->dia -= diasMes(fecha->mes, fecha->anio);
        fecha->mes++;
        if (fecha->mes > 12)
        {
            fecha->mes = 1;
            fecha->anio++;
        }
    }
}

int compararTFechas(TFecha fecha1, TFecha fecha2)
{
    if (fecha1->anio > fecha2->anio)
        return 1;
    else if (fecha1->anio < fecha2->anio)
        return -1;
    else if (fecha1->mes > fecha2->mes)
        return 1;
    else if (fecha1->mes < fecha2->mes)
        return -1;
    else if (fecha1->dia > fecha2->dia)
        return 1;
    else if (fecha1->dia < fecha2->dia)
        return -1;
    else
        return 0;
}

TFecha copiarTFecha(TFecha fecha)
{
    return crearTFecha(fecha->dia, fecha->mes, fecha->anio);
}
