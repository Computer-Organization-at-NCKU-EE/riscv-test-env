#include <stdint.h>

#include <stddef.h>

void ram_init(void) {
    // initialize .bss section
    extern char _sbss[];
    extern char _ebss[];
    for (unsigned long i = (unsigned long)_sbss; i < (unsigned long)_ebss; i++) {
        *(volatile uint8_t *)i = 0; // zero initialize byte-by-byte
    }

    // copy .data section from ROM to RAM
    extern char _sidata[];
    extern char _sdata[];
    extern char _edata[];
    size_t data_copy_size     = (size_t)(_edata - _sdata);
    volatile uint8_t *src_ptr = (uint8_t *)_sidata;
    volatile uint8_t *dst_ptr = (uint8_t *)_sdata;
    for (size_t i = 0; i < data_copy_size; i++) {
        *(dst_ptr++) = *(src_ptr++);
    }
}
