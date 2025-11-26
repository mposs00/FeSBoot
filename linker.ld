/* linker.ld — minimalist bare-metal linker script producing a raw binary
   The output is a flat image intended to be loaded into memory and jumped to.
   No ELF headers, no program headers, no runtime metadata.

   Assumptions:
   - Your code defines an entry symbol: _start
   - The loader will place this image at LOAD_ADDR and jump to it
*/

OUTPUT_FORMAT("binary")
ENTRY(_start)

/* Adjust to match your platform's load address */
LOAD_ADDR = 0x00100000;

SECTIONS
{
    /* Physical load address */
    . = LOAD_ADDR;

    /* Code */
    .text : ALIGN(16)
    {
        *(.text.entry)
        *(.text*)
    }

    /* Read-only data */
    .rodata : ALIGN(16)
    {
        *(.rodata*)
    }

    /* Initialized data */
    .data : ALIGN(16)
    {
        *(.data*)
    }

    /* Uninitialized data */
    .bss : ALIGN(16)
    {
        __bss_start = .;
        *(.bss*)
        *(COMMON)
        __bss_end = .;
    }

    /* Optional symbols for runtime setup */
    __image_start = LOAD_ADDR;
    __image_end   = .;
    __image_size  = __image_end - __image_start;
}
