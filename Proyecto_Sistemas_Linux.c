#include<stdio.h>
#include<string.h>
#include<ctype.h>
#include "cabeceras.h"
#include <unistd.h>
#include <stdlib.h>

#define LONGITUD_COMANDO 100

//		ALVARO

//Funcion para comando bytemaps
void Printbytemaps(EXT_BYTE_MAPS *ext_bytemaps){
	printf("Inodos: ");
	for (int i = 0; i < MAX_INODOS; i++) {
		printf("%u ", ext_bytemaps->bmap_inodos[i]);
    }
	printf("\n");

	printf("Bloques(0-25): ");
	for (int i = 0; i < 25; i++) {
        printf("%u ", ext_bytemaps->bmap_bloques[i]);
    }
	printf("\n");
}

//		Funcion info  

//leesuperbloque, print informacion superbloque
void LeeSuperBloque(EXT_SIMPLE_SUPERBLOCK *psup){
	
	printf("Bloque %u bytes\n", psup->s_block_size);
	printf("inodos particion = %u\n", psup->s_inodes_count);
	printf("inodos libres = %u\n", psup->s_free_inodes_count);
	printf("Bloques particion = %u\n", psup->s_blocks_count);
	printf("Bloques libres = %u\n", psup->s_free_blocks_count);
	printf("Primer bloque de datos = %u\n", psup->s_first_data_block);
}

//Devuelve -1 si el fichero no existe y 0 si todo ok
int Imprimir(EXT_ENTRADA_DIR *directorio, EXT_BLQ_INODOS *inodos, EXT_DATOS *memdatos, char *nombre){
	int pos = -1;

	//busca fichero en directorio
	for (int i = 1; i < MAX_FICHEROS && pos == -1; i++) {
        if (directorio[i].dir_inodo != NULL_INODO &&
            strcmp(directorio[i].dir_nfich, nombre) == 0) {
            pos = i;
        }
    }

	//control errores
    if (pos == -1) {
        printf("ERROR: Fichero %s no encontrado\n", nombre);
        return -1;
    }

	int inodo = directorio[pos].dir_inodo;
	int tam = inodos->blq_inodos[inodo].size_fichero;
	int leidos = 0;

	//recorrer bloque e imprimir
	for(int j = 0; j < MAX_NUMS_BLOQUE_INODO && leidos < tam; j++){
		int bloque = inodos->blq_inodos[inodo].i_nbloque[j];
        if (bloque != NULL_BLOQUE) {
            for (int k = 0; k < SIZE_BLOQUE && leidos < tam; k++) {
                printf("%c", memdatos[bloque - PRIM_BLOQUE_DATOS].dato[k]);
                leidos++;
            }
		}
	}
	
	printf("\n");
	return 0;
	
}//FIN FUNCION IMPRIPIR

// Elimina un fichero. Devuelve 0 si bien, -1 si no existe.
int Borrar(EXT_ENTRADA_DIR *directorio, EXT_BLQ_INODOS *inodos,
           EXT_BYTE_MAPS *ext_bytemaps, EXT_SIMPLE_SUPERBLOCK *ext_superblock,
           char *nombre, FILE *fich) {
	int pos = -1;

	//Buscar el fichero en el directorio
	for (int i = 1; i < MAX_FICHEROS && pos == -1; i++) {
		if (directorio[i].dir_inodo != NULL_INODO &&
			strcmp(directorio[i].dir_nfich, nombre) == 0) {
			pos = i;
		}
	}

	if (pos == -1) {
		printf("ERROR: Fichero %s no encontrado\n", nombre);
		return -1;
	}

	int inodo = directorio[pos].dir_inodo;

	// Liberar todos los bloques que ocupa el fichero
	for (int j = 0; j < MAX_NUMS_BLOQUE_INODO; j++) {
		int bloque = inodos->blq_inodos[inodo].i_nbloque[j];
		if (bloque != NULL_BLOQUE) {
			ext_bytemaps->bmap_bloques[bloque] = 0;
			ext_superblock->s_free_blocks_count++;
			inodos->blq_inodos[inodo].i_nbloque[j] = NULL_BLOQUE;
		}
	}

	// Liberar el inodo
	inodos->blq_inodos[inodo].size_fichero = 0;
	ext_bytemaps->bmap_inodos[inodo] = 0;
	ext_superblock->s_free_inodes_count++;

	// Vaciar la entrada del directorio
	strcpy(directorio[pos].dir_nfich, "");
	directorio[pos].dir_inodo = NULL_INODO;

	return 0;
}//FIN FUNCION BORRAR


