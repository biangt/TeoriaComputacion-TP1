/* ============================================================
   Trabajo Practico N.1-Laboratorio - Teoria de la Computacion
   Universidad Nacional Villa Mercedes
   Tema: Listas Enlazadas (Simple y Doble)
/* ============================================================
   PARTE 1: LISTA ENLAZADA SIMPLE
   ============================================================ */
#include <stdio.h>
#include <stdlib.h>  /* malloc, free, realloc */
#include <time.h>    /* clock() para medir tiempos */

/* Definicion del nodo de la lista simple */
struct nodoSimple {
    int dato;                    /* el valor que guarda el nodo */
    struct nodoSimple *ptrSig;   /* apunta al siguiente nodo */
};


typedef struct nodoSimple NodoSimple;/* sinónimo para la estructura nodoLista */
typedef NodoSimple *ptrNodoSimple;

/* ----------------------------------------------------------
   Funcion: crearNodoSimple
   Descripcion: Reserva memoria para un nuevo nodo simple
                y le asigna el valor recibido.
   Retorna: puntero al nuevo nodo, o NULL si no hay memoria.
   ---------------------------------------------------------- */
ptrNodoSimple crearNodoSimple( int valor ) {
    /* malloc reserva en el "heap" (memoria dinamica) el espacio
       necesario para UN nodo. Si no hay memoria, devuelve NULL. */
    ptrNodoSimple ptrNuevo = malloc( sizeof( NodoSimple ) );

    if ( ptrNuevo != NULL ) {
        (*ptrNuevo).dato   = valor;  /* guardamos el valor */
        (*ptrNuevo).ptrSig = NULL;   /* por ahora no apunta a nadie */
    } else {
        printf( "ERROR: No hay memoria disponible para crear el nodo.\n" );
    }

    return ptrNuevo;
} /* fin crearNodoSimple */


/* ----------------------------------------------------------
   Funcion: insertarInicioSimple
   Descripcion: Inserta un nuevo nodo AL INICIO de la lista.
   ---------------------------------------------------------- */
void insertarInicioSimple( ptrNodoSimple *ptrS, int valor ) {
    /* ptrS es un puntero al puntero "cabeza" de la lista.
       Lo necesitamos con ** para poder MODIFICAR la cabeza. */
    ptrNodoSimple ptrNuevo = crearNodoSimple( valor );

    if ( ptrNuevo != NULL ) {
        /* El nuevo nodo apunta a quien era el primero antes */
        (*ptrNuevo).ptrSig = *ptrS;
        /* Ahora la cabeza de la lista ES el nuevo nodo */
        *ptrS = ptrNuevo;
    }
} /* fin insertarInicioSimple */


/* ----------------------------------------------------------
   Funcion: insertarFinalSimple
   Descripcion: Inserta un nuevo nodo AL FINAL de la lista.
   ---------------------------------------------------------- */
void insertarFinalSimple( ptrNodoSimple *ptrS, int valor ) {
    ptrNodoSimple ptrNuevo  = crearNodoSimple( valor );
    ptrNodoSimple ptrActual = *ptrS;  /* empezamos desde la cabeza */

    if ( ptrNuevo == NULL ) return;  /* no hay memoria, salimos */

    /* Caso especial: la lista esta vacia */
    if ( ptrActual == NULL ) {
        *ptrS = ptrNuevo;  /* el nuevo nodo ES la lista entera */
        return;
    }

    /* Avanzamos hasta el ULTIMO nodo (el que apunta a NULL) */
    while ( (*ptrActual).ptrSig != NULL ) {
        ptrActual = (*ptrActual).ptrSig;
    }

    /* Ahora ptrActual es el ultimo. Lo hacemos apuntar al nuevo nodo */
    (*ptrActual).ptrSig = ptrNuevo;
} /* fin insertarFinalSimple */


/* ----------------------------------------------------------
   Funcion: contarNodosSimple
   Descripcion: Cuenta cuantos nodos tiene la lista.
                La usamos para validar que la posicion sea
                realmente intermedia (ni 0 ni el ultimo).
   ---------------------------------------------------------- */
int contarNodosSimple( ptrNodoSimple ptrS ) {
    int cuenta = 0;
    ptrNodoSimple ptrActual = ptrS;

    while ( ptrActual != NULL ) {
        cuenta++;
        ptrActual = (*ptrActual).ptrSig;
    }
    return cuenta;
} /* fin contarNodosSimple */


/* ----------------------------------------------------------
   Funcion: insertarIntermediaSimple
   Descripcion: Inserta un nodo en la posicion INTERMEDIA
                calculada automaticamente segun estas reglas:
                (Si son pares, inserta en el siguiente)
   ---------------------------------------------------------- */
