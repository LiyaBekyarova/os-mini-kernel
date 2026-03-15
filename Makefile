all:
	gcc -o test miniOS.c test.c

clean:
	rm -f test