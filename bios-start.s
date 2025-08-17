/* startup bootstrap */
/* stack allocation and jumping to main */

.section .text._start
.global _start
_start:
  la sp, __stack_top /* load stack pointer */
  add s0, sp, zero /* set frame pointer */
  jal zero, main
loop: j loop /* in case main returns we just spin */

.section .data
.space 1024*8
.align 16     /* ABI says stack must be */
              /* allocated in units of the largest variable size */
__stack_top:  /* stack grows from the bottom */
