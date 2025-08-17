#if !defined(TRUE)
  #define TRUE 1
#endif

#if !defined(FALSE)
  #define FALSE 0
#endif

typedef unsigned int uint32;
typedef unsigned char boolean;

#define QEMU_POWEROFF 0x100000

#define UART0_BASE 0x10000000

#define REG(base, offset) (*((volatile unsigned char *)(base + offset)))

#define UART0_DR REG(UART0_BASE, 0x0)
#define UART0_FCR REG(UART0_BASE, 0x2)
#define UART0_LSR REG(UART0_BASE, 0x5)

/* UART FIFO Control Register enable bit */
#define UARTFCR_FFENA  0x01


#define UARTLSR_DR  0x01

/* UART Line Status Register Transmit Hold Register Empty bit */
#define UARTLSR_THRE  0x20

#define UART0_RX_READY  (UART0_LSR & UARTLSR_DR)
#define UART0_TX_READY  (UART0_LSR & UARTLSR_THRE)

static void uart_put_char(char c)
{
  while (!UART0_TX_READY);

  UART0_DR = c;
}

static void uart_print(const char *string)
{
  for (; *string != '\0'; string++) {
    if (*string == '\n') {
      uart_put_char('\r');
    }

    uart_put_char(*string);
  }
}

static char uart_get_char()
{
  while (!UART0_RX_READY);

  return UART0_DR;
}

static uint32 string_get_line(char *buffer, uint32 buffer_size)
{
  char c;
  uint32 i;

  for (i = 0; i < buffer_size; i++) {
    c = uart_get_char();
    if (c == '\r' || c == '\n') {
      uart_print("\r\n");
      break;
    }

    if (c == '\b') {
      if (i > 0) {
        i--;
        uart_print("\b \b");
      }
      continue;
    }

    buffer[i] = c;
    uart_put_char(c);
  }

  buffer[i] = '\0';

  return i;
}

static boolean string_equal(const char *string_left, const char *string_right)
{
  while (*string_left != '\0' && *string_right != '\0') {
    if (*string_left != *string_right) return FALSE;

    string_left++;
    string_right++;
  }

  return *string_left == '\0' && *string_right == '\0';
}

static void poweroff()
{
  *((volatile uint32 *) QEMU_POWEROFF) = 0x5555;
  while (TRUE);
}

/* Supposedly, QEMU CPU has as clock frequency of 10MHz */
#define TIME_TIMER_FREQUENCY 10000000ULL

/* rdtime.s */
extern unsigned long long rdtime();

static unsigned long long time_get()
{
  return rdtime();
}

/* TODO: Doesn't work */
static void time_sleep_micro(unsigned long microseconds)
{
  unsigned long long begin;
  unsigned long long ticks;

  begin = time_get();
  ticks = (TIME_TIMER_FREQUENCY / 1000000ULL) * microseconds;

  while (time_get() - begin < ticks);
}

void main()
{
  uint32 len;
  UART0_FCR = UARTFCR_FFENA;

  uart_print("RISCV BIOS shell\n");
  while (TRUE) {
    uart_print("> ");
    char buffer[512];
    len = string_get_line(buffer, 512);
    if (string_equal("poweroff", buffer)) {
      poweroff();
    }
  }
}
