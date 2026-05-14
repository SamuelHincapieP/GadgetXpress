#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>

// Estructura del producto
struct Producto {
    char codigo[20];
    char nombre[50];
    int cantidad;
};

// ================= FUNCIONES DE AYUDA =================

// Buscar producto por código
int buscarProducto(struct Producto inventario[], int total, char codigo[]) {
    int i;

    for (i = 0; i < total; i++) {
        if (strcmp(inventario[i].codigo, codigo) == 0) {
            return i;
        }
    }

    return -1;
}

// ================= FUNCIONES PRINCIPALES =================

// Mostrar menú
void mostrarMenu() {
    printf("\n===== SISTEMA DE INVENTARIO =====\n");
    printf("1. Agregar producto\n");
    printf("2. Listar productos\n");
    printf("3. Actualizar cantidad\n");
    printf("4. Reporte de bajo inventario\n");
    printf("5. Salir\n");
    printf("Seleccione una opcion: ");
}

// Agregar producto
void agregarProducto(struct Producto inventario[], int* total) {
    struct Producto nuevo;

    printf("\nIngrese el codigo del producto: ");
    scanf("%s", nuevo.codigo);

    // Verificar si ya existe
    if (buscarProducto(inventario, *total, nuevo.codigo) != -1) {
        printf("Error: el producto ya existe.\n");
        return;
    }

    printf("Ingrese el nombre del producto: ");
    scanf(" %[^\n]", nuevo.nombre);

    printf("Ingrese la cantidad: ");
    scanf("%d", &nuevo.cantidad);

    inventario[*total] = nuevo;
    (*total)++;

    printf("Producto agregado correctamente.\n");
}

// Listar productos
void listarProductos(struct Producto inventario[], int total) {
    int i;

    if (total == 0) {
        printf("\nNo hay productos en el inventario.\n");
        return;
    }

    printf("\n===== LISTA DE PRODUCTOS =====\n");

    for (i = 0; i < total; i++) {
        printf("Codigo: %s\n", inventario[i].codigo);
        printf("Nombre: %s\n", inventario[i].nombre);
        printf("Cantidad: %d\n", inventario[i].cantidad);
        printf("-----------------------------\n");
    }
}

// Actualizar cantidad
void actualizarCantidad(struct Producto inventario[], int total) {
    char codigo[20];
    int posicion;
    int nuevaCantidad;

    printf("\nIngrese el codigo del producto: ");
    scanf("%s", codigo);

    posicion = buscarProducto(inventario, total, codigo);

    if (posicion == -1) {
        printf("Producto no encontrado.\n");
        return;
    }

    printf("Ingrese la nueva cantidad: ");
    scanf("%d", &nuevaCantidad);

    inventario[posicion].cantidad = nuevaCantidad;

    printf("Cantidad actualizada correctamente.\n");
}

// Reporte de bajo inventario
void reporteBajoInventario(struct Producto inventario[], int total) {
    int limite;
    int i;
    int encontrado = 0;

    printf("\nIngrese el limite minimo: ");
    scanf("%d", &limite);

    printf("\n===== PRODUCTOS CON BAJO INVENTARIO =====\n");

    for (i = 0; i < total; i++) {
        if (inventario[i].cantidad < limite) {

            printf("Codigo: %s\n", inventario[i].codigo);
            printf("Nombre: %s\n", inventario[i].nombre);
            printf("Cantidad: %d\n", inventario[i].cantidad);
            printf("-----------------------------\n");

            encontrado = 1;
        }
    }

    if (encontrado == 0) {
        printf("No hay productos con bajo inventario.\n");
    }
}

// ================= FUNCIÓN MAIN =================

int main() {

    struct Producto inventario[100];
    int total = 0;
    int opcion;

    do {

        mostrarMenu();
        scanf("%d", &opcion);

        switch (opcion) {

        case 1:
            agregarProducto(inventario, &total);
            break;

        case 2:
            listarProductos(inventario, total);
            break;

        case 3:
            actualizarCantidad(inventario, total);
            break;

        case 4:
            reporteBajoInventario(inventario, total);
            break;

        case 5:
            printf("Saliendo del programa...\n");
            break;

        default:
            printf("Opcion invalida.\n");
        }

    } while (opcion != 5);

    return 0;
}