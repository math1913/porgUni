#include "../include/fecha.h"

struct rep_fecha
{
    int dia;
    int mes;
    int anio;
};

TFecha crearTFecha(int dia, int mes, int anio)
{
    TFecha fecha = new rep_fecha;
    fecha->dia = dia;
    fecha->mes = mes;
    fecha->anio = anio;
    return fecha;
}

void liberarTFecha(TFecha &fecha)
{
    delete fecha;
    fecha = nullptr;
}

void imprimirTFecha(TFecha fecha)
{
    printf("%02d/%02d/%04d\n", fecha->dia, fecha->mes, fecha->anio);
}

void aumentarTFecha(TFecha &fecha, int dias)
{
    int total_dias = fecha->dia + (fecha->mes - 1) * 30 + (fecha->anio - 1) * 365 + dias;
    fecha->anio = total_dias / 365 + 1;
    fecha->mes = (total_dias % 365) / 30 + 1;
    fecha->dia = total_dias % 30 + 1;
}

int compararTFechas(TFecha fecha1, TFecha fecha2)
{
    if (fecha1->anio > fecha2->anio)
    {
        return 1;
    }
    else if (fecha1->anio < fecha2->anio)
    {
        return -1;
    }
    else if (fecha1->mes > fecha2->mes)
    {
        return 1;
    }
    else if (fecha1->mes < fecha2->mes)
    {
        return -1;
    }
    else if (fecha1->dia > fecha2->dia)
    {
        return 1;
    }
    else if (fecha1->dia < fecha2->dia)
    {
        return -1;
    }
    else
    {
        return 0;
    }
}