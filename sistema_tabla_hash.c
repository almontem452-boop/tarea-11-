#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define TAM_TABLA 10
#define LON_NOMBRE 60
#define LON_USUARIO 30
#define LON_CORREO 60
typedef struct Usuario {
    int id;
    char nombre[LON_NOMBRE];
    char username[LON_USUARIO];
    char correo[LON_CORREO];
    struct Usuario *siguiente;
} Usuario;
typedef struct {
    Usuario *tabla[TAM_TABLA];
    int totalUsuarios;
    int colisiones;
} TablaHash;
void leerCadena(const char *mensaje, char *destino, int tam) {
    printf("%s", mensaje);
    if (fgets(destino, tam, stdin) != NULL) {
        destino[strcspn(destino, "\n")] = '\0';
    } else {
        destino[0] = '\0';
    }
}
int leerEntero(const char *mensaje) {
    char buffer[32];
    char *fin;
    long valor;
    while (1) {
        leerCadena(mensaje, buffer, sizeof(buffer));
        valor = strtol(buffer, &fin, 10);
        if (buffer[0] != '\0' && *fin == '\0') {
            return (int)valor;
        }
        printf("  Entrada invalida. Ingrese un numero entero.\n");
    }
}
int funcionHash(int id) {
    return id % TAM_TABLA;
}
void inicializar(TablaHash *th) {
    for (int i = 0; i < TAM_TABLA; i++) {
        th->tabla[i] = NULL;
    }
    th->totalUsuarios = 0;
    th->colisiones = 0;
}
Usuario *buscar(TablaHash *th, int id) {
    Usuario *actual = th->tabla[funcionHash(id)];
    while (actual != NULL) {
        if (actual->id == id) return actual;
        actual = actual->siguiente;
    }
    return NULL;
}
int insertar(TablaHash *th, int id, const char *nombre,
             const char *username, const char *correo) {
    if (buscar(th, id) != NULL) {
        return 0; /* ID duplicado */
    }
    Usuario *nuevo = (Usuario *)malloc(sizeof(Usuario));
    if (nuevo == NULL) return 0;
    nuevo->id = id;
    strncpy(nuevo->nombre, nombre, LON_NOMBRE - 1);
    nuevo->nombre[LON_NOMBRE - 1] = '\0';
    strncpy(nuevo->username, username, LON_USUARIO - 1);
    nuevo->username[LON_USUARIO - 1] = '\0';
    strncpy(nuevo->correo, correo, LON_CORREO - 1);
    nuevo->correo[LON_CORREO - 1] = '\0';
    nuevo->siguiente = NULL;
    int pos = funcionHash(id);
    if (th->tabla[pos] == NULL) {
        th->tabla[pos] = nuevo;
    } else {
        th->colisiones++;
        Usuario *actual = th->tabla[pos];
        while (actual->siguiente != NULL) actual = actual->siguiente;
        actual->siguiente = nuevo;
    }
    th->totalUsuarios++;
    return 1;
}
int eliminar(TablaHash *th, int id) {
    int pos = funcionHash(id);
    Usuario *actual = th->tabla[pos];
    Usuario *anterior = NULL;
    while (actual != NULL) {
        if (actual->id == id) {
            if (anterior == NULL) th->tabla[pos] = actual->siguiente;
            else anterior->siguiente = actual->siguiente;
            free(actual);
            th->totalUsuarios--;
            return 1;
        }
        anterior = actual;
        actual = actual->siguiente;
    }
    return 0;
}
void imprimirUsuario(const Usuario *u) {
    printf("  ID: %d | Nombre: %s | Usuario: %s | Correo: %s\n",
           u->id, u->nombre, u->username, u->correo);
}
void mostrarTodos(TablaHash *th) {
    printf("\n===== USUARIOS REGISTRADOS =====\n");
    if (th->totalUsuarios == 0) {
        printf("No hay usuarios registrados.\n");
        return;
    }
    for (int i = 0; i < TAM_TABLA; i++) {
        printf("\n[Posicion %d]", i);
        Usuario *actual = th->tabla[i];
        if (actual == NULL) {
            printf(" -> (vacia)\n");
            continue;
        }
        printf("\n");
        while (actual != NULL) {
            imprimirUsuario(actual);
            if (actual->siguiente != NULL) printf("      |\n      v\n");
            actual = actual->siguiente;
        }
    }
}
void mostrarPosicionesVacias(TablaHash *th) {
    int vacias = 0;
    printf("\nPosiciones vacias: ");
    for (int i = 0; i < TAM_TABLA; i++) {
        if (th->tabla[i] == NULL) {
            printf("%d ", i);
            vacias++;
        }
    }
    if (vacias == 0) printf("ninguna");
    printf("\nTotal de posiciones vacias: %d de %d\n", vacias, TAM_TABLA);
}
void liberarTabla(TablaHash *th) {
    for (int i = 0; i < TAM_TABLA; i++) {
        Usuario *actual = th->tabla[i];
        while (actual != NULL) {
            Usuario *temp = actual;
            actual = actual->siguiente;
            free(temp);
        }
        th->tabla[i] = NULL;
    }
    th->totalUsuarios = 0;
}
void opcionRegistrar(TablaHash *th) {
    char nombre[LON_NOMBRE], username[LON_USUARIO], correo[LON_CORREO];
    int id = leerEntero("ID de usuario (entero positivo): ");

    if (id <= 0) {
        printf("El ID debe ser un entero positivo.\n");
        return;
    }
    if (buscar(th, id) != NULL) {
        printf("Error: ya existe un usuario con el ID %d.\n", id);
        return;
    }
    leerCadena("Nombre completo: ", nombre, sizeof(nombre));
    leerCadena("Nombre de usuario: ", username, sizeof(username));
    leerCadena("Correo electronico: ", correo, sizeof(correo));

    if (insertar(th, id, nombre, username, correo)) {
        printf("Usuario registrado en la posicion %d.\n", funcionHash(id));
    } else {
        printf("No se pudo registrar el usuario.\n");
    }
}
void opcionBuscar(TablaHash *th) {
    int id = leerEntero("ID a buscar: ");
    Usuario *u = buscar(th, id);
    if (u == NULL) {
        printf("Usuario no encontrado.\n");
    } else {
        printf("Usuario encontrado en la posicion %d:\n", funcionHash(id));
        imprimirUsuario(u);
    }
}
void opcionModificar(TablaHash *th) {
    char buffer[LON_NOMBRE];
    int id = leerEntero("ID del usuario a modificar: ");
    Usuario *u = buscar(th, id);
    if (u == NULL) {
        printf("Usuario no encontrado.\n");
        return;
    }
    printf("Datos actuales:\n");
    imprimirUsuario(u);
    printf("(Presione Enter para conservar el valor actual. El ID no se modifica.)\n");

    leerCadena("Nuevo nombre completo: ", buffer, LON_NOMBRE);
    if (buffer[0] != '\0') strcpy(u->nombre, buffer);

    leerCadena("Nuevo nombre de usuario: ", buffer, LON_USUARIO);
    if (buffer[0] != '\0') strcpy(u->username, buffer);

    leerCadena("Nuevo correo electronico: ", buffer, LON_CORREO);
    if (buffer[0] != '\0') strcpy(u->correo, buffer);

    printf("Usuario actualizado:\n");
    imprimirUsuario(u);
}
void opcionEliminar(TablaHash *th) {
    int id = leerEntero("ID del usuario a eliminar: ");
    if (eliminar(th, id)) printf("Usuario eliminado correctamente.\n");
    else printf("Usuario no encontrado.\n");
}
void cargarDatosPrueba(TablaHash *th) {
    struct { int id; const char *nom, *usr, *mail; } datos[] = {
        {101, "Ana Perez",        "aperez",   "ana.perez@mail.com"},
        {111, "Luis Gomez",       "lgomez",   "luis.gomez@mail.com"},     
        {121, "Maria Lopez",      "mlopez",   "maria.lopez@mail.com"},   
        {131, "Carlos Ruiz",      "cruiz",    "carlos.ruiz@mail.com"},    
        {102, "Sofia Diaz",       "sdiaz",    "sofia.diaz@mail.com"},
        {112, "Pedro Nunez",      "pnunez",   "pedro.nunez@mail.com"},    
        {122, "Laura Castro",     "lcastro",  "laura.castro@mail.com"},   
        {104, "Jorge Mena",       "jmena",    "jorge.mena@mail.com"},
        {105, "Elena Rojas",      "erojas",   "elena.rojas@mail.com"},
        {115, "Marcos Vega",      "mvega",    "marcos.vega@mail.com"},    
        {107, "Rosa Medina",      "rmedina",  "rosa.medina@mail.com"},
        {117, "Diego Salas",      "dsalas",   "diego.salas@mail.com"},    
        {108, "Paula Reyes",      "preyes",   "paula.reyes@mail.com"},
        {109, "Andres Cruz",      "acruz",    "andres.cruz@mail.com"},
        {110, "Valeria Soto",     "vsoto",    "valeria.soto@mail.com"},
        {120, "Hector Paredes",   "hparedes", "hector.paredes@mail.com"}  
    };
    int n = (int)(sizeof(datos) / sizeof(datos[0]));
    int cargados = 0;
    for (int i = 0; i < n; i++) {
        if (insertar(th, datos[i].id, datos[i].nom, datos[i].usr, datos[i].mail)) {
            cargados++;
        }
    }
    printf("Se cargaron %d usuarios de prueba (los ya existentes se omiten).\n", cargados);
}
void mostrarMenu(void) {
    printf("\n=========== GESTION DE USUARIOS (TABLA HASH) ===========\n");
    printf(" 1. Registrar usuario\n");
    printf(" 2. Buscar usuario por ID\n");
    printf(" 3. Modificar usuario\n");
    printf(" 4. Eliminar usuario\n");
    printf(" 5. Mostrar todos los usuarios\n");
    printf(" 6. Mostrar cantidad total de usuarios\n");
    printf(" 7. Mostrar cantidad de colisiones\n");
    printf(" 8. Mostrar posiciones vacias\n");
    printf(" 9. Cargar datos de prueba (16 usuarios, con colisiones)\n");
    printf(" 0. Salir\n");
    printf("========================================================\n");
}
int main(void) {
    TablaHash th;
    int opcion;
    inicializar(&th);
    do {
        mostrarMenu();
        opcion = leerEntero("Seleccione una opcion: ");
        switch (opcion) {
            case 1: opcionRegistrar(&th); break;
            case 2: opcionBuscar(&th); break;
            case 3: opcionModificar(&th); break;
            case 4: opcionEliminar(&th); break;
            case 5: mostrarTodos(&th); break;
            case 6: printf("\nTotal de usuarios registrados: %d\n", th.totalUsuarios); break;
            case 7: printf("\nColisiones producidas durante las inserciones: %d\n", th.colisiones); break;
            case 8: mostrarPosicionesVacias(&th); break;
            case 9: cargarDatosPrueba(&th); break;
            case 0: printf("\nSaliendo del sistema...\n"); break;
            default: printf("Opcion invalida.\n");
        }
    } while (opcion != 0);
    liberarTabla(&th);
    return 0;
}