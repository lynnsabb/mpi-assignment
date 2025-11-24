CC = mpicc
CFLAGS = -Wall -O2
TARGETS = mandelbrot_static mandelbrot_dynamic mandelbrot_seq

all: $(TARGETS)

mandelbrot_static: mandelbrot_static.c
	$(CC) $(CFLAGS) -o mandelbrot_static mandelbrot_static.c

mandelbrot_dynamic: mandelbrot_dynamic.c
	$(CC) $(CFLAGS) -o mandelbrot_dynamic mandelbrot_dynamic.c

mandelbrot_seq: Mandelbrotseq.c
	gcc $(CFLAGS) -o mandelbrot_seq Mandelbrotseq.c

clean:
	rm -f $(TARGETS) *.pgm

.PHONY: all clean

