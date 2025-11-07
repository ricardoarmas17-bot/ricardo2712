#include <stdio.h>
//Definiciones de constantes.
#define PRIORIDADES 4
#define HORAS_MAX 12
#define UMBRAL_ALERTA .15

// Declaración de funciones
void capturarCasos(int casos[PRIORIDADES][HORAS_MAX], int horas);
void calcularTotales(int casos[PRIORIDADES][HORAS_MAX], int totales[PRIORIDADES], int horas);
int calcularTotalGeneral(int totales[PRIORIDADES]);
void mostrarPorcentajes(int totales[PRIORIDADES], int totalGeneral);
int calcularCarga(int casos[PRIORIDADES][HORAS_MAX], int tiempos[PRIORIDADES], int horas);
void mostrarAlertas(int casos[PRIORIDADES][HORAS_MAX], int totalGeneral, int horas);
void mostrarReporte(int casos[PRIORIDADES][HORAS_MAX], int horas);
int leer_entero_rango(const char *prompt, int min, int max);

// ---------- FUNCIONES ----------

void capturarCasos(int casos[PRIORIDADES][HORAS_MAX], int horas) {
    int h = 0, p;
    printf("\n--- Captura de Casos ---\n");
    
    while (h < horas) {
        printf("\nHora %d:\n", h + 1);
        p = 0;
        while (p < PRIORIDADES) {
            if (p == 0)
                printf("Casos de EMERGENCIA: ");
            else if (p == 1)
                printf("Casos URGENTES: ");
            else if (p == 2)
                printf("Casos NO URGENTES: ");
            else
                printf("Casos de CONTROL: ");
            scanf("%d", &casos[p][h]);
            if (casos[p][h] < 0) {
                printf("  Valor no valido. Se ajusta a 0.\n");
                casos[p][h] = 0;
            }
            p++;
        }
        h++;
    }
}

void calcularTotales(int casos[PRIORIDADES][HORAS_MAX], int totales[PRIORIDADES], int horas) {
    int p = 0, h;
    while (p < PRIORIDADES) {
        totales[p] = 0;
        h = 0;
        while (h < horas) {
            totales[p] = totales[p] + casos[p][h];
            h++;
        }
        p++;
    }
}

int calcularTotalGeneral(int totales[PRIORIDADES]) {
    int i = 0, total = 0;
    while (i < PRIORIDADES) {
        total = total + totales[i];
        i++;
    }
    return total;
}

void mostrarPorcentajes(int totales[PRIORIDADES], int totalGeneral) {
    if (totalGeneral > 0) {
        printf("\n--- Porcentajes Generales por Prioridad ---\n");
        
        printf("Emergencia: %.2f%%\n", (float)totales[0] / totalGeneral * 100);
        printf("Urgente: %.2f%%\n", (float)totales[1] / totalGeneral * 100);
        printf("No Urgente: %.2f%%\n", (float)totales[2] / totalGeneral * 100);
        printf("Control: %.2f%%\n", (float)totales[3] / totalGeneral * 100);
    } else {
        printf("No hay casos registrados.\n");
    }
}

int calcularCarga(int casos[PRIORIDADES][HORAS_MAX], int tiempos[PRIORIDADES], int horas) {
    int p = 0, h, cargaTotal = 0;
    while (p < PRIORIDADES) {
        h = 0;
        while (h < horas) {
            cargaTotal = cargaTotal + casos[p][h] * tiempos[p];
            h++;
        }
        p++;
    }
    return cargaTotal;
}