int Copiar(EXT_ENTRADA_DIR *directorio, EXT_BLQ_INODOS *inodos,
           EXT_BYTE_MAPS *ext_bytemaps, EXT_SIMPLE_SUPERBLOCK *ext_superblock,
           EXT_DATOS *memdatos, char *nombreorigen, char *nombredestino,
           FILE *fich) {
	int pos_origen = -1;
	int hueco_dir = -1;

	// 1. Buscar el origen en el directorio (i = 1), comprobar que destino no existe
	// y guardar el primer hueco libre.
	for (int i = 1; i < MAX_FICHEROS; i++) {
		if (directorio[i].dir_inodo == NULL_INODO) {
			if (hueco_dir == -1) {
				hueco_dir = i;
			}
		} else {
			if (strcmp(directorio[i].dir_nfich, nombreorigen) == 0) {
				pos_origen = i;
			}
			if (strcmp(directorio[i].dir_nfich, nombredestino) == 0) {
				printf("ERROR: El fichero destino %s ya existe\n", nombredestino);
				return -1;
			}
		}
	}

	if (pos_origen == -1) {
		printf("ERROR: Fichero origen %s no encontrado\n", nombreorigen);
		return -1;
	}
	if (hueco_dir == -1) {
		printf("ERROR: No hay espacio en el directorio\n");
		return -1;
	}

	// 2. Buscar el primer inodo libre (i = 3).
	int inodo_dest = -1;
	for (int i = 3; i < MAX_INODOS && inodo_dest == -1; i++) {
		if (ext_bytemaps->bmap_inodos[i] == 0) {
			inodo_dest = i;
		}
	}

	if (inodo_dest == -1) {
		printf("ERROR: No hay inodos libres\n");
		return -1;
	}

	// 3. Marcarlo ocupado, restar 1 en s_free_inodes_count, copiar el tamaño
	// e inicializar sus punteros a NULL_BLOQUE.
	int inodo_orig = directorio[pos_origen].dir_inodo;
	ext_bytemaps->bmap_inodos[inodo_dest] = 1;
	ext_superblock->s_free_inodes_count--;
	inodos->blq_inodos[inodo_dest].size_fichero = inodos->blq_inodos[inodo_orig].size_fichero;

	for (int j = 0; j < MAX_NUMS_BLOQUE_INODO; j++) {
		inodos->blq_inodos[inodo_dest].i_nbloque[j] = NULL_BLOQUE;
	}

	// 4. Por cada bloque del origen, buscar uno libre (desde PRIM_BLOQUE_DATOS),
	// marcarlo ocupado, restar 1 en s_free_blocks_count, guardarlo en el inodo destino
	// y copiar los datos con memcpy.
	for (int j = 0; j < MAX_NUMS_BLOQUE_INODO; j++) {
		int blq_orig = inodos->blq_inodos[inodo_orig].i_nbloque[j];
		if (blq_orig != NULL_BLOQUE) {
			int blq_dest = -1;
			for (int k = PRIM_BLOQUE_DATOS; k < MAX_BLOQUES_PARTICION && blq_dest == -1; k++) {
				if (ext_bytemaps->bmap_bloques[k] == 0) {
					blq_dest = k;
				}
			}

			if (blq_dest == -1) {
				printf("ERROR: No hay bloques libres\n");
				// Liberamos los bloques ya asignados y el inodo para no dejar basura
				for (int m = 0; m < j; m++) {
					int blq_lib = inodos->blq_inodos[inodo_dest].i_nbloque[m];
					if (blq_lib != NULL_BLOQUE) {
						ext_bytemaps->bmap_bloques[blq_lib] = 0;
						ext_superblock->s_free_blocks_count++;
						inodos->blq_inodos[inodo_dest].i_nbloque[m] = NULL_BLOQUE;
					}
				}
				inodos->blq_inodos[inodo_dest].size_fichero = 0;
				ext_bytemaps->bmap_inodos[inodo_dest] = 0;
				ext_superblock->s_free_inodes_count++;
				return -1;
			}

			ext_bytemaps->bmap_bloques[blq_dest] = 1;
			ext_superblock->s_free_blocks_count--;
			inodos->blq_inodos[inodo_dest].i_nbloque[j] = blq_dest;

			memcpy(memdatos[blq_dest - PRIM_BLOQUE_DATOS].dato,
			       memdatos[blq_orig - PRIM_BLOQUE_DATOS].dato,
			       SIZE_BLOQUE);
		}
	}

	// 5. Guardar el nombre y el inodo destino en el hueco del directorio.
	strcpy(directorio[hueco_dir].dir_nfich, nombredestino);
	directorio[hueco_dir].dir_inodo = inodo_dest;

	return 0;
}//FIN FUNCION COPIAR		   
		   
		   
		   