void insertarIntermediaSimple( ptrNodoSimple *ptrS, int valor ) {
    int total = contarNodosSimple( *ptrS );

    if ( total < 2 ) {
        printf( "La lista necesita al menos 2 elementos para insertar\n" );
        printf( "en posicion intermedia. Actualmente tiene %d nodo(s).\n\n", total );
        return;
    }
    int pasos = total / 2;   /* cantidad de avances desde la cabeza */
    ptrNodoSimple ptrNuevo  = crearNodoSimple( valor );
    ptrNodoSimple ptrActual = *ptrS;
    int i;

    if ( ptrNuevo == NULL ) return;

    /* Avanzamos (pasos - 1) veces: llegamos al nodo del medio
       Nota: avanzamos pasos-1 porque empezamos YA parados en el nodo 0 */
    for ( i = 0; i < pasos - 1; i++ ) {
        ptrActual = (*ptrActual).ptrSig;
    }

    /* Insertamos el nuevo DESPUES del nodo del medio */
    (*ptrNuevo).ptrSig  = (*ptrActual).ptrSig;
    (*ptrActual).ptrSig = ptrNuevo;

    printf( "Valor %d insertado despues del nodo medio (posicion %d de %d).\n\n",
            valor, pasos, total );
} /* fin insertarIntermediaSimple */


/* ----------------------------------------------------------
   Funcion: eliminarInicioSimple
   Descripcion: Elimina el primer nodo de la lista.
   ---------------------------------------------------------- */
void eliminarInicioSimple( ptrNodoSimple *ptrS ) {
    if ( *ptrS == NULL ) {
        printf( "La lista esta vacia. No se puede eliminar.\n" );
        return;
    }

    ptrNodoSimple ptrTemp = *ptrS;       /* guardamos el nodo a eliminar */
    *ptrS = (*(*ptrS)).ptrSig;           /* la cabeza pasa al siguiente */
    free( ptrTemp );                     /* liberamos la memoria del nodo */
    printf( "Elemento del inicio eliminado.\n" );
} /* fin eliminarInicioSimple */


/* ----------------------------------------------------------
   Funcion: eliminarFinalSimple
   Descripcion: Elimina el ultimo nodo de la lista.
   ---------------------------------------------------------- */
void eliminarFinalSimple( ptrNodoSimple *ptrS ) {
    if ( *ptrS == NULL ) {
        printf( "La lista esta vacia. No se puede eliminar.\n" );
        return;
    }

    /* Caso especial: solo hay un nodo */
    if ( (*(*ptrS)).ptrSig == NULL ) {
        free( *ptrS );
        *ptrS = NULL;
        printf( "Ultimo elemento eliminado. Lista ahora vacia.\n" );
        return;
    }

    /* Buscamos el nodo ANTERIOR al ultimo */
    ptrNodoSimple ptrAnterior = *ptrS;
    ptrNodoSimple ptrActual   = (*(*ptrS)).ptrSig;

    while ( (*ptrActual).ptrSig != NULL ) {
        ptrAnterior = ptrActual;
        ptrActual   = (*ptrActual).ptrSig;
    }

    /* ptrActual es el ultimo: lo desenganchamos y liberamos */
    (*ptrAnterior).ptrSig = NULL;
    free( ptrActual );
    printf( "Ultimo elemento eliminado.\n" );
} /* fin eliminarFinalSimple */


/* ----------------------------------------------------------
   Funcion: eliminarIntermediaSimple
   Descripcion: Elimina el nodo en la posicion INTERMEDIA,
                calculada automaticamente igual que la insercion:
                posicion del medio = total / 2 (division entera).
   ---------------------------------------------------------- */
void eliminarIntermediaSimple( ptrNodoSimple *ptrS ) {
    int total = contarNodosSimple( *ptrS );

    if ( total < 3 ) {
        printf( "La lista necesita al menos 3 elementos para eliminar\n" );
        printf( "un nodo intermedio. Actualmente tiene %d nodo(s).\n\n", total );
        return;
    }

    /* El nodo del medio esta en la posicion total/2 */
    int posicion = total / 2;
    ptrNodoSimple ptrAnterior = *ptrS;
    ptrNodoSimple ptrActual   = (*(*ptrS)).ptrSig;
    int i;

    /* Avanzamos hasta llegar al nodo anterior al del medio */
    for ( i = 0; i < posicion - 1; i++ ) {
        ptrAnterior = ptrActual;
        ptrActual   = (*ptrActual).ptrSig;
    }

    /* ptrActual es el nodo del medio: lo desenganchamos y liberamos */
    (*ptrAnterior).ptrSig = (*ptrActual).ptrSig;
    free( ptrActual );
    printf( "Nodo intermedio (posicion %d de %d) eliminado.\n\n", posicion, total );
} /* fin eliminarIntermediaSimple */


/* ----------------------------------------------------------
   Funcion: buscarSimple
   Descripcion: Recorre la lista buscando un valor.
   Retorna: 1 si lo encontro, 0 si no.
   ---------------------------------------------------------- */
