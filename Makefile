CC = gcc
CFLAGS = -O2 -Wall

SRC = src

all: libv1.dll libv2.dll prog1.exe prog2.exe

# ---------- DLL v1 ----------
libv1.dll: $(SRC)/libv1.c $(SRC)/contracts.h
	$(CC) $(CFLAGS) -shared -o libv1.dll $(SRC)/libv1.c \
	-Wl,--out-implib,libv1.a

# ---------- DLL v2 ----------
libv2.dll: $(SRC)/libv2.c $(SRC)/contracts.h
	$(CC) $(CFLAGS) -shared -o libv2.dll $(SRC)/libv2.c \
	-Wl,--out-implib,libv2.a

# ---------- prog1 (compile-time linking) ----------
prog1.exe: $(SRC)/prog1_linked.c $(SRC)/contracts.h libv1.a
	$(CC) $(CFLAGS) -o prog1.exe $(SRC)/prog1_linked.c -L. -lv1

# ---------- prog2 (runtime loading) ----------
prog2.exe: $(SRC)/prog2_runtime.c
	$(CC) $(CFLAGS) -o prog2.exe $(SRC)/prog2_runtime.c

clean:
	rm -f *.dll *.a *.exe