void Grabarinodosydirectorio(EXT_ENTRADA_DIR *directorio, EXT_BLQ_INODOS *inodos, FILE *fich){
	fseek(fich, 2 * SIZE_BLOQUE, SEEK_SET);
	fwrite(inodos, SIZE_BLOQUE, 1, fich);

	fseek(fich, 3 * SIZE_BLOQUE, SEEK_SET);
	fwrite(directorio, SIZE_BLOQUE, 1, fich);
}

void GrabarByteMaps(EXT_BYTE_MAPS *ext_bytemaps, FILE *fich){
	fseek(fich, 1 * SIZE_BLOQUE, SEEK_SET);
	fwrite(ext_bytemaps, SIZE_BLOQUE, 1, fich);
}

void GrabarSuperBloque(EXT_SIMPLE_SUPERBLOCK *ext_superblock, FILE *fich){
	fseek(fich, 0 * SIZE_BLOQUE, SEEK_SET);
	fwrite(ext_superblock, SIZE_BLOQUE, 1, fich);
}

void GrabarDatos(EXT_DATOS *memdatos, FILE *fich){
	fseek(fich, PRIM_BLOQUE_DATOS * SIZE_BLOQUE, SEEK_SET);
	fwrite(memdatos, SIZE_BLOQUE, MAX_BLOQUES_DATOS, fich);
}

//		FIN ALVARO



//FUNCIONES


// Funcion ComprobarComando

int ComprobarComando(char *comando, char **orden, char **argumento1, char **argumento2){
    *orden = strtok(comando, " \n");
    *argumento1 = strtok(NULL, " \n");
    *argumento2 = strtok(NULL, " \n");
    return *orden == NULL;
}


// Funcion dir()

void Directorio(EXT_ENTRADA_DIR *directorio, EXT_BLQ_INODOS *inodos){
	
	for(int i = 1; i < MAX_FICHEROS; i++){
		if (directorio[i].dir_inodo == NULL_INODO) continue;

		int n = directorio[i].dir_inodo;
		printf("%s\ttamano:%u\tinodo:%d\tbloques:", directorio[i].dir_nfich, (unsigned)inodos->blq_inodos[n].size_fichero, n);
		
		for (int j = 0; j < MAX_NUMS_BLOQUE_INODO; j++) {
			if (inodos->blq_inodos[n].i_nbloque[j] != NULL_BLOQUE) {
				printf(" %u", (unsigned)inodos->blq_inodos[n].i_nbloque[j]);
			}
		}
		printf("\n");
	}
}

//Busca que existe el fichero
int BuscaFich(EXT_ENTRADA_DIR *directorio, EXT_BLQ_INODOS *inodos, char *nombre){
	for(int i = 0; i < MAX_FICHEROS; i++){
		if (directorio[i].dir_inodo != NULL_INODO && strcmp(directorio[i].dir_nfich, nombre) == 0) {
			return i;
		}
	}
	return -1;
}



