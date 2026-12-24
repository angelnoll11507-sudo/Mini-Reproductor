#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Nodo{
    int codigo;
    char titulo[50];
    char autor[50];
    char estado[30];
    struct Nodo *siguiente;
    struct Nodo *anterior;
}Nodo;

typedef struct NodoCola{
    char titulo[50];
    struct NodoCola *siguiente;
}NodoCola;

typedef struct NodoPila{
    char titulo[50];
    struct NodoPila *siguiente;
}NodoPila;

typedef struct NodoArbol{
    int codigo;
    char titulo[50];
    struct NodoArbol *izq;
    struct NodoArbol *der;
}NodoArbol;

typedef Nodo *NodoLibro;
typedef NodoCola *Cola;
typedef NodoPila *Pila;
typedef NodoArbol *Arbol;

NodoLibro crearLibro(char titulo[], char autor[], char estado[], int valor);
NodoLibro insertarLibro(NodoLibro cabeza, char titulo[], char autor[], char estado[], int valor);
void buscarLibro(NodoLibro cabeza, char titulo[]); 
NodoLibro eliminarLibro(NodoLibro cabeza, char titulo[]);
void swapLibros(NodoLibro a, NodoLibro b);
NodoLibro ultimoNodo(NodoLibro cabeza);
NodoLibro particion(NodoLibro low, NodoLibro high);
void quickSort(NodoLibro low, NodoLibro high);
void mostrarLista(NodoLibro cabeza);
int contarAutorRecursivo(NodoLibro cabeza, char autor[]); 
void contarTodosAutores(NodoLibro cabeza);
void encolar(Cola *frente, Cola *final, char titulo[]);
void desencolar(Cola *frente, Cola *final);
void mostrarCola(Cola frente);
void push(Pila *tope, char titulo[]);
void pop(Pila *tope);
void mostrarPila(Pila tope);
Arbol crearNodoArbol(int codigo, char titulo[]);
Arbol insertarABB(Arbol raiz, int codigo, char titulo[]);
void inorden(Arbol raiz);
void guardarArchivo(NodoLibro cabeza);


