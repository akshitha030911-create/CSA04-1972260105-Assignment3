CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -O2
all: libcrypto_demo.so bank_static bank_dynamic bank_dlopen

demo_lib.o: demo_lib.c
	$(CC) $(CFLAGS) -fPIC -c demo_lib.c -o demo_lib.o

libcrypto_demo.so: demo_lib.o
	$(CC) -shared -o $@ $^

demo_lib_static.o: demo_lib.c
	$(CC) $(CFLAGS) -c demo_lib.c -o demo_lib_static.o

bank_static: demo.c demo.h demo_lib_static.o
	$(CC) $(CFLAGS) demo.c demo_lib_static.o -o $@

bank_dynamic: demo.c demo.h libcrypto_demo.so
	$(CC) $(CFLAGS) demo.c -L. -lcrypto_demo -Wl,-rpath,'$$ORIGIN' -o $@

bank_dlopen: bank_dlopen.c libcrypto_demo.so
	$(CC) $(CFLAGS) bank_dlopen.c -ldl -o $@

clean:
	rm -f *.o *.so bank_static bank_dynamic bank_dlopen
.PHONY: all clean