int buscarSimple( ptrNodoSimple ptrS, int valor ) {
    ptrNodoSimple ptrActual = ptrS;
    int posicion = 0;

    while ( ptrActual != NULL ) {
        if ( (*ptrActual).dato == valor ) {
            printf( "Valor %d encontrado en posicion %d.\n", valor, posicion );
            return 1;  /* encontrado */
        }
        ptrActual = (*ptrActual).ptrSig;
        posicion++;
    }

    printf( "Valor %d NO encontrado en la lista.\n", valor );
    return 0;  /* no encontrado */
} /* fin buscarSimple */


/* ----------------------------------------------------------
   Funcion: imprimirListaSimple
   Descripcion: Muestra todos los elementos de la lista.
   ---------------------------------------------------------- */
void imprimirListaSimple( ptrNodoSimple ptrActual ) {
    if ( ptrActual == NULL ) {
        printf( "La lista simple esta vacia.\n\n" );
        return;
    }

    printf( "Lista simple: " );
    while ( ptrActual != NULL ) {
        printf( "%d --> ", (*ptrActual).dato );
        ptrActual = (*ptrActual).ptrSig;
    }
    printf( "NULL\n\n" );
} /* fin imprimirListaSimple */


/* ----------------------------------------------------------
   Funcion: liberarListaSimple
   Descripcion: Libera TODA la memoria de la lista.
                Importante para no tener "memory leaks".
   ---------------------------------------------------------- */
void liberarListaSimple( ptrNodoSimple *ptrS ) {
    ptrNodoSimple ptrActual = *ptrS;
    ptrNodoSimple ptrTemp;

    while ( ptrActual != NULL ) {
        ptrTemp   = ptrActual;
        ptrActual = (*ptrActual).ptrSig;
        free( ptrTemp );
    }
    *ptrS = NULL;
} /* fin liberarListaSimple */


/* ============================================================
   PARTE 2: LISTA DOBLEMENTE ENLAZADA
   ============================================================*/

struct nodoDoble {
    int dato;
    struct nodoDoble *ptrAnt;  /* apunta al nodo ANTERIOR */
    struct nodoDoble *ptrSig;  /* apunta al nodo SIGUIENTE */
};

typedef struct nodoDoble NodoDoble;
typedef NodoDoble *ptrNodoDoble;


/* ----------------------------------------------------------
   Funcion: crearNodoDoble
   ---------------------------------------------------------- */
ptrNodoDoble crearNodoDoble( int valor ) {
    ptrNodoDoble ptrNuevo = malloc( sizeof( NodoDoble ) );

    if ( ptrNuevo != NULL ) {
        (*ptrNuevo).dato   = valor;
        (*ptrNuevo).ptrAnt = NULL;
        (*ptrNuevo).ptrSig = NULL;
    } else {
        printf( "ERROR: No hay memoria para el nodo.\n" );
    }

    return ptrNuevo;
} /* fin crearNodoDoble */


/* ----------------------------------------------------------
   Funcion: insertarInicioDoble
   ---------------------------------------------------------- */
void insertarInicioDoble( ptrNodoDoble *ptrS, int valor ) {
    ptrNodoDoble ptrNuevo = crearNodoDoble( valor );

    if ( ptrNuevo == NULL ) return;

    if ( *ptrS != NULL ) {
        /* El primer nodo actual pasa a ser el segundo */
        (*(*ptrS)).ptrAnt = ptrNuevo;   /* el antiguo primero apunta atras al nuevo */
    }
    (*ptrNuevo).ptrSig = *ptrS;  /* el nuevo apunta adelante al antiguo primero */
    *ptrS = ptrNuevo;            /* el nuevo es ahora la cabeza */
} /* fin insertarInicioDoble */


/* ----------------------------------------------------------
   Funcion: insertarFinalDoble
   ---------------------------------------------------------- */
void insertarFinalDoble( ptrNodoDoble *ptrS, int valor ) {
    ptrNodoDoble ptrNuevo  = crearNodoDoble( valor );
    ptrNodoDoble ptrActual = *ptrS;

    if ( ptrNuevo == NULL ) return;

    if ( ptrActual == NULL ) {
        *ptrS = ptrNuevo;
        return;
    }

    /* Llegamos al ultimo nodo */
    while ( (*ptrActual).ptrSig != NULL ) {
        ptrActual = (*ptrActual).ptrSig;
    }

    /* Enlazamos en ambas direcciones */
    (*ptrActual).ptrSig = ptrNuevo;
    (*ptrNuevo).ptrAnt  = ptrActual;
} /* fin insertarFinalDoble */


/* ----------------------------------------------------------
   Funcion: contarNodosDoble
   ---------------------------------------------------------- */
int contarNodosDoble( ptrNodoDoble ptrS ) {
    int cuenta = 0;
    ptrNodoDoble ptrActual = ptrS;

    while ( ptrActual != NULL ) {
        cuenta++;
        ptrActual = (*ptrActual).ptrSig;
    }
    return cuenta;
} /* fin contarNodosDoble */