int main(){

    NodoLibro lista = NULL;
    Cola  frente = NULL;
    Cola  final  = NULL;
    Pila  tope   = NULL;
    Arbol raiz   = NULL;   
    int  opcion, valor;
    char titulo[50], autor[50], estado[30];
    int  est, n, i;

    do{
        printf("\n--- SISTEMA DE BIBLIOTECA ---\n");
        printf("1._Agregar libro\n");
        printf("2._Eliminar libro\n");
        printf("3._Buscar libro\n");
        printf("4._Ordenar libros por titulo\n");
        printf("5._Mostrar todos los libros\n");
        printf("6._Solicitar prestamo\n");
        printf("7._ Atender prestamo\n");
        printf("8._ Devolver libro\n");
        printf("9._ Deshacer ultima devolucion\n");
        printf("10._Mostrar cola de solicitudes\n");
        printf("11._Mostrar pila de devoluciones\n");
        printf("12._Contar libros por autor\n");
        printf("13._Mostrar arbol de codigos \n");
        printf("0._ Salir del programa\n");
        printf("\nElija una opcion: ");
        scanf("%d", &opcion);
        getchar();

        switch(opcion){

            case 1:
                printf("Cuantos libros desea agregar: ");
                scanf("%d", &n);
                getchar();
                for(i = 0; i < n; i++){
                    printf("\nLIBRO %d:\n", i+1);
                    printf("Codigo del libro: ");
                    scanf("%d", &valor);
                    getchar();
                    printf("Titulo: ");
                    fgets(titulo, 50, stdin);
                    titulo[strcspn(titulo, "\n")] = '\0';
                    printf("Autor: ");
                    fgets(autor, 50, stdin);
                    autor[strcspn(autor, "\n")] = '\0';
                    printf("Estado:\n");
                    printf("  1. Disponible\n");
                    printf("  2. Prestado\n");
                    printf("  3. Agotado\n");
                    printf("Opcion: ");
                    scanf("%d", &est);
                    getchar();

                    switch(est){
                        case 1:  strcpy(estado, "Disponible"); break;
                        case 2:  strcpy(estado, "Prestado");   break;
                        case 3:  strcpy(estado, "Agotado");    break;
                        default: strcpy(estado, "Desconocido");break;
                    }

                    lista = insertarLibro(lista, titulo, autor, estado, valor);
                    raiz = insertarABB(raiz, valor, titulo);
                    guardarArchivo(lista);
                    }
                break;

                case 2:
                    printf("Titulo del libro a eliminar: ");
                	fgets(titulo, 50, stdin);
                	titulo[strcspn(titulo, "\n")] = '\0';
                	lista = eliminarLibro(lista, titulo);
                	guardarArchivo(lista);
                	break;

            		case 3:
                		printf("Titulo del libro a buscar: ");
                		fgets(titulo, 50, stdin);
                		titulo[strcspn(titulo, "\n")] = '\0';
                		buscarLibro(lista, titulo);   // <-- no sobreescribe 'lista'
                		break;

            			case 4:
							if(lista == NULL){
							printf("La lista esta vacia\n");
                			} else {
                   		 	NodoLibro ultimo = ultimoNodo(lista);
                    		quickSort(lista, ultimo);
                    		printf("Lista ordenada por titulo.\n");
                			}
                			break;

            				case 5:
                				mostrarLista(lista);
               					 break;

            					case 6:
                				printf("Titulo del libro a solicitar: ");
                				fgets(titulo, 50, stdin);
                				titulo[strcspn(titulo, "\n")] = '\0';
                				encolar(&frente, &final, titulo);
                				break;

            					case 7:
                					desencolar(&frente, &final);
                					break;

            						case 8:
									    printf("Titulo del libro devuelto: ");
										fgets(titulo, 50, stdin);
                						titulo[strcspn(titulo, "\n")] = '\0';
                						push(&tope, titulo);
                						break;

            							case 9:
                						pop(&tope);
                							break;

            								case 10:
                								mostrarCola(frente);
                								break;

            								case 11:
                								mostrarPila(tope);
                								break;
	
	            								case 12:
	                								contarTodosAutores(lista);
	               										 break;
	
	            										case 13:
	                
	                										if(raiz == NULL){
                   											printf("El arbol esta vacio\n");
				                							} else {
				                    						printf("\nArbol en Inorden :\n");
											                inorden(raiz);
											                }
											                break;
											
											            	case 0:
											            		
											                	break;
											
											            		default:printf("Opcion invalida\n");
											                		break;
											        }

    }while(opcion != 0);

    return 0;
}


// LISTA DOBLEMENTE LIGADA


NodoLibro crearLibro(char titulo[], char autor[], char estado[], int valor){
    NodoLibro nuevo = (NodoLibro)malloc(sizeof(Nodo));
    if(nuevo == NULL){
        printf("Error: sin memoria\n");
        return NULL;
    }
    nuevo->codigo = valor;
    strcpy(nuevo->titulo, titulo);
    strcpy(nuevo->autor,  autor);
    strcpy(nuevo->estado, estado);
    nuevo->siguiente = NULL;
    nuevo->anterior  = NULL;
    return nuevo;
}

NodoLibro insertarLibro(NodoLibro cabeza, char titulo[], char autor[], char estado[], int valor){
    NodoLibro nuevo = crearLibro(titulo, autor, estado, valor);
    if(cabeza == NULL) return nuevo;

    NodoLibro temp = cabeza;
    while(temp->siguiente != NULL)
        temp = temp->siguiente;

    temp->siguiente = nuevo;
    nuevo->anterior = temp;
    return cabeza;
}