void mostrarAlertas(int casos[PRIORIDADES][HORAS_MAX], int totalGeneral, int horas) {
    int h = 0, maxEmergencias = 0, horaMax = -1;

    while (h < horas) {
        if (casos[0][h] > maxEmergencias) {
            maxEmergencias = casos[0][h];
            horaMax = h + 1;
        }
        h++;
    }

    printf("\n--- ALERTAS ---\n");

    if (totalGeneral <= 0) {
        printf("No hay datos registrados.\n");
        return;
    }

    float porcentaje = ((float)maxEmergencias / totalGeneral)*100;

    if (porcentaje > UMBRAL_ALERTA)
        printf("ALERTA: Las emergencias superan el %.0f%% del total.\n", UMBRAL_ALERTA * 100);
    else
        printf("Sin alertas criticas.\n");

    if (horaMax > 0)
        printf("Hora general con mas emergencias: %d ( %d casos )\n", horaMax, maxEmergencias);
    else
        printf("No se registraron emergencias.\n");
}


void mostrarReporte(int casos[PRIORIDADES][HORAS_MAX], int horas) {
    int p = 0, h;
    char *nombres[4] = {"Emergencia", "Urgente", "No Urgente", "Control"};

    printf("\n--- Tabla de Casos por Hora ---\n");
    printf("Prioridad\\ Hora | ");
    h = 0;
    while (h < horas) {
        printf("H%d | ", h + 1);
        h++;
    }
    printf("\n-----------------------------------------\n");

    while (p < PRIORIDADES) {
        printf(" %-15.5s | ", nombres[p]);
        h = 0;
        while (h < horas) {
            printf("%d | ", casos[p][h]);
            h++;
        }
        printf("\n");
        p++;
    }
}

/* Lee un entero entre min y max inclusive, repite hasta que la entrada sea válida. */
int leer_entero_rango(const char *prompt, int min, int max) {
    int val;
    int r;
    int c;
    while (1) {
        printf("%s", prompt);
        r = scanf("%d", &val);
        /* Limpiar el buffer hasta nueva línea */
        while ((c = getchar()) != '\n' && c != EOF) { }
        if (r != 1) {
            printf("Entrada inválida. Intente de nuevo.\n");
            continue;
        }
        if (val < min || val > max) {
            printf("Valor fuera de rango (%d-%d). Intente de nuevo.\n", min, max);
            continue;
        }
        return val;
    }
}

/* Explicación rápida
Sección	                        Qué hace
capturarCasos	                Pide los casos por hora y prioridad usando while.
calcularTotales	                Suma cada fila de la matriz.
calcularTotalGeneral	        Suma todos los casos totales.
mostrarPorcentajes	            Calcula y muestra porcentajes de cada tipo.
calcularCarga	                Calcula tiempo total estimado.
mostrarAlertas	                Detecta la hora con más emergencias y genera alerta.
mostrarReporte	                Muestra la tabla completa de casos.
leer_entero_rango               Lee un entero entre min y max inclusive, repite hasta que la entrada sea válida.*/

/* Parte	                   Qué hace	                                                                 Explicación
#define	                       Define constantes	                                                     PRIORIDADES = 4 tipos de pacientes, HORAS_MAX = máximo de 12 horas.
capturarCasos	               Pide al usuario los casos por hora y prioridad	                         Usa dos ciclos while: el externo recorre horas, el interno recorre prioridades. Si se mete un número negativo, lo cambia a 0.
calcularTotales	               Suma todos los casos de cada prioridad	                                 Suma cada fila del arreglo 2D casos.
calcularTotalGeneral	       Suma todos los totales de prioridad	                                     Usa un puntero (int *totalGeneral) porque void no puede regresar valor directamente.
mostrarPorcentajes	           Calcula y muestra los porcentajes	                                     Usa switch para mostrar el texto según el índice (0=Emergencia, 1=Urgente...).
calcularCarga	               Calcula tiempo total de atención	                                         Multiplica casos * tiempo por prioridad y suma todo.
mostrarAlertas	               Detecta si hay sobrecarga	                                             Calcula la hora con más emergencias y si pasan el 15% del total, imprime alerta.
mostrarReporte	               Muestra una tabla de datos	                                             Muestra horas en columnas y prioridades en filas, usando solo while. */