/* ----------------------------------------------------------
   Funcion: insertarIntermediaDoble
   Descripcion: Igual que insertarIntermediaSimple pero para
                la lista doblemente enlazada. Calcula sola
                la posicion del medio y actualiza los punteros
                ptrAnt y ptrSig en ambas direcciones.

                Ejemplo impar - [1, 2, 3]:
                  total/2 = 1 -> medio es nodo[1] = 2
                  Resultado: [1, 2, NUEVO, 3]

                Ejemplo par - [1, 2, 3, 4]:
                  total/2 = 2 -> medio es nodo[1] = 2
                  (avanzamos pasos-1 = 1 vez)
                  Resultado: [1, 2, NUEVO, 3, 4]
   ---------------------------------------------------------- */
void insertarIntermediaDoble( ptrNodoDoble *ptrS, int valor ) {
    int total = contarNodosDoble( *ptrS );

    if ( total < 2 ) {
        printf( "La lista doble necesita al menos 2 elementos para insertar\n" );
        printf( "en posicion intermedia. Actualmente tiene %d nodo(s).\n\n", total );
        return;
    }

    int pasos = total / 2;
    ptrNodoDoble ptrNuevo  = crearNodoDoble( valor );
    ptrNodoDoble ptrActual = *ptrS;
    int i;

    if ( ptrNuevo == NULL ) return;

    /* Llegamos al nodo del medio */
    for ( i = 0; i < pasos - 1; i++ ) {
        ptrActual = (*ptrActual).ptrSig;
    }

    /* ptrActual = nodo del medio. Insertamos DESPUES de el.
       ptrSiguiente = el nodo que estaba despues del medio. */
    ptrNodoDoble ptrSiguiente = (*ptrActual).ptrSig;

    /* Enlazamos en ambas direcciones:
       ptrActual <--> ptrNuevo <--> ptrSiguiente */
    (*ptrActual).ptrSig  = ptrNuevo;
    (*ptrNuevo).ptrAnt   = ptrActual;
    (*ptrNuevo).ptrSig   = ptrSiguiente;

    if ( ptrSiguiente != NULL ) {
        (*ptrSiguiente).ptrAnt = ptrNuevo;
    }

    printf( "Valor %d insertado despues del nodo medio (posicion %d de %d, lista doble).\n\n",
            valor, pasos, total );
} /* fin insertarIntermediaDoble */


/* ----------------------------------------------------------
   Funcion: eliminarInicioDoble
   ---------------------------------------------------------- */
void eliminarInicioDoble( ptrNodoDoble *ptrS ) {
    if ( *ptrS == NULL ) {
        printf( "La lista doble esta vacia.\n" );
        return;
    }

    ptrNodoDoble ptrTemp = *ptrS;
    *ptrS = (*(*ptrS)).ptrSig;

    if ( *ptrS != NULL ) {
        (*(*ptrS)).ptrAnt = NULL;  /* el nuevo primero ya no tiene anterior */
    }

    free( ptrTemp );
    printf( "Inicio de lista doble eliminado.\n" );
} /* fin eliminarInicioDoble */


/* ----------------------------------------------------------
   Funcion: eliminarFinalDoble
   Nota: Si tuvieramos un puntero a la COLA seria O(1).
   ---------------------------------------------------------- */
void eliminarFinalDoble( ptrNodoDoble *ptrS ) {
    if ( *ptrS == NULL ) {
        printf( "La lista doble esta vacia.\n" );
        return;
    }

    ptrNodoDoble ptrActual = *ptrS;

    while ( (*ptrActual).ptrSig != NULL ) {
        ptrActual = (*ptrActual).ptrSig;
    }

    /* ptrActual es el ultimo */
    if ( (*ptrActual).ptrAnt != NULL ) {
        (*(*ptrActual).ptrAnt).ptrSig = NULL;
    } else {
        /* Era el unico nodo */
        *ptrS = NULL;
    }

    free( ptrActual );
    printf( "Final de lista doble eliminado.\n" );
} /* fin eliminarFinalDoble */


/* ----------------------------------------------------------
   Funcion: eliminarIntermediaDoble
   Descripcion: Elimina el nodo intermedio de la lista doble,
                calculado automaticamente (posicion = total/2).
                Actualiza ptrAnt y ptrSig del nodo anterior
                y siguiente al eliminado.(Necesita al menos 3 nodos)
   ---------------------------------------------------------- */
