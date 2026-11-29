#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <dlfcn.h>

typedef int (*score_fn)(int);
int main(void) {
    dlerror();
    void *handle = dlopen("./libcrypto_demo.so", RTLD_NOW | RTLD_LOCAL);
    if (!handle) {
        fprintf(stderr, "Could not load optional library: %s\n", dlerror());
        return EXIT_FAILURE;
    }
    dlerror();
    score_fn score = (score_fn)dlsym(handle, "demo_encrypt_score");
    const char *err = dlerror();
    if (err) {
        fprintf(stderr, "Could not find function: %s\n", err);
        dlclose(handle);
        return EXIT_FAILURE;
    }
    printf("Runtime-loaded library result = %d\n", score(1234));
    dlclose(handle);
    return EXIT_SUCCESS;
}
