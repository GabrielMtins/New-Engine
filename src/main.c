#include <stdio.h>
#include <assert.h>

#include "base/ContextSDL.h"

static ContextSDL ctx;

int main(void) {
	assert(ContextSDL_Init(&ctx));

	printf("size: %zu KB\n", sizeof(ctx) / 1024);

	ContextSDL_Destroy(&ctx);

	return 0;
}
