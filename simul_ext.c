#include<stdio.h>
#include<string.h>
#include<ctype.h>
#include "cabeceras.h"
#include <unistd.h>
#include <stdlib.h>

#define LONGITUD_COMANDO 100

//		ALVARO
void Printbytemaps(EXT_BYTE_MAPS *ext_bytemaps);

//FUNCION leesuperbloque, print informacion superbloque
void LeeSuperBloque(EXT_SIMPLE_SUPERBLOCK *psup){
	printf("Bloque %u bytes\n", psup->s_block_size);
	printf("inodos particion = %u\n", psup->s_inodes_count);
	printf("inodos libres = %u\n", psup->s_free_inodes_count);
	printf("Bloques particion = %u\n", psup->s_blocks_count);
	printf("Bloques libres = %u\n", psup->s_free_blocks_count);
	printf("Primer bloque de datos = %u\n", psup->s_first_data_block);
}

int Imprimir(EXT_ENTRADA_DIR *directorio, EXT_BLQ_INODOS *inodos, EXT_DATOS *memdatos, char *nombre);
int Borrar(EXT_ENTRADA_DIR *directorio, EXT_BLQ_INODOS *inodos,
           EXT_BYTE_MAPS *ext_bytemaps, EXT_SIMPLE_SUPERBLOCK *ext_superblock,
           char *nombre,  FILE *fich);
int Copiar(EXT_ENTRADA_DIR *directorio, EXT_BLQ_INODOS *inodos,
           EXT_BYTE_MAPS *ext_bytemaps, EXT_SIMPLE_SUPERBLOCK *ext_superblock,
           EXT_DATOS *memdatos, char *nombreorigen, char *nombredestino,  FILE *fich);
		   
		   
		   
void Grabarinodosydirectorio(EXT_ENTRADA_DIR *directorio, EXT_BLQ_INODOS *inodos, FILE *fich);
void GrabarByteMaps(EXT_BYTE_MAPS *ext_bytemaps, FILE *fich);
void GrabarSuperBloque(EXT_SIMPLE_SUPERBLOCK *ext_superblock, FILE *fich);
void GrabarDatos(EXT_DATOS *memdatos, FILE *fich);

//		FIN ALVARO


//FUNCIONES


void info(int tamBloque, int inodosPart, int inodosLibres, int numBloques, int bloqLibres, int primBloqDeDatos){
  printf("Bloque %d Bytes\n", tamBloque);
  printf("inodo participacion = %d\n", inodosPart);
  printf("inodos libres = %d\n", inodosLibres);
  printf("Bloques particion = %d\n", numBloques); //Per particion
  printf("Bloques libres = %d\n", bloqLibres);
  printf("Primer bloque de datos = %d\n", primBloqDeDatos);
  
}


// Funcion dir()

void Directorio(EXT_ENTRADA_DIR *directorio, EXT_BLQ_INODOS *inodos){
	
	for(int i = 0; i < sizeof(directorio); i++){
		printf("%s\t\ttamano:%d\t\tinodo:%d bloques:", directorio[i], sizeof(directorio[i]), inodos[i]);
	}
}


//	Funcion rename()

int Renombrar(EXT_ENTRADA_DIR *directorio, EXT_BLQ_INODOS *inodos, char *nombreantiguo, char *nombrenuevo){
	if(fopen(nombrenuevo, "r") == 0 && fopen(nombreantiguo, "r") != 0){
		rename(nombrenuevo, nombreantiguo);
	}
	else{
		printf("ERROR: El fichero %s", nombreantiguo);
	}
}


//Busca que existe el fichero
int BuscaFich(EXT_ENTRADA_DIR *directorio, EXT_BLQ_INODOS *inodos, char *nombre){
	
}





// Lee una línea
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




//			MAIN

int main(){
	FILE *fp;
	int exit = 0;
	char* lineaLeida = NULL;
	
	char *comando[LONGITUD_COMANDO];
	char *orden[LONGITUD_COMANDO];
	char *argumento1[LONGITUD_COMANDO];
	char *argumento2[LONGITUD_COMANDO];
	 
	int i,j;
	unsigned long int m;
	
	int entradadir;
    int grabardatos;
    FILE *fent;
	
	//  Definir structuras
    EXT_SIMPLE_SUPERBLOCK ext_superblock;
    EXT_BYTE_MAPS ext_bytemaps;
    EXT_BLQ_INODOS ext_blq_inodos;
    EXT_ENTRADA_DIR directorio[MAX_FICHEROS];
    EXT_DATOS memdatos[MAX_BLOQUES_DATOS];
    EXT_DATOS datosfich[MAX_BLOQUES_PARTICION];
     
     
    // Lectura del fichero completo de una sola vez
    
    //Abrir la particion
    fent = fopen("particion.bin","r+b");
    fread(&datosfich, SIZE_BLOQUE, MAX_BLOQUES_PARTICION, fent);    
     
    
	if(fp == NULL){
		printf("Error al abrir la particion\n");
		return 0;
	}
	
    memcpy(&ext_superblock,(EXT_SIMPLE_SUPERBLOCK *)&datosfich[0], SIZE_BLOQUE);
    memcpy(&directorio,(EXT_ENTRADA_DIR *)&datosfich[3], SIZE_BLOQUE);
    memcpy(&ext_bytemaps,(EXT_BLQ_INODOS *)&datosfich[1], SIZE_BLOQUE);
    memcpy(&ext_blq_inodos,(EXT_BLQ_INODOS *)&datosfich[2], SIZE_BLOQUE);
    memcpy(&memdatos,(EXT_DATOS *)&datosfich[4],MAX_BLOQUES_DATOS*SIZE_BLOQUE);

	
	
	// Buce de tratamiento de comandos
    for (;;){
		do {
			printf (">> ");
			fflush(stdin);
			fgets(comando, LONGITUD_COMANDO, stdin);
		} while (ComprobarComando(comando,orden,argumento1,argumento2) !=0);
	    if (strcmp(orden,"dir")==0) {
            Directorio(&directorio,&ext_blq_inodos);
            continue;
        }
		else if(strcmp(orden,"rename")==0){
			Renombrar(&directorio, &ext_blq_inodos, argumento1, argumento2);
			continue;
		}

		// Escritura de metadatos en comandos rename, remove, copy     
        Grabarinodosydirectorio(&directorio,&ext_blq_inodos,fent);
        GrabarByteMaps(&ext_bytemaps,fent);
        GrabarSuperBloque(&ext_superblock,fent);
        if (grabardatos)
           GrabarDatos(&memdatos,fent);
        grabardatos = 0;
		
		
        //Si el comando es salir se habrán escrito todos los metadatos
        //faltan los datos y cerrar
        if (strcmp(orden,"salir")==0){
			GrabarDatos(&memdatos,fent);
            fclose(fent);
            return 0;
        }
		
		
		//Si el comando no se ha introducido bien da error
		
		else {
			printf("Error: No existe este comando\n");
		}
    }

	
	
	/*while(exit != 1){

		printf(">> ");

		//Leer lo que escribe el usuario
		lineaLeida = leer_linea();
		
		char* funcion = strtok(lineaLeida," ");
		if (strcmp(funcion, "dir") == 0) {
			Directorio(fp);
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

	}*/
	
	//Dar valores Bloque
	//SuperBloque.s_inodes_count = fp.
	
	//Al escibri info se pasa esto
	info(ext_superblock.s_block_size, ext_superblock.s_inodes_count, ext_superblock.s_free_inodes_count, ext_superblock.s_blocks_count, ext_superblock.s_free_blocks_count, ext_superblock.s_first_data_block);
}