void buscarLibro(NodoLibro cabeza, char titulo[]){
    while(cabeza != NULL){
        if(strcmp(cabeza->titulo, titulo) == 0){
            printf("Libro encontrado:\n");
            printf("Titulo: %s\n", cabeza->titulo);
            printf("Autor: %s\n", cabeza->autor);
            return;
        }
        cabeza = cabeza->siguiente;
    }
    printf("Libro no encontrado\n");
}

NodoLibro eliminarLibro(NodoLibro cabeza, char titulo[]){
    if(cabeza == NULL){ printf("Lista vacia\n"); return NULL; }

    NodoLibro actual   = cabeza;
    NodoLibro anterior = NULL;

    while(actual != NULL){
        if(strcmp(actual->titulo, titulo) == 0){
            if(actual == cabeza){
                cabeza = actual->siguiente;
                if(cabeza != NULL) cabeza->anterior = NULL;
            } else {
                anterior->siguiente = actual->siguiente;
                if(actual->siguiente != NULL)
                    actual->siguiente->anterior = anterior;
                    actual->siguiente->anterior = anterior;
                    actual->siguiente->anterior = anterior;
            }
            free(actual);
            printf("Libro eliminado\n");
            return cabeza;
        }
        anterior = actual;
        actual   = actual->siguiente;
    }
    printf("Libro no encontrado\n");
    return cabeza;
}

void mostrarLista(NodoLibro cabeza){
    if(cabeza == NULL){ printf("Lista vacia\n"); return; }
    while(cabeza != NULL){
        printf(" Libros : \n");
        printf("Codigo: %d\n", cabeza->codigo);
        printf("Titulo: %s\n", cabeza->titulo);
        printf("Autor: %s\n", cabeza->autor);
        printf("Estado: %s\n", cabeza->estado);
        cabeza = cabeza->siguiente;
    }
}

// QUICKSORT

void swapLibros(NodoLibro a, NodoLibro b){
    int  codigoTemp;
    char tituloTemp[50], autorTemp[50], estadoTemp[30];

    codigoTemp = a->codigo;
    strcpy(tituloTemp, a->titulo);
    strcpy(autorTemp,  a->autor);
    strcpy(estadoTemp, a->estado);

    a->codigo = b->codigo;
    strcpy(a->titulo, b->titulo);
    strcpy(a->autor,  b->autor);
    strcpy(a->estado, b->estado);

    b->codigo = codigoTemp;
    strcpy(b->titulo, tituloTemp);
    strcpy(b->autor,  autorTemp);
    strcpy(b->estado, estadoTemp);
}

NodoLibro ultimoNodo(NodoLibro cabeza){
    while(cabeza!= NULL && cabeza->siguiente != NULL)
        cabeza = cabeza->siguiente;
    return cabeza;
}

NodoLibro particion(NodoLibro low, NodoLibro high){
    char pivot[50];
    strcpy(pivot, high->titulo);

    NodoLibro i = low->anterior;
    NodoLibro j = low;

    while(j != high){
        if(strcmp(j->titulo, pivot) < 0){
            i = (i == NULL) ? low : i->siguiente;
            swapLibros(i, j);
        }
        j = j->siguiente;
    }

    i = (i == NULL) ? low : i->siguiente;
    swapLibros(i, high);
    return i;
}

void quickSort(NodoLibro low, NodoLibro high){
    if(high != NULL && low != high && low != high->siguiente){
        NodoLibro p = particion(low, high);
        quickSort(low, p->anterior);
        quickSort(p->siguiente, high);
    }
}

// RECURSIVIDAD - contar libros por autor
int contarAutorRecursivo(NodoLibro cabeza, char autor[]){
    if(cabeza == NULL) return 0;
    int esteNodo = (strcmp(cabeza->autor, autor) == 0) ? 1 : 0;
    return esteNodo + contarAutorRecursivo(cabeza->siguiente, autor);
}

