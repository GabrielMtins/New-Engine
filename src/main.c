#include <stdio.h>
#include <assert.h>

#include "base/ContextSDL.h"

static ContextSDL ctx;

int main(void) {
	assert(ContextSDL_Init(&ctx));

	ContextSDL_Destroy(&ctx);

	return 0;
}
