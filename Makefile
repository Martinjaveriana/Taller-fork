###############################################################
#       Pontificia Universidad Javeriana
#       autor: julian Díaz
#       Fecha: 11-05-2026
#       Archivo para automatizacion de procesos de compilacion
###############################################################

GCC = gcc
PROGRAMAS = taller_procesos

all: ${PROGRAMAS}

taller_procesos:
	$(GCC) $@.c -o $@

clean:
	rm -f ${PROGRAMAS}
