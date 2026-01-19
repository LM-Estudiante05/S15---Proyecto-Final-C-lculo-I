#include <stdio.h>
#include <string.h>
#include "proyectoFinal_funciones.h"

/* ===== VALIDACIONES ===== */
void limpiarBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void leerCadena(char *cadena, int n) {
    limpiarBuffer();
    fgets(cadena, n, stdin);
    int len = strlen(cadena) - 1;
    if (len >= 0 && cadena[len] == '\n')
        cadena[len] = '\0';
}

int intPositivo() {
    int num, aux;
    do {
        aux = scanf("%d", &num);
        if (aux != 1 || num < 0) {
            printf("Dato inválido, ingrese nuevamente: ");
            limpiarBuffer();
        }
    } while (aux != 1 || num < 0);
    return num;
}

float floatPositivo() {
    float num;
    int aux;
    do {
        aux = scanf("%f", &num);
        if (aux != 1 || num < 0) {
            printf("Dato inválido, ingrese nuevamente: ");
            limpiarBuffer();
        }
    } while (aux != 1 || num < 0);
    return num;
}

int validarDatosIngresados(struct Zona zonas[]) {
    for (int i = 0; i < ZONAS; i++) {
        if (zonas[i].datosIngresados)
            return 1;
    }
    printf("Error: primero debe ingresar datos de las zonas.\n");
    return 0;
}

int menu() {
    int opc;
    printf("\n============ MENU ============\n");
    printf("1. Ingresar datos de las zonas\n");
    printf("2. Editar datos de las zonas\n");
    printf("3. Predicciones\n");
    printf("4. Mostrar promedios historicos\n");
    printf("5. Alertas actuales\n");
    printf("6. Guardar Reporte\n");
    printf("7. Leer Reporte\n");
    printf("8. Borrar archivo de reporte\n"); 
    printf("9. Salir\n");
    printf("Seleccione una opción: ");
    opc = intPositivo();
    return opc;
}

/* ===== SISTEMA ===== */
void inicializarZonas(struct Zona zonas[]) {
    for (int i = 0; i < ZONAS; i++) {
        sprintf(zonas[i].id, "ZONA%d", i + 1);
        zonas[i].datosIngresados = 0;
    }
}

void ingresarDatos(struct Zona zonas[]) {
    for (int i = 0; i < ZONAS; i++) {
        printf("\nZona ID %s\n", zonas[i].id);
        printf("Nombre: ");
        leerCadena(zonas[i].nombre, 50);

        for (int d = 0; d < DIAS; d++) {
            zonas[i].historico[d].co2 = 380 + d;
            zonas[i].historico[d].so2 = 15 + d * 0.1;
            zonas[i].historico[d].no2 = 30 + d * 0.2;
            zonas[i].historico[d].pm25 = 20 + d * 0.15;
        }

        printf("\nCO2: ");   zonas[i].actual.co2 = floatPositivo();
        printf("SO2: ");   zonas[i].actual.so2 = floatPositivo();
        printf("NO2: ");   zonas[i].actual.no2 = floatPositivo();
        printf("PM2.5: "); zonas[i].actual.pm25 = floatPositivo();

        zonas[i].datosIngresados = 1;
    }
}

void editarZona(struct Zona *z) {
    printf("\nEditando %s (%s)\n", z->id, z->nombre);
    printf("CO2: ");   z->actual.co2 = floatPositivo();
    printf("SO2: ");   z->actual.so2 = floatPositivo();
    printf("NO2: ");   z->actual.no2 = floatPositivo();
    printf("PM2.5: "); z->actual.pm25 = floatPositivo();
}

