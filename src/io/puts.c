#include <stdio.h>
#include <internal/io.h>

int puts(const char *str) {
    while (*str) { // scriu fiecare caracter pana la terminatorul de sir
	    write(1, str, 1);
        str++;
    }

    write(1, "\n", 1);
    return 1;
}
