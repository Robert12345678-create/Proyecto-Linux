#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BLOQUES_PARTICION 100
#define LEN_NFICH 1
#define MAX_INODOS 24
#define SIZE_BLOQUE 512
#define	MAX_NUMS_BLOQUE_INODO 7


/* Estructura del superbloque */
typedef struct {
  unsigned int s_inodes_count; /* inodos de la partición */
  unsigned int s_blocks_count; /* bloques de la partición */
  unsigned int s_free_blocks_count; /* bloques libres */
  unsigned int s_free_inodes_count; /* inodos libres */
  unsigned int s_first_data_block; /* primer bloque de datos */
  unsigned int s_block_size; /* tamaño del bloque en bytes */
  unsigned char s_relleno[SIZE_BLOQUE-6*sizeof(unsigned int)]; /* relleno a 0's*/
} EXT_SIMPLE_SUPERBLOCK;

/* Bytemaps, caben en un bloque */
typedef struct {
  unsigned char bmap_bloques[MAX_BLOQUES_PARTICION];
  unsigned char bmap_inodos[MAX_INODOS]; /* inodos 0 y 1 reservados, inodo 2 directorio */
  unsigned char bmap_relleno[SIZE_BLOQUE-(MAX_BLOQUES_PARTICION+MAX_INODOS)*sizeof(char)];
} EXT_BYTE_MAPS;

/* inodo */
typedef struct {
  unsigned int size_fichero;
  unsigned short int i_nbloque[MAX_NUMS_BLOQUE_INODO];
} EXT_SIMPLE_INODE;

typedef struct {
  char dir_nfich[LEN_NFICH];
  unsigned short int dir_inodo;
} EXT_ENTRADA_DIR;

//FUNCIONES
void info(int tamBloque, int inodosPart, int inodosLibres, int numBloques, int bloqLibres, int primBloqDeDatos){
  printf("Bloque %d Bytes\n", tamBloque);
  printf("inodo participacion = %d\n", inodosPart);
  printf("inodos libres = %d\n", inodosLibres);
  printf("Bloques particion = %d\n", numBloques); //Per particion
  printf("Bloques libres = %d\n", bloqLibres);
  printf("Primer bloque de datos = %d\n", primBloqDeDatos);
  
}

void bytemaps(char* bmap_bloques, char* bmap_inodos){
	
	//Inodos
	printf("Inodos :");
	for(int i = 0; i < sizeof(bmap_inodos); i++){
		printf("%d", bmap_inodos[i]);
		
	}
	printf("\n");
	
	//Bloques
	printf("Bloques :");
	for(int i = 0; i < sizeof(bmap_bloques); i++){
		printf("%d", bmap_bloques[i]);
		
	}
	printf("\n");
}

void dir(FILE* directorio){
	
	for(int i = 0; i < sizeof(directorio); i++){
		printf("%s\t\ttamano:%d\t\tinodo:%d bloques:");
	}
}

void imprimir(char* String){
	
	printf("%s", String);
	
}


/* Lee una línea de stdin sin límite de tamaño.
 * Devuelve un string en memoria dinámica (hay que hacer free) o NULL en EOF. */
char *leer_linea(void) {
    size_t capacidad = 16, longitud = 0;
    char *buf = malloc(capacidad);
    int c;

    if (buf == NULL)
        return NULL;

    while ((c = getchar()) != '\n' && c != EOF) {
        if (longitud + 1 >= capacidad) {            /* sin sitio: duplicar */
            capacidad *= 2;
            char *tmp = realloc(buf, capacidad);
            if (tmp == NULL) {
                free(buf);
                return NULL;
            }
            buf = tmp;
        }
        buf[longitud++] = (char)c;
    }

    if (c == EOF && longitud == 0) {                /* nada que leer */
        free(buf);
        return NULL;
    }
    buf[longitud] = '\0';
    return buf;
}






void main(int argc, char** argv){
	FILE *fp;
	int exit = 0;
	char* lineaLeida = NULL;
	
	//Definir structuras
	EXT_ENTRADA_DIR	entradaDirector;
	EXT_SIMPLE_SUPERBLOCK SuperBloque;
	EXT_BYTE_MAPS BitMap;
	EXT_SIMPLE_INODE inodos;
	
	
	//Abrir el fichero
	fp = fopen("participacion.bin", "r+w");
		
		
	while(exit != 1){

		printf(">> ");

		//Leer lo que escribe el usuario
		lineaLeida = leer_linea();
		
		char* funcion = strtok(lineaLeida," ");
		if (strcmp(funcion, "dir") == 0) {
			//dir();
		}
		else if (strcmp(funcion, "rename") == 0) {
			
			
			int resRename = rename(strtok(NULL, " "), strtok(NULL, " "));
		
			if(resRename != 0){
				printf("Error al renombrer el fichero\n");
			}
			
		}
		else {
			printf("Error: No existe este comando\n");
		}

	}
	
	//Dar valores Bloque
	//SuperBloque.s_inodes_count = fp.
	
	//Al escibri info se pasa esto
	info(SuperBloque.s_block_size, SuperBloque.s_inodes_count, SuperBloque.s_free_inodes_count, SuperBloque.s_blocks_count, SuperBloque.s_free_blocks_count, SuperBloque.s_first_data_block);
}