void editarDatosZonas(struct Zona zonas[]) {
    int op;
    char idBuscado[11];

    if (!validarDatosIngresados(zonas)) return;

    printf("\n1. Editar zona específica\n");
    printf("2. Editar todas las zonas\n");
    printf("Seleccione: ");
    op = intPositivo();

    if (op == 1) {
        printf("\nZonas disponibles:\n");
        for (int i = 0; i < ZONAS; i++)
            printf("ID: %s -> %s\n", zonas[i].id, zonas[i].nombre);

        printf("Ingrese ID de la zona: ");
        leerCadena(idBuscado, 11);

        for (int i = 0; i < ZONAS; i++) {
            if (strcmp(zonas[i].id, idBuscado) == 0) {
                editarZona(&zonas[i]);
                return;
            }
        }
        printf("Zona no encontrada.\n");
    } 
    else if (op == 2) {
        for (int i = 0; i < ZONAS; i++)
            editarZona(&zonas[i]);
    }
}

struct Contaminacion promedioHistorico(struct Zona *z) {
    struct Contaminacion p = {0,0,0,0};
    for (int i = 0; i < DIAS; i++) {
        p.co2 += z->historico[i].co2;
        p.so2 += z->historico[i].so2;
        p.no2 += z->historico[i].no2;
        p.pm25 += z->historico[i].pm25;
    }
    p.co2 /= DIAS; p.so2 /= DIAS; p.no2 /= DIAS; p.pm25 /= DIAS;
    return p;
}

struct Contaminacion prediccion(struct Zona *z) {
    struct Contaminacion p = {0,0,0,0};
    float peso = 1, suma = 0;

    for (int i = DIAS - 1; i >= DIAS - 5; i--) {
        p.co2 += z->historico[i].co2 * peso;
        p.so2 += z->historico[i].so2 * peso;
        p.no2 += z->historico[i].no2 * peso;
        p.pm25 += z->historico[i].pm25 * peso;
        suma += peso++;
    }

    p.co2 /= suma; p.so2 /= suma; p.no2 /= suma; p.pm25 /= suma;
    return p;
}

void mostrarPredicciones(struct Zona zonas[]) {
    for (int i = 0; i < ZONAS; i++) {
        if (zonas[i].datosIngresados) {
            struct Contaminacion p = prediccion(&zonas[i]);
            printf("\nZona %s -> CO2 %.2f SO2 %.2f NO2 %.2f PM2.5 %.2f\n",
                   zonas[i].nombre, p.co2, p.so2, p.no2, p.pm25);
            int nivel = nivelRiesgoPM25(p.pm25);
            imprimirNivelRiesgo(nivel);
            recomendaciones(p);
        }
    }
}

void mostrarPromedios(struct Zona zonas[]) {
    for (int i = 0; i < ZONAS; i++) {
        if (zonas[i].datosIngresados) {
            struct Contaminacion p = promedioHistorico(&zonas[i]);
            printf("\nZona %s -> CO2 %.2f SO2 %.2f NO2 %.2f PM2.5 %.2f\n",
                   zonas[i].nombre, p.co2, p.so2, p.no2, p.pm25);
            compararConOMS(p);
            int nivel = nivelRiesgoPM25(p.pm25);
            imprimirNivelRiesgo(nivel);
        }
    }
}

void verificarAlertas(struct Contaminacion c, const char *t) {
    printf("%s\n", t);
    if (c.co2 > LIM_CO2) printf("ALERTA CO2\n");
    if (c.so2 > LIM_SO2) printf("ALERTA SO2\n");
    if (c.no2 > LIM_NO2) printf("ALERTA NO2\n");
    if (c.pm25 > LIM_PM25) printf("ALERTA PM2.5\n");
}

void alertasActuales(struct Zona zonas[]) {
    for (int i = 0; i < ZONAS; i++) {
        if (zonas[i].datosIngresados) {
            printf("\nZona %s\n", zonas[i].nombre);
            verificarAlertas(zonas[i].actual, "Nivel actual");
            compararConOMS(zonas[i].actual);
            int nivel = nivelRiesgoPM25(zonas[i].actual.pm25);
            imprimirNivelRiesgo(nivel);
            recomendaciones(zonas[i].actual);
            if (nivel >= 3)
                guardarAlerta(zonas[i].id, zonas[i].nombre, zonas[i].actual.pm25);
        }
    }
}

