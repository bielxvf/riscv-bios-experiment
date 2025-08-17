#define NOB_IMPLEMENTATION
#define NOB_STRIP_PREFIX
#include "nob.h"

#define OBJECT_UTILS "utils.o"
#define SOURCE_UTILS "utils.s"

#define SOURCE_BIOS "bios.c"
#define OBJECT_BIOS "bios.o"

#define SOURCE_BIOS_START "bios-start.s"
#define OBJECT_BIOS_START "bios-start.o"

#define ELF_BIOS "bios.elf"

#define SOURCE_LINKER "linker.ld"

/* TODO: Use Nob_Procs */

bool build_utils()
{
  Cmd cmd = {0};
  cmd_append(
    &cmd,
    "riscv64-linux-gnu-gcc",
    "-c",
    "-O0",
    "-ffreestanding",
    "-march=rv64i",
    "-mabi=lp64",
    "-o", OBJECT_UTILS,
    SOURCE_UTILS
  );
  return cmd_run_sync_and_reset(&cmd);
}

bool build_bios()
{
  Cmd cmd = {0};
  cmd_append(
    &cmd,
    "riscv64-linux-gnu-gcc",
    "-std=c89",
    "-c",
    "-O0",
    "-ffreestanding",
    "-march=rv64i",
    "-mabi=lp64",
    "-o", OBJECT_BIOS,
    SOURCE_BIOS
  );
  return cmd_run_sync_and_reset(&cmd);
}

bool build_bios_start()
{
  Cmd cmd = {0};
  cmd_append(
    &cmd,
    "riscv64-linux-gnu-gcc",
    "-c",
    "-O0",
    "-ffreestanding",
    "-march=rv64i",
    "-mabi=lp64",
    "-o", OBJECT_BIOS_START,
    SOURCE_BIOS_START
  );
  return cmd_run_sync_and_reset(&cmd);
}

bool build_link_objects()
{
  Cmd cmd = {0};
  cmd_append(
    &cmd,
    "riscv64-linux-gnu-ld",
    "-T", SOURCE_LINKER,
    "-m", "elf64lriscv",
    "-o", ELF_BIOS,
    OBJECT_BIOS_START,
    OBJECT_BIOS,
    OBJECT_UTILS
  );
  return cmd_run_sync_and_reset(&cmd);
}

bool build()
{
  return build_utils() &&
    build_bios() &&
    build_bios_start() &&
    build_link_objects();
}

bool run()
{
  Cmd cmd = {0};
  cmd_append(
    &cmd,
    "qemu-system-riscv64",
    "-nographic",
    "-serial", "mon:stdio",
    "-machine", "virt",
    "-bios", "bios.elf"
  );
  return cmd_run_sync_and_reset(&cmd);
}

bool clean()
{
  delete_file(OBJECT_BIOS);
  delete_file(OBJECT_BIOS_START);
  delete_file(OBJECT_UTILS);
  delete_file(ELF_BIOS);
  return true;
}

int main(int argc, char **argv)
{
  NOB_GO_REBUILD_URSELF(argc, argv);

  if (argc == 1 || strcmp("build", argv[1]) == 0) {
    return build();
  } else if (strcmp("run", argv[1]) == 0) {
    return run();
  } else if (strcmp("clean", argv[1]) == 0) {
    return clean();
  }

  return 1;
}