void contarTodosAutores(NodoLibro cabeza){
    if(cabeza == NULL){ printf("No hay libros\n"); return; }

    NodoLibro actual = cabeza;
    NodoLibro check  = cabeza;
    while(actual != NULL){
        
        int yaContado = 0;
        check = cabeza;
        while(check != actual){
            if(strcmp(check->autor, actual->autor) == 0){
                yaContado = 1;
                break;
            }
            check = check->siguiente;
        }
        if(!yaContado){
            int total = contarAutorRecursivo(cabeza, actual->autor);
            printf("Autor: %s - %d libros\n", actual->autor, total);
        }
        actual = actual->siguiente;
    }
}

// COLA
void encolar(Cola *frente, Cola *final, char titulo[]){
    Cola nuevo = (Cola)malloc(sizeof(NodoCola));
    strcpy(nuevo->titulo, titulo);
    nuevo->siguiente = NULL;

    if(*frente == NULL){
        *frente = nuevo;
        *final  = nuevo;
    } else {
        (*final)->siguiente = nuevo;
        *final = nuevo;
    }
    printf("Prestamo solicitado: %s\n", titulo);
}

void desencolar(Cola *frente, Cola *final){
    if(*frente == NULL){ printf("No hay solicitudes\n"); return; }

    Cola temp = *frente;
    printf("Atendiendo prestamo de: %s\n", temp->titulo);
    *frente = (*frente)->siguiente;
    if(*frente == NULL) *final = NULL;  // cola quedo vacia
    free(temp);
}

void mostrarCola(Cola frente){
    if(frente == NULL){ printf("Cola vacia\n"); return; }
    printf("Cola de solicitudes \n");
    while(frente != NULL){
        printf("  %s\n", frente->titulo);
        frente = frente->siguiente;
    }
}

// PILA


void push(Pila *tope, char titulo[]){
    Pila nuevo = (Pila)malloc(sizeof(NodoPila));
    strcpy(nuevo->titulo, titulo);
    nuevo->siguiente = *tope;
    *tope = nuevo;
    printf("Libro devuelto: %s\n", titulo);
}

void pop(Pila *tope){
    if(*tope == NULL){ printf("Pila vacia\n"); return; }
    Pila temp = *tope;
    printf("Deshaciendo devolucion de: %s\n", temp->titulo);
    *tope = (*tope)->siguiente;
    free(temp);
}

void mostrarPila(Pila tope){
    if(tope == NULL){ printf("Pila vacia\n"); return; }
    printf("\n Pila de devoluciones\n");
    while(tope != NULL){
        printf("  %s\n", tope->titulo);
        tope = tope->siguiente;
    }
}

// ARBOL BST

Arbol crearNodoArbol(int codigo, char titulo[]){
    Arbol nuevo = (Arbol)malloc(sizeof(NodoArbol));
    nuevo->codigo = codigo;
    strcpy(nuevo->titulo, titulo);
    nuevo->izq = NULL;
    nuevo->der = NULL;
    return nuevo;
}

Arbol insertarABB(Arbol raiz, int codigo, char titulo[]){
    if(raiz == NULL)
        return crearNodoArbol(codigo, titulo);
    if(codigo < raiz->codigo)
        raiz->izq = insertarABB(raiz->izq, codigo, titulo);
    else if(codigo > raiz->codigo)
        raiz->der = insertarABB(raiz->der, codigo, titulo);
    else
        printf("Codigo %d ya existe en el arbol\n", codigo);

    return raiz;
}

void inorden(Arbol raiz){
    if(raiz != NULL){
        inorden(raiz->izq);
        printf("  Codigo: %d - %s\n", raiz->codigo, raiz->titulo);
        inorden(raiz->der);
    }
}

// ARCHIVO


void guardarArchivo(NodoLibro cabeza){
    FILE *archivo = fopen("Biblioteca.txt", "w");
    if(archivo == NULL){ printf("Error al abrir archivo\n"); return; }

    while(cabeza != NULL){
        fprintf(archivo, "%d|%s|%s|%s\n",cabeza->codigo,cabeza->titulo,cabeza->autor,cabeza->estado);
        cabeza = cabeza->siguiente;
    }
    fclose(archivo);
    printf("Datos guardados\n");
}