void eliminarIntermediaDoble( ptrNodoDoble *ptrS ) {
    int total = contarNodosDoble( *ptrS );

    if ( total < 3 ) {
        printf( "La lista doble necesita al menos 3 elementos para eliminar\n" );
        printf( "un nodo intermedio. Actualmente tiene %d nodo(s).\n\n", total );
        return;
    }

    int posicion = total / 2;
    ptrNodoDoble ptrActual = *ptrS;
    int i;

    /* Avanzamos hasta el nodo del medio */
    for ( i = 0; i < posicion; i++ ) {
        ptrActual = (*ptrActual).ptrSig;
    }

    /* Desenganchamos en ambas direcciones:
       nodo anterior --> saltea ptrActual --> nodo siguiente
       nodo siguiente --> saltea ptrActual --> nodo anterior */
    if ( (*ptrActual).ptrAnt != NULL ) {
        (*(*ptrActual).ptrAnt).ptrSig = (*ptrActual).ptrSig;
    }
    if ( (*ptrActual).ptrSig != NULL ) {
        (*(*ptrActual).ptrSig).ptrAnt = (*ptrActual).ptrAnt;
    }

    free( ptrActual );
    printf( "Nodo intermedio (posicion %d de %d) eliminado (lista doble).\n\n", posicion, total );
} /* fin eliminarIntermediaDoble */


/* ----------------------------------------------------------
   Funcion: buscarDoble
   ---------------------------------------------------------- */
int buscarDoble( ptrNodoDoble ptrS, int valor ) {
    ptrNodoDoble ptrActual = ptrS;
    int posicion = 0;

    while ( ptrActual != NULL ) {
        if ( (*ptrActual).dato == valor ) {
            printf( "Valor %d encontrado en posicion %d (lista doble).\n", valor, posicion );
            return 1;
        }
        ptrActual = (*ptrActual).ptrSig;
        posicion++;
    }

    printf( "Valor %d NO encontrado en la lista doble.\n", valor );
    return 0;
} /* fin buscarDoble */


/* ----------------------------------------------------------
   Funcion: imprimirListaDoble
   Mostramos los elementos en los DOS sentidos.
   ---------------------------------------------------------- */
void imprimirListaDoble( ptrNodoDoble ptrActual ) {
    if ( ptrActual == NULL ) {
        printf( "La lista doble esta vacia.\n\n" );
        return;
    }

    printf( "Lista doble (adelante): " );
    ptrNodoDoble ptrUltimo = NULL;

    while ( ptrActual != NULL ) {
        printf( "%d <--> ", (*ptrActual).dato );
        ptrUltimo = ptrActual;
        ptrActual = (*ptrActual).ptrSig;
    }
    printf( "NULL\n" );

    /* Ahora imprimimos hacia ATRAS usando ptrUltimo */
    printf( "Lista doble (atras):    " );
    while ( ptrUltimo != NULL ) {
        printf( "%d <--> ", (*ptrUltimo).dato );
        ptrUltimo = (*ptrUltimo).ptrAnt;
    }
    printf( "NULL\n\n" );
} /* fin imprimirListaDoble */


/* ----------------------------------------------------------
   Funcion: liberarListaDoble
   ---------------------------------------------------------- */
void liberarListaDoble( ptrNodoDoble *ptrS ) {
    ptrNodoDoble ptrActual = *ptrS;
    ptrNodoDoble ptrTemp;

    while ( ptrActual != NULL ) {
        ptrTemp   = ptrActual;
        ptrActual = (*ptrActual).ptrSig;
        free( ptrTemp );
    }
    *ptrS = NULL;
} /* fin liberarListaDoble */


/* ============================================================
   PARTE 3: OPERACIONES AVANZADAS
   ============================================================ */

/* ----------------------------------------------------------
   Funcion: invertirListaSimple (IN-PLACE)
   Descripcion: Invierte el orden de la lista SIN usar
                memoria adicional. Solo cambiamos punteros.
   ---------------------------------------------------------- */
void invertirListaSimple( ptrNodoSimple *ptrS ) {
    ptrNodoSimple ptrAnterior  = NULL;
    ptrNodoSimple ptrActual    = *ptrS;
    ptrNodoSimple ptrSiguiente = NULL;

    if ( ptrActual == NULL ) {
        printf( "La lista esta vacia, nada que invertir.\n" );
        return;
    }

    while ( ptrActual != NULL ) {
        ptrSiguiente          = (*ptrActual).ptrSig; /* guardamos el siguiente */
        (*ptrActual).ptrSig   = ptrAnterior;         /* invertimos el enlace   */
        ptrAnterior           = ptrActual;            /* avanzamos ptrAnterior  */
        ptrActual             = ptrSiguiente;         /* avanzamos ptrActual    */
    }

    *ptrS = ptrAnterior;  /* la nueva cabeza es el ultimo nodo original */
    printf( "Lista invertida exitosamente.\n" );
} /* fin invertirListaSimple */


/* ----------------------------------------------------------
   Funcion: detectarCicloFloyd
   Descripcion: Implementa el algoritmo de Floyd (Liebre y Tortuga)
                para detectar si la lista tiene un ciclo (bucle).
   ---------------------------------------------------------- */
