#include <stdio.h>
#include <string.h>
#include <atmi.h>
#include <fml32.h>
#include "variables.flds.h"

void empaquetar_datos_insert(FBFR32 *sendbuf);
void empaquetar_datos_select(FBFR32 *sendbuf);
void empaquetar_datos_update(FBFR32 *sendbuf);
void empaquetar_datos_delete(FBFR32 *sendbuf);

int main(int argc, char *argv[]) {
    FBFR32 *sendbuf;
    long rcvlen;
    int opcion_menu = 0; // Se declara la variable para el switch

    // Python leerá esto como parte del flujo inicial
    printf("🦈🦈 de Operaciones Distribuidas - Tiburones 🦈🦈\n");
    printf("1. Insert | 2. Select | 3. Update | 4. Delete\n");
    printf("Seleccione una opcion: "); 
    
    // Aquí se lee el primer parámetro enviado por Python ({opcion_menu}\n)
    if (scanf("%d", &opcion_menu) != 1) {
        printf("Error al leer la opcion del menu\n");
        return 1;
    }

    if (tpinit((TPINIT *) NULL) == -1) {
        printf("Error en tpinit, tperrno = %d\n", tperrno);
        return 1;
    }

    sendbuf = (FBFR32 *)tpalloc("FML32", NULL, 2048);
    if (sendbuf == NULL) {
        printf("Error asignando buffer FML32\n");
        tpterm();
        return 1;
    }

    switch (opcion_menu) {
        case 1:
            printf("\n--- iniciando INSERT ---\n");
            Finit32(sendbuf, Fsizeof32(sendbuf));
            empaquetar_datos_insert(sendbuf);
            if (tpcall("INSERT_FML32", (char *)sendbuf, 0, (char **)&sendbuf, &rcvlen, 0) == -1) {
                printf("Error en tpcall insert: tperrno = %d\n", tperrno);
            } else {
                printf("Operacion INSERT exitosa.\n");
            }
            break;

        case 2:
            printf("\n--- iniciando select ---\n");
            Finit32(sendbuf, Fsizeof32(sendbuf));
            
            // Aquí se consumirá el segundo parámetro ({id_buscar}\n) como el nombre
            empaquetar_datos_select(sendbuf);
        
            char nombre_busqueda[50];
            Fget32(sendbuf, NOMBRE, 0, nombre_busqueda, 0);
            printf("query select -> buscando al tiburon: %s\n", nombre_busqueda);
        
            if (tpcall("SELECT_FML32", (char *)sendbuf, 0, (char **)&sendbuf, &rcvlen, 0) == -1) {
                printf("error en tpcall select: tperrno = %d\n", tperrno);
            } else {
                printf("operacion select exitosa.\n");
                
                char nombre_recuperado[50] = {0};
                char genero_recuperado[3] = {0};
                char etapa_recuperada[50] = {0};
                
                Fget32(sendbuf, NOMBRE, 0, nombre_recuperado, 0);
                Fget32(sendbuf, GENERO, 0, genero_recuperado, 0);
                Fget32(sendbuf, ETAPA, 0, etapa_recuperada, 0);
                
                printf("resultado select -> nombre: %s, genero: %s, etapa: %s\n", nombre_recuperado, genero_recuperado, etapa_recuperada);
            }
            break; // Corregida la posición del break y la llave de cierre

        case 3:
            printf("\n--- iniciando update ---\n");
            Finit32(sendbuf, Fsizeof32(sendbuf));
            empaquetar_datos_update(sendbuf);
            
            char nombre_update[50];
            char genero_nuevo[3];
            Fget32(sendbuf, NOMBRE, 0, nombre_update, 0);
            Fget32(sendbuf, GENERO, 0, genero_nuevo, 0);
            
            printf("query update -> registro a modificar: %s\n", nombre_update);
            printf("query update -> nuevo valor de genero: %s\n", genero_nuevo);
        
            if (tpcall("UPDATE_FML32", (char *)sendbuf, 0, (char **)&sendbuf, &rcvlen, 0) == -1) {
                printf("error en tpcall update: tperrno = %d\n", tperrno);
            } else {
                printf("operacion update exitosa.\n");
                
                char genero_confirmado[3];
                Fget32(sendbuf, GENERO, 0, genero_confirmado, 0);
                
                printf("resultado update -> el registro %s ahora tiene genero %s\n", nombre_update, genero_confirmado);
            }
            break;

        case 4:
            printf("\n--- iniciando delete ---\n");
            Finit32(sendbuf, Fsizeof32(sendbuf));
            empaquetar_datos_delete(sendbuf);
            
            if (tpcall("DELETE_FML32", (char *)sendbuf, 0, (char **)&sendbuf, &rcvlen, 0) == -1) {
                printf("Error en tpcall delete: tperrno = %d\n", tperrno);
            } else {
                printf("Operacion DELETE exitosa.\n");
            }
            break;

        default:
            printf("Opcion no valida\n");
            tpfree((char *)sendbuf);
            tpterm();
            return 1;
    }

    // Liberación de recursos global al terminar exitosamente un caso válido
    tpfree((char *)sendbuf);
    tpterm();
    return 0;
}

void empaquetar_datos_insert(FBFR32 *sendbuf) {
    char nombre[50], genero[3], etapa[50], descripcion[100];
    long pies, pulgadas, id_especie;

    printf("ingrese el nombre: "); scanf(" %[^\n]", nombre);
    printf("ingrese el genero: "); scanf(" %[^\n]", genero);
    printf("ingrese la etapa: "); scanf(" %[^\n]", etapa);
    printf("ingrese tamano en pies: "); scanf("%ld", &pies);
    printf("ingrese tamano en pulgadas: "); scanf("%ld", &pulgadas);
    printf("ingrese una descripcion: "); scanf(" %[^\n]", descripcion);
    printf("ingrese el id de la especie: "); scanf("%ld", &id_especie);

    Fadd32(sendbuf, NOMBRE, nombre, 0);
    Fadd32(sendbuf, GENERO, genero, 0);
    Fadd32(sendbuf, ETAPA, etapa, 0);
    Fadd32(sendbuf, PIES, (char *)&pies, 0);
    Fadd32(sendbuf, PULGADAS, (char *)&pulgadas, 0);
    Fadd32(sendbuf, DESCRIPCION, descripcion, 0);
    Fadd32(sendbuf, ID_ESPECIE, (char *)&id_especie, 0);
}

void empaquetar_datos_select(FBFR32 *sendbuf) {
    char nombre[50];
    printf("Ingrese el nombre del tiburon a buscar: ");
    scanf(" %[^\n]", nombre);
    Fadd32(sendbuf, NOMBRE, nombre, 0);
}

void empaquetar_datos_update(FBFR32 *sendbuf) {
    char nombre[50];
    char genero[3];
    
    printf("Ingrese el nombre del tiburon a actualizar: ");
    scanf(" %[^\n]", nombre);
    printf("Ingrese el nuevo genero (M/F): ");
    scanf(" %[^\n]", genero);
    
    Fadd32(sendbuf, NOMBRE, nombre, 0);
    Fadd32(sendbuf, GENERO, genero, 0);
}

void empaquetar_datos_delete(FBFR32 *sendbuf) {
    char nombre[50];
    
    printf("Ingrese el nombre del tiburon a eliminar: ");
    scanf(" %[^\n]", nombre);
    
    Fadd32(sendbuf, NOMBRE, nombre, 0);
}