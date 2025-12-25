#include "pico/stdlib.h"
#include "IN17.h"

int main() {

    IN17_init();

    while (1)
    {

        IN17_test();

    }

    return 0;
}