int detectarCicloFloyd( ptrNodoSimple ptrS ) {
    ptrNodoSimple tortuga = ptrS;  /* avanza de a 1 */
    ptrNodoSimple liebre  = ptrS;  /* avanza de a 2 */

    while ( liebre != NULL && (*liebre).ptrSig != NULL ) {
        tortuga = (*tortuga).ptrSig;                       /* avanza 1 */
        liebre  = (*(*liebre).ptrSig).ptrSig;              /* avanza 2 */

        if ( tortuga == liebre ) {
            return 1;  /* se encontraron => hay ciclo */
        }
    }

    return 0;  /* liebre llego a NULL => no hay ciclo */
} /* fin detectarCicloFloyd */


/* ----------------------------------------------------------
   Funcion: crearCicloParaPrueba
   Descripcion: Crea artificialmente un ciclo en la lista
                haciendo que el ultimo nodo apunte al primero.
                Solo para demostrar la deteccion de ciclos.
   ---------------------------------------------------------- */
void crearCicloParaPrueba( ptrNodoSimple ptrS ) {
    if ( ptrS == NULL ) return;

    ptrNodoSimple ptrActual = ptrS;

    /* Llegamos al ultimo nodo */
    while ( (*ptrActual).ptrSig != NULL ) {
        ptrActual = (*ptrActual).ptrSig;
    }

    /* El ultimo nodo ahora apunta al primero => ciclo! */
    (*ptrActual).ptrSig = ptrS;
} /* fin crearCicloParaPrueba */


/* ============================================================
   PARTE 4: PRUEBA DE PERFORMANCE
   ============================================================
   Comparamos insertar 1.000.000 de elementos al inicio en:
   a) Lista Enlazada Simple
   b) Arreglo Dinamico (usando realloc en cada insercion)
   ============================================================ */

#define CANTIDAD_ELEMENTOS 1000000  /* 1 millon de elementos */

void pruebaPerformance( void ) {
    clock_t inicio, fin;
    double tiempoLista, tiempoArreglo;
    int i;

    printf( "\n============================================================\n" );
    printf( "   PRUEBA DE PERFORMANCE: Lista vs Arreglo Dinamico\n" );
    printf( "   Insertando %d elementos al inicio\n", CANTIDAD_ELEMENTOS );
    printf( "============================================================\n\n" );

    /* ---- PRUEBA 1: Lista Enlazada Simple ---- */
    printf( "Iniciando prueba con Lista Enlazada Simple...\n" );

    ptrNodoSimple listaTest = NULL;

    inicio = clock();  /* <-- empieza el cronometro */

    for ( i = 0; i < CANTIDAD_ELEMENTOS; i++ ) {
        /* Insertar al inicio: siempre O(1) sin importar el tamanio */
        insertarInicioSimple( &listaTest, rand() % 1000000 );
    }

    fin = clock();  /* <-- para el cronometro */

    tiempoLista = (double)(fin - inicio) / CLOCKS_PER_SEC;
    printf( "Tiempo Lista Enlazada:  %.4f segundos\n\n", tiempoLista );

    liberarListaSimple( &listaTest );  /* liberamos toda la memoria */


    /* ---- PRUEBA 2: Arreglo Dinamico con realloc ---- */
    printf( "Iniciando prueba con Arreglo Dinamico (realloc en cada insercion)...\n" );

    int *arreglo     = NULL;
    int  tamArreglo  = 0;

    inicio = clock();

    for ( i = 0; i < CANTIDAD_ELEMENTOS; i++ ) {
        tamArreglo++;

        /* realloc pide mas memoria al sistema operativo.
           Ademas, insertar al INICIO requiere desplazar
           TODOS los elementos existentes una posicion. */
        int *temp = realloc( arreglo, tamArreglo * sizeof( int ) );

        if ( temp == NULL ) {
            printf( "Error: no hay memoria para el arreglo.\n" );
            free( arreglo );
            return;
        }
        arreglo = temp;

        /* Desplazamos todos los elementos hacia la derecha para
           hacer lugar en la posicion 0 */
        int j;
        for ( j = tamArreglo - 1; j > 0; j-- ) {
            arreglo[ j ] = arreglo[ j - 1 ];
        }
        arreglo[ 0 ] = rand() % 1000000;  /* insertamos al inicio */
    }

    fin = clock();

    tiempoArreglo = (double)(fin - inicio) / CLOCKS_PER_SEC;
    printf( "Tiempo Arreglo Dinamico: %.4f segundos\n\n", tiempoArreglo );

    free( arreglo );

    /* ---- Comparacion de Memoria ---- */
    printf( "------------------------------------------------------------\n" );
    printf( "CALCULO DE MEMORIA POR NODO:\n" );
    printf( "  Lista Simple: %lu bytes por nodo\n",
            (unsigned long)sizeof( NodoSimple ) );
    printf( "    -> %lu bytes de dato (int)\n",
            (unsigned long)sizeof( int ) );
    printf( "    -> %lu bytes de puntero (ptrSig)\n",
            (unsigned long)sizeof( ptrNodoSimple ) );

    printf( "\n  Lista Doble:  %lu bytes por nodo\n",
            (unsigned long)sizeof( NodoDoble ) );
    printf( "    -> %lu bytes de dato (int)\n",
            (unsigned long)sizeof( int ) );
    printf( "    -> %lu bytes de puntero (ptrAnt)\n",
            (unsigned long)sizeof( ptrNodoDoble ) );
    printf( "    -> %lu bytes de puntero (ptrSig)\n",
            (unsigned long)sizeof( ptrNodoDoble ) );

    printf( "\n  Memoria EXTRA de lista doble vs simple por nodo: %lu bytes\n",
            (unsigned long)(sizeof( NodoDoble ) - sizeof( NodoSimple )) );

    printf( "\n  Para %d nodos, la lista doble usa %lu bytes extra en total.\n",
            CANTIDAD_ELEMENTOS,
            (unsigned long)(CANTIDAD_ELEMENTOS *
            (sizeof( NodoDoble ) - sizeof( NodoSimple ))) );

    /* ---- Conclusion ---- */
    printf( "\n------------------------------------------------------------\n" );
    printf( "COMPARACION FINAL:\n" );
    printf( "  Lista Enlazada:  %.4f segundos\n", tiempoLista );
    printf( "  Arreglo Dinamico: %.4f segundos\n", tiempoArreglo );

    if ( tiempoLista < tiempoArreglo ) {
        printf( "\n  CONCLUSION: La lista fue MAS RAPIDA.\n" );
        printf( "  Razon: insertar al inicio es O(1) en lista vs O(n) en arreglo.\n" );
    } else {
        printf( "\n  CONCLUSION: El arreglo fue mas rapido o similar.\n" );
        printf( "  Razon posible: malloc/free son costosos y la lista pierde\n" );
        printf( "  localidad de cache. El arreglo tiene mejor acceso a memoria.\n" );
    }
    printf( "============================================================\n\n" );

} /* fin pruebaPerformance */