//	Funcion rename()

int Renombrar(EXT_ENTRADA_DIR *directorio, EXT_BLQ_INODOS *inodos, char *nombreantiguo, char *nombrenuevo){
	
	int pos = BuscaFich(directorio, inodos, nombreantiguo);
	
	
	if (pos == -1) {
		printf("ERROR: El fichero %s no existe\n", nombreantiguo);
		return -1;
	}
	if (BuscaFich(directorio, inodos, nombrenuevo) != -1) {
		printf("ERROR: El fichero %s ya existe\n", nombrenuevo);
		return -1;
	}
	strcpy(directorio[pos].dir_nfich, nombrenuevo);
	return 0;
}



//			MAIN

int main(){
	
	char comando[LONGITUD_COMANDO];
	char *orden;
	char *argumento1;
	char *argumento2;
	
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
     
    
	if(fent == NULL){
		printf("Error al abrir la particion\n");
		return 1;
	}
	
    memcpy(&ext_superblock,(EXT_SIMPLE_SUPERBLOCK *)&datosfich[0], SIZE_BLOQUE);
    memcpy(&directorio,(EXT_ENTRADA_DIR *)&datosfich[3], SIZE_BLOQUE);
    memcpy(&ext_bytemaps,(EXT_BYTE_MAPS *)&datosfich[1], SIZE_BLOQUE);
    memcpy(&ext_blq_inodos,(EXT_BLQ_INODOS *)&datosfich[2], SIZE_BLOQUE);
    memcpy(&memdatos,(EXT_DATOS *)&datosfich[4],MAX_BLOQUES_DATOS*SIZE_BLOQUE);

	
	
	// Buce de tratamiento de comandos
    for (;;){
		do {
			printf (">> ");
			fflush(stdin);
			fgets(comando, LONGITUD_COMANDO, stdin);
		} while (ComprobarComando(comando, &orden, &argumento1, &argumento2) != 0);
	    if (strcmp(orden,"dir")==0) {
            Directorio(directorio,&ext_blq_inodos);
            continue;
        }
		else if(strcmp(orden,"rename")==0){
			
			if (Renombrar(directorio, &ext_blq_inodos, argumento1, argumento2) == 0){
				Grabarinodosydirectorio(directorio, &ext_blq_inodos, fent);
			}
			continue;
		}
		else if(strcmp(orden,"info")==0){
			LeeSuperBloque(&ext_superblock);
			continue;
		}
		else if(strcmp(orden,"bytemaps")==0){
			Printbytemaps(&ext_bytemaps);
			continue;
		}
		else if(strcmp(orden,"imprimir")==0){
			Imprimir(directorio, &ext_blq_inodos, memdatos, argumento1);
			continue;
		}
		else if(strcmp(orden,"remove")==0){
			if(Borrar(directorio, &ext_blq_inodos, &ext_bytemaps, &ext_superblock,  argumento1,  fent) == 0){
				Grabarinodosydirectorio(directorio, &ext_blq_inodos, fent);
				GrabarByteMaps(&ext_bytemaps, fent);
				GrabarSuperBloque(&ext_superblock, fent);
			}
			continue;
		}
		else if(strcmp(orden,"copy")==0){
			if(Copiar(directorio, &ext_blq_inodos, &ext_bytemaps, &ext_superblock, memdatos, argumento1, argumento2,  fent)== 0){
				Grabarinodosydirectorio(directorio, &ext_blq_inodos, fent);
				GrabarByteMaps(&ext_bytemaps, fent);
				GrabarSuperBloque(&ext_superblock, fent);
				GrabarDatos(memdatos, fent);
			}
			continue;
		}
		
        //Si el comando es salir se habrán escrito todos los metadatos
        //faltan los datos y cerrar
        if (strcmp(orden,"salir")==0){
			GrabarDatos(memdatos,fent);
            fclose(fent);
            return 0;
        }
		
		
		//Si el comando no se ha introducido bien da error
		
		else {
			printf("Error: No existe este comando\n");
		}
    }
	
	fclose(fent);
	return 0;
}
