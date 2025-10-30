// SPDX-License-Identifier: BSD-3-Clause

#include <internal/mm/mem_list.h>
#include <internal/types.h>
#include <internal/essentials.h>
#include <sys/mman.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>


void *malloc(size_t size)
{
	/* TODO: Implement malloc(). */
	if (size == 0) {
		size = 1;
	}

	//adaug la inceput size_t pentru a retine dimensiunea alocata
	size_t total = size + sizeof(size_t);

	//rezerv memorie
	void *base = mmap(NULL, total, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);

	if (base == MAP_FAILED) {
		errno = ENOMEM;
		return NULL;
	}

	//salvez dimensiunea totala la inceputul blocului
	*(size_t *)base = total;

	return (char *)base + sizeof(size_t);
}

void *calloc(size_t nmemb, size_t size)
{
	/* TODO: Implement calloc(). */
	//verificare overflow
	if (nmemb != 0 && size > (size_t)-1 / nmemb) {
		errno = ENOMEM;
		return NULL;
	}

	//calculez numarul total de bytes
	size_t bytes = nmemb * size;

	//daca este 0, aloc macar 1 byte
	if (bytes == 0) {
		bytes = 1;
	}

	//aloc memoria
	void *p = malloc(bytes);

	//daca malloc a esuat
	if (!p) {
		errno = ENOMEM;
		return NULL;
	}

	//initializez memoria cu 0
	memset(p, 0, bytes);

	return p;
}

void free(void *ptr)
{
	/* TODO: Implement free(). */
	if (ptr == NULL) {
		return;
	}

	void *base = (char *)ptr - sizeof(size_t); // pointer la inceputul blocului alocat
	size_t total = *(size_t *)base; // dimensiunea totala a blocului

	(void) munmap(base, total);
}

void *realloc(void *ptr, size_t size)
{
	/* TODO: Implement realloc(). */
	if (ptr == NULL) {
		return malloc(size);
	}

	//daca size este 0, eliberez memoria si returnez NULL
	if (size == 0) {
		free(ptr);
		return NULL;
	}

	//obtin dimensiunea veche
	void *old_base   = (char *)ptr - sizeof(size_t); // pointer la inceputul blocului alocat
	size_t old_total = *(size_t *)old_base; // dimensiunea totala a blocului
	size_t old_size  = old_total - sizeof(size_t); // dimensiunea utila a blocului

	//aloc noua zona de memorie
	void *newp = malloc(size);
	if (!newp) {
		return NULL;
	}

	//copiez datele din vechea zona in noua zona
	size_t n = old_size < size ? old_size : size; // aleg minimul dintre cele doua dimensiuni
	memcpy(newp, ptr, n); // copiez n bytes
	free(ptr);

	return newp;
}

void *reallocarray(void *ptr, size_t nmemb, size_t size)
{
	/* TODO: Implement reallocarray(). */

	//verificare overflow
	if (nmemb != 0 && size > (size_t)-1 / nmemb) {
		errno = ENOMEM;
		return NULL;
	}

	return realloc(ptr, nmemb * size);
}
