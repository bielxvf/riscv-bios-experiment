SECTIONS
{
  . = 0x80000000; /* QEMU default load address to run BIOS */
  .text : {
    KEEP(*(.text._start)); /* place _start first */
    *(.text*); /* program .text section */
  }
  . = ALIGN (CONSTANT (COMMONPAGESIZE)); /* prevent linker jamming data into .text section */
  .data : {
    *(.data*); /* stack */
  }
}
