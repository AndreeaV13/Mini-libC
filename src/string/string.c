// SPDX-License-Identifier: BSD-3-Clause

#include <string.h>

char *strcpy(char *destination, const char *source)
{
	/* TODO: Implement strcpy(). */
	char * p_destionation = destination; //salvez adresa initiala a destinatiei
	while (*source != '\0') { //iau fiecare litera, pana ajung la caracterul null
		*p_destionation = *source;
		p_destionation++;
		source++;
	}
	*p_destionation = '\0'; //adaug caracterul null la final
	return destination;
}

char *strncpy(char *destination, const char *source, size_t len)
{
	/* TODO: Implement strncpy(). */
	char *p_destination = destination;
		while (*source != '\0' && len > 0) {
			*p_destination = *source;
			p_destination++;
			source++;
			len--;
		}
		while (len > 0) { //daca len inca nu este 0 dupa ce source s-a terminat, adaug caracterul null pana len ajunge 0
			*p_destination = '\0';
			p_destination++;
			len--;
		}
	return destination;
}

char *strcat(char *destination, const char *source)
{
	/* TODO: Implement strcat(). */
	char *p_destination = destination;
	while (*p_destination != '\0') { //ma duc la finalul sirului destinatie
		p_destination++;
	}
	while (*source != '\0') {
		*p_destination = *source;
		p_destination++;
		source++;
	}
	*p_destination = '\0'; //adaug caracterul null la final
	return destination;
}

char *strncat(char *destination, const char *source, size_t len)
{
	/* TODO: Implement strncat(). */
	char *p_destination = destination;
	while (*p_destination != '\0') { //ma duc la finalul sirului destinatie
		p_destination++;
	}
	while (*source != '\0' && len > 0) {
		*p_destination = *source;
		p_destination++;
		source++;
		len--;
	}
	while (len > 0) { //daca len inca nu este 0 dupa ce source s-a terminat, adaug caracterul null pana len ajunge 0
		*p_destination = '\0';
		p_destination++;
		len--;
	}
	*p_destination = '\0'; //adaug caracterul null la final
	return destination;
}

int strcmp(const char *str1, const char *str2)
{
	/* TODO: Implement strcmp(). */
	while (*str1 != '\0' && *str2 != '\0') {
        if (*str1 != *str2) {
            break;
        }
        str1++;
        str2++;
    }

	return (unsigned char)*str1 - (unsigned char)*str2;
}

int strncmp(const char *str1, const char *str2, size_t len)
{
	/* TODO: Implement strncmp(). */
	while (*str1 != '\0' && *str2 != '\0' && len > 0) {
        if (*str1 != *str2) {
            break;
        }
        str1++;
        str2++;
		len--;
    }

	if (len == 0) {
		return 0;
	}

	return (unsigned char)*str1 - (unsigned char)*str2;
}

size_t strlen(const char *str)
{
	size_t i = 0;

	for (; *str != '\0'; str++, i++)
		;

	return i;
}

char *strchr(const char *str, int c)
{
	/* TODO: Implement strchr(). */
	while (*str != '\0') {
		if (*str == (char)c) {
			return (char *)str;
		}
		str++;
	}

	if (c == '\0') { //daca caut caracterul null
		return (char *)str; //returnez aderesa caracterului null
	}

	return NULL;
}

char *strrchr(const char *str, int c)
{
	/* TODO: Implement strrchr(). */
	char *last_ap = NULL;
	while (*str != '\0') {
		if (*str == (char)c) {
			last_ap = (char *)str;
		}
		str++;
	}

	if (last_ap != NULL) {
		return last_ap;
	}

	if (c == '\0') { //daca caut caracterul null
		return (char *)str; //returnez aderesa caracterului null
	}

	return NULL;
}

char *strstr(const char *haystack, const char *needle)
{
	/* TODO: Implement strstr(). */
	if (*needle == '\0') {
    	return (char *)haystack;
    }

    const char *pointer_h = haystack;

    while (*pointer_h != '\0') {
        if (*pointer_h == *needle) {
            const char *p1 = pointer_h; //pointer_h este pozitia curenta in haystack
            const char *p2 = needle; //p2 este pozitia curenta in needle

            while (*p2 != '\0') {
				if (*p1 != *p2) {
					break;
				}
				p1++;
				p2++;
			}

            if (*p2 == '\0') {
                return (char *)pointer_h;
            }
        }
        pointer_h++;
    }

	return NULL;
}

char *strrstr(const char *haystack, const char *needle)
{
	/* TODO: Implement strrstr(). */
	// cazul cand needle este sir vid, returnez adresa ultimului caracter null din haystack
    if (*needle == '\0') {
        const char *end_h = haystack;
        while (*end_h != '\0') {
            end_h++;
        }
        return (char *)end_h;
    }

	const char *pointer_h = haystack;
    const char *last_ap = NULL;

    while (*pointer_h != '\0') {
        if (*pointer_h == *needle) {
            const char *p1 = pointer_h;
            const char *p2 = needle;

            while (*p2 != '\0') {
                if (*p1 != *p2) {
                    break;
                }
                p1++;
                p2++;
            }

            if (*p2 == '\0') {
                last_ap = pointer_h; //actualizez ultima aparitie gasita
            }
        }
        pointer_h++;
    }

    return (char *)last_ap;
}

void *memcpy(void *destination, const void *source, size_t num)
{
	/* TODO: Implement memcpy(). */
	if (destination == source || num == 0) {
        return destination;
	}

	unsigned char *p_destination = (unsigned char *)destination;
	const unsigned char *p_source = (const unsigned char *)source;;

	for (size_t i = 0; i < num; i++) {
		*(p_destination + i) = *(p_source + i);
	}

	return destination;
}

void *memmove(void *destination, const void *source, size_t num)
{
	/* TODO: Implement memmove(). */
	if (destination == source || num == 0) {
        return destination;
	}

	unsigned char *p_destination = (unsigned char *)destination;
	const unsigned char *p_source = (const unsigned char *)source;

	if (p_destination < p_source || p_destination >= p_source + num) {
		for (size_t i = 0; i < num; i++) {
			*(p_destination + i) = *(p_source + i);
		}

	} else {
		for (size_t i = num; i > 0; i--) {
			*(p_destination + i - 1) = *(p_source + i - 1);
		}
	}
	return destination;
}

int memcmp(const void *ptr1, const void *ptr2, size_t num)
{
	/* TODO: Implement memcmp(). */
	const unsigned char *p_ptr1 = (const unsigned char *)ptr1;
	const unsigned char *p_ptr2 = (const unsigned char *)ptr2;

	for (size_t i = 0; i < num; i++) {
		if (*(p_ptr1 + i) != *(p_ptr2 + i)) {
			if (*(p_ptr1 + i) < *(p_ptr2 + i)) {
				return *(p_ptr1 + i) - *(p_ptr2 + i);
			} else {
				return *(p_ptr1 + i) - *(p_ptr2 + i);
			}
		}
	}

	return 0;
}

void *memset(void *source, int value, size_t num)
{
	/* TODO: Implement memset(). */
	unsigned char *p_source = (unsigned char *)source;

	for (size_t i = 0; i < num; i++) {
		*(p_source + i) = (unsigned char)value;
	}

	return source;
}
