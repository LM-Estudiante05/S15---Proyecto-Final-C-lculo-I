#include <stdio.h>
#include "proyectoFinal_funciones.h"

int main() {
    struct Zona zonas[ZONAS];
    int opc;

    inicializarZonas(zonas);

    do {
        opc = menu();
        switch (opc) {
            case 1: ingresarDatos(zonas); break;
            case 2: editarDatosZonas(zonas); break;
            case 3: if (validarDatosIngresados(zonas)) mostrarPredicciones(zonas); break;
            case 4: if (validarDatosIngresados(zonas)) mostrarPromedios(zonas); break;
            case 5: if (validarDatosIngresados(zonas)) alertasActuales(zonas); break;
            case 6: if (validarDatosIngresados(zonas)) guardarReporte(zonas); break;
            case 7: leerReporte(); break;
            case 8: borrarArchivoReporte(); break;
            case 9: printf("Saliendo...\n"); break;
            default: printf("Opcion invalida\n");
        }
    } while (opc != 9);

    return 0;
}