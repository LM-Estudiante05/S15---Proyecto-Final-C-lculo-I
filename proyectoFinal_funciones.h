#ifndef PROYECTO_FUNCIONES_H
#define PROYECTO_FUNCIONES_H

#define ZONAS 5
#define DIAS 30

#define LIM_CO2 400.0
#define LIM_SO2 20.0
#define LIM_NO2 40.0
#define LIM_PM25 25.0

struct Contaminacion {
    float co2;
    float so2;
    float no2;
    float pm25;
};

struct Zona {
    char id[11];              
    char nombre[50];
    struct Contaminacion historico[DIAS];
    struct Contaminacion actual;
    int datosIngresados;
};

/* Validaciones y utilidades */
void limpiarBuffer();
void leerCadena(char *cadena, int n);
int intPositivo();
float floatPositivo();
int menu();
int validarDatosIngresados(struct Zona zonas[]);

/* Sistema */
void inicializarZonas(struct Zona zonas[]);
void ingresarDatos(struct Zona zonas[]);
void editarZona(struct Zona *z);
void editarDatosZonas(struct Zona zonas[]);
struct Contaminacion promedioHistorico(struct Zona *z);
struct Contaminacion prediccion(struct Zona *z);
void mostrarPredicciones(struct Zona zonas[]);
void mostrarPromedios(struct Zona zonas[]);
void verificarAlertas(struct Contaminacion c, const char *titulo);
void alertasActuales(struct Zona zonas[]);
void recomendaciones(struct Contaminacion c);
void guardarReporte(struct Zona zonas[]);
void leerReporte();
int nivelRiesgoPM25(float pm25);
void imprimirNivelRiesgo(int nivel);
void compararConOMS(struct Contaminacion c);
void guardarAlerta(const char *zonaID, const char *zonaNombre, float pm25);
void borrarArchivoReporte();

#endif