void guardarReporte(struct Zona zonas[]) {
    FILE *f = fopen("reporte_contaminacion.txt", "a");  
    if (!f) {
        printf("Error al abrir el archivo para guardar.\n");
        return;
    }

    for (int i = 0; i < ZONAS; i++) {
        if (!zonas[i].datosIngresados) continue;  

        fprintf(f, "ID %s - %s\n", zonas[i].id, zonas[i].nombre);

        for (int d = 0; d < DIAS; d++) {
            fprintf(f, "CO2 %.1f SO2 %.1f NO2 %.1f PM2.5 %.1f\n",
                    zonas[i].historico[d].co2,
                    zonas[i].historico[d].so2,
                    zonas[i].historico[d].no2,
                    zonas[i].historico[d].pm25);
        }

        fprintf(f, "ACTUAL CO2 %.1f SO2 %.1f NO2 %.1f PM2.5 %.1f\n\n",
                zonas[i].actual.co2,
                zonas[i].actual.so2,
                zonas[i].actual.no2,
                zonas[i].actual.pm25);
    }

    fclose(f);
    printf("Datos guardados correctamente al final del archivo.\n");
}


void leerReporte() {
    FILE *f = fopen("reporte_contaminacion.txt", "r");
    char linea[200];
    if (!f) {
        printf("No existe reporte.\n");
        return;
    }
    while (fgets(linea, 200, f))
        printf("%s", linea);
    fclose(f);
}

int nivelRiesgoPM25(float pm25) {
    if (pm25 <= 15) return 1; /* Bajo */
    if (pm25 <= 25) return 2; /* Moderado */
    if (pm25 <= 40) return 3; /* Alto */
    return 4;                 /* Critico */
}

void imprimirNivelRiesgo(int nivel) {
    if (nivel == 1) printf("Nivel de riesgo: BAJO\n");
    else if (nivel == 2) printf("Nivel de riesgo: MODERADO\n");
    else if (nivel == 3) printf("Nivel de riesgo: ALTO\n");
    else printf("Nivel de riesgo: CRITICO\n");
}

void compararConOMS(struct Contaminacion c) {
    printf("Comparacion con OMS:\n");
    printf("PM2.5: %.2f (Limite OMS: %.2f)", c.pm25, LIM_PM25);
    if (c.pm25 > LIM_PM25) printf(" -> EXCEDE\n");
    else printf(" -> ACEPTABLE\n");
}

void guardarAlerta(const char *zonaID, const char *zonaNombre, float pm25) {
    FILE *f = fopen("historial_alertas.txt", "a");
    if (!f) return;

    int nivel = nivelRiesgoPM25(pm25);

    fprintf(f, "Zona %s (%s) | PM2.5: %.2f | Nivel ",
            zonaID, zonaNombre, pm25);

    if (nivel == 1) fprintf(f, "BAJO\n");
    else if (nivel == 2) fprintf(f, "MODERADO\n");
    else if (nivel == 3) fprintf(f, "ALTO\n");
    else fprintf(f, "CRITICO\n");

    fclose(f);
}

void recomendaciones(struct Contaminacion c) {
    int nivel = nivelRiesgoPM25(c.pm25);

    if (nivel == 1) printf("Recomendacion: Mantener monitoreo.\n");
    else if (nivel == 2) printf("Recomendacion: Campanas de concientizacion ambiental.\n");
    else if (nivel == 3) printf("Recomendacion: Restriccion parcial del trafico vehicular.\n");
    else printf("Recomendacion: Suspender actividades al aire libre y cierre temporal de industrias.\n");
}

void borrarArchivoReporte() {
    FILE *f = fopen("reporte_contaminacion.txt", "w"); // "w" sobreescribe vaciando el archivo
    if (f) {
        fclose(f);
        printf("Archivo de reporte borrado correctamente. Se puede empezar a grabar desde cero.\n");
    } else {
        printf("Error al intentar borrar el archivo.\n");
    }
}