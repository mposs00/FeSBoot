#pragma once

#ifdef BAREMETAL
#include "defs.h"

void free(void* ptr);
void* malloc(size_t size);
void* calloc(size_t nmemb, size_t size);
void *memset(void *dest, int ch, size_t count);
#else
#include <stdlib.h>
#include <string.h>
#endif