/* ============================================================
   FUNCION PRINCIPAL - MENU DE TODAS LAS OPCIONES
   ============================================================ */
int main( void ) {
    /* Variables para las listas */
    ptrNodoSimple listaSimple = NULL;
    ptrNodoDoble  listaDoble  = NULL;

    int opcion;
    int valor;

    printf( "============================================================\n" );
    printf( "   TP N.1 - Teoria de la Computacion\n" );
    printf( "   Listas Enlazadas Simple y Doble\n" );
    printf( "============================================================\n\n" );

    do {
        printf( "---------- MENU PRINCIPAL ----------\n" );
        printf( " LISTA SIMPLE:\n" );
        printf( "  1. Insertar al inicio\n" );
        printf( "  2. Insertar al final\n" );
        printf( "  3. Insertar en posicion\n" );
        printf( "  4. Eliminar al inicio\n" );
        printf( "  5. Eliminar al final\n" );
        printf( "  6. Eliminar en posicion\n" );
        printf( "  7. Buscar elemento\n" );
        printf( "  8. Mostrar lista simple\n" );
        printf( " LISTA DOBLE:\n" );
        printf( "  9.  Insertar al inicio\n" );
        printf( "  10. Insertar al final\n" );
        printf( "  11. Insertar en posicion\n" );
        printf( "  12. Eliminar al inicio\n" );
        printf( "  13. Eliminar al final\n" );
        printf( "  14. Eliminar en posicion\n" );
        printf( "  15. Buscar elemento\n" );
        printf( "  16. Mostrar lista doble\n" );
        printf( " AVANZADAS:\n" );
        printf( "  17. Invertir lista simple\n" );
        printf( "  18. Detectar ciclo (Floyd) - lista simple\n" );
        printf( "  19. Crear ciclo en lista simple (para prueba)\n" );
        printf( " PERFORMANCE:\n" );
        printf( "  20. Ejecutar\n" );
        printf( "  0.  Salir\n" );
        printf( "Opcion: " );
        scanf( "%d", &opcion );
        printf( "\n" );

        switch ( opcion ) {

            /* ---- LISTA SIMPLE ---- */
            case 1:
                printf( "Valor a insertar al inicio: " );
                scanf( "%d", &valor );
                insertarInicioSimple( &listaSimple, valor );
                imprimirListaSimple( listaSimple );
                break;

            case 2:
                printf( "Valor a insertar al final: " );
                scanf( "%d", &valor );
                insertarFinalSimple( &listaSimple, valor );
                imprimirListaSimple( listaSimple );
                break;

            case 3:
                printf( "Valor a insertar en posicion INTERMEDIA (el programa\n" );
                printf( "calcula automaticamente el punto medio): " );
                scanf( "%d", &valor );
                insertarIntermediaSimple( &listaSimple, valor );
                imprimirListaSimple( listaSimple );
                break;

            case 4:
                eliminarInicioSimple( &listaSimple );
                imprimirListaSimple( listaSimple );
                break;

            case 5:
                eliminarFinalSimple( &listaSimple );
                imprimirListaSimple( listaSimple );
                break;

            case 6:
                eliminarIntermediaSimple( &listaSimple );
                imprimirListaSimple( listaSimple );
                break;

            case 7:
                printf( "Valor a buscar: " );
                scanf( "%d", &valor );
                buscarSimple( listaSimple, valor );
                break;

            case 8:
                imprimirListaSimple( listaSimple );
                break;

            /* ---- LISTA DOBLE ---- */
            case 9:
                printf( "Valor a insertar al inicio (doble): " );
                scanf( "%d", &valor );
                insertarInicioDoble( &listaDoble, valor );
                imprimirListaDoble( listaDoble );
                break;

            case 10:
                printf( "Valor a insertar al final (doble): " );
                scanf( "%d", &valor );
                insertarFinalDoble( &listaDoble, valor );
                imprimirListaDoble( listaDoble );
                break;

            case 11:
                printf( "Valor a insertar en posicion INTERMEDIA (doble,\n" );
                printf( "el programa calcula automaticamente el punto medio): " );
                scanf( "%d", &valor );
                insertarIntermediaDoble( &listaDoble, valor );
                imprimirListaDoble( listaDoble );
                break;

            case 12:
                eliminarInicioDoble( &listaDoble );
                imprimirListaDoble( listaDoble );
                break;

            case 13:
                eliminarFinalDoble( &listaDoble );
                imprimirListaDoble( listaDoble );
                break;

            case 14:
                eliminarIntermediaDoble( &listaDoble );
                imprimirListaDoble( listaDoble );
                break;

            case 15:
                printf( "Valor a buscar (doble): " );
                scanf( "%d", &valor );
                buscarDoble( listaDoble, valor );
                break;

            case 16:
                imprimirListaDoble( listaDoble );
                break;

            /* ---- AVANZADAS ---- */
            case 17:
                printf( "Lista ANTES de invertir:\n" );
                imprimirListaSimple( listaSimple );
                invertirListaSimple( &listaSimple );
                printf( "Lista DESPUES de invertir:\n" );
                imprimirListaSimple( listaSimple );
                break;

            /* ================================================================
               CASO 18 - DETECTAR CICLO
               Se ejecuta DESPUES de usar la opcion 19.
               Una vez detectado el ciclo, resetea la lista para
               que el programa pueda continuar de forma segura.
               ================================================================ */
            case 18:
                if ( listaSimple == NULL ) {
                    printf( "La lista esta vacia. Agregue elementos (op. 1 o 2)\n" );
                    printf( "y luego cree el ciclo con la opcion 19.\n\n" );
                    break;
                }
                if ( detectarCicloFloyd( listaSimple ) ) {
                    printf( "CICLO DETECTADO en la lista simple.\n" );
                    printf( "La lista sera reseteada para continuar de forma segura.\n\n" );
                    /* Reseteamos AQUI, una vez cumplida la demostracion */
                    listaSimple = NULL;
                } else {
                    printf( "No se detecto ningun ciclo en la lista simple.\n" );
                    printf( "Sugerencia: use la opcion 19 para crear uno y vuelva\n" );
                    printf( "a ejecutar esta opcion.\n\n" );
                }
                break;

            /* ================================================================
               CASO 19 - CREAR CICLO
               Crea el ciclo y deja la lista CON el ciclo para que
               la opcion 18 pueda detectarlo correctamente.
               ATENCION: no imprimir la lista despues de esto.
               ================================================================ */
            case 19:
                if ( listaSimple == NULL ) {
                    printf( "La lista esta vacia. Agregue al menos 2 elementos\n" );
                    printf( "con las opciones 1 o 2 antes de crear el ciclo.\n\n" );
                    break;
                }
                crearCicloParaPrueba( listaSimple );
                printf( "Ciclo creado: el ultimo nodo ahora apunta al primero.\n" );
                printf( "ATENCION: No use las opciones 1-8 ni 17 ahora\n" );
                printf( "(recorrerian la lista en loop infinito).\n" );
                printf( "Use la opcion 18 para detectar el ciclo.\n\n" );
                break;

            case 20:
                pruebaPerformance();
                break;

            case 0:
                printf( "Liberando memoria y cerrando...\n" );
                /* Nota: si hay un ciclo activo, liberarListaSimple entraria
                   en loop. El reset en el caso 18 previene este problema. */
                liberarListaSimple( &listaSimple );
                liberarListaDoble( &listaDoble );
                printf( "Fin de la ejecucion.\n" );
                break;

            default:
                printf( "Opcion invalida. Intente de nuevo.\n\n" );
                break;

        } /* fin switch */

    } while ( opcion != 0 );

    return 0;  /* indica terminacion exitosa */

} /* fin de main */
