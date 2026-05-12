/***********************************************
-------------Sistemas operativos---------------
* pontificia universidad javeriana
fecha: 11/05/2026
* Taller 02 fork
Objetivos: Aplicar los conceptos de procesos y comunicación entre procesos
*************************************************/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

typedef struct{// estructura que ayudará a identificar a los hijos y la suma que hagan
  int num;// contiene la suma de los numeros
  char* nombre;// contiene el nombre del archivo
}hijo;

int leerarchivo(char *nombreArchivo, int cantidad);//función para leer archivos
//////////////////////////////////////////////////////////////////////
//          FUNCIÓN DE LECTURA DE ARCHIVOS Y SUMA DE NÚMEROS        //
//////////////////////////////////////////////////////////////////////
int leerarchivo(char *nombreArchivo, int cantidad) {
    FILE *archivo = fopen(nombreArchivo, "r");// crea archivo file con el nombre recibido en modo lectura 
    if (archivo == NULL) {//equivalente de try catch para notificar errores de lectura
        printf("Error: No se pudo abrir %s\n", nombreArchivo);
        return 0;
    }

    int num = 0, total = 0, i = 0;
    char stop = ' ';

// ciclo while, mientras i sea menor a cantidad, y el archivo pueda seguir siendo leído el ciclo continuará
    while (i < cantidad && fscanf(archivo, "%d", &num) == 1) {
        total += num;
        i++;}
    
    int encontrado = 0;// ciclo que busca verificar si hay un "." para determinar el fin del archivo
    while (fscanf(archivo, " %c", &stop) == 1) {
        if (stop == '.') {
            encontrado = 1;
            break;
        }
    }

    if (!encontrado) {// sin no encuentra el "." infroma al usuario
        printf("Error: No se encontro el '.' en %s.\n", nombreArchivo);
    }

    fclose(archivo);// se cierra el archivo
    //printf("%d , ", total);
    return total;
}
//////////////////////////////////////////////////////////////////////
//                                MAIN                              //  
//////////////////////////////////////////////////////////////////////
int main(int argc, char *argv[]) {
    if (argc >5 || argc <5) {// si los argumentos varian en cantidad, se muestra un mensaje de error y se cierra el programa
        printf("Uso: %s <archivo00> <N1> <archivo01> <N2>\n", argv[0]);
        return 1;
    }
    char* arch0 = argv[1];          
    int num0 = atoi(argv[2]);   
    char* arch1 = argv[3];       
    int num1 = atoi(argv[4]); 
    
    //printf("nombre archivo 1: '%s', cantidad de números: %d\nombre archivo 2: '%s', cantidad de números : %d\n", arch0, num0, arch1, num1);

  	int pipefd[2]; //archivo descriptor para el pipe

	if(pipe (pipefd)==-1)// si el pipe es -1 significa que hay problemas en la creación del pipe y se sale con código de error.
	{
	perror("PIPE");
	exit(EXIT_FAILURE);
	}
	// se crea el proceso Padre
	pid_t pid;
        // por medio de un ciclo "for" se crean 3 procesos hijos
    for (int i = 0; i < 3; i++) {
        pid = fork();

        if (pid < 0) {// de existir, se captura el error de la creación del proceso hijo y se termina el programa
            perror("Error al crear el fork");
            exit(1);
        }

        if (pid == 0) {// 
    
            if (i == 0) {//hijo 1 calcula la sumaA total del arreglo del fichero00
                hijo a;
                a.nombre=arch0;
                a.num= leerarchivo(arch0,num0);
                write(pipefd[1], &a, sizeof(a));
                close(pipefd[1]);
                //printf("%d\n", a);
            } 
            else if (i == 1) {//hijo 2 calcula la sumaB total del arreglo del fichero01
                hijo b;
                b.nombre=arch1;
                b.num= leerarchivo(arch1,num1);
                write(pipefd[1], &b, sizeof(b));
                close(pipefd[1]);                
                //printf("%d\n", b);
            } 
            else if (i == 2) {//hijo 3 calcula la suma total desde los dos arreglos
                hijo c;
                c.nombre="total";
                c.num =0;
                c.num += leerarchivo(arch0,num0);
                c.num += leerarchivo(arch1,num1);
                write(pipefd[1], &c, sizeof(c));
                close(pipefd[1]);
                break;
               //printf("%d\n", c);
            }
            //exit(0); 
            
          hijo recibido;// se crea una variable hijo que contendrá el mensaje hacia el padre de parte de cada uno de los hijos
            for (int j = 0; j < 3; j++) {
              if (read(pipefd[0], &recibido, sizeof(hijo)) > 0) // se lee el pipe mientras el hijo "recibido" tenga algo que entregar
              {
                printf("Padre recibió del Hijo encargado de leer archivo '%s' el valor: '%d'\n", 
                    recibido.nombre, recibido.num);
              }
        	
            }
     
        }
    }
    close(pipefd[0]);// se cierra el pipe de lectura y se termina el programa 
    return 0;
}
