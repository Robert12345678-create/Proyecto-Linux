# Proyecto-Linux: simulador de un sistema de ficheros

Proyecto escrito en C que simula un sistema de ficheros simplificado, inspirado en ext. Toda la partición se guarda en el fichero binario particion.bin, organizada en superbloque, bytemaps, inodos, directorio y bloques de datos.

Desde su propio intérprete de comandos se puede consultar el estado de la partición (info, bytemaps) y listar, mostrar, renombrar, copiar y borrar ficheros (dir, imprimir, rename, copy, remove). Con salir se cierra el programa.

El objetivo es entender cómo un sistema operativo gestiona internamente los ficheros: cómo reserva y libera inodos y bloques, y cómo guarda esos cambios en disco.
