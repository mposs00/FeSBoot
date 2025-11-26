# Toolchains
CC_HOST      ?= clang

CROSS_PREFIX ?= riscv32ima-unknown-none-elf
CC_BARE      ?= $(CROSS_PREFIX)-gcc
OBJCOPY      ?= $(CROSS_PREFIX)-objcopy

# Output names
HOSTED_ELF   ?= hosted
BARE_ELF     ?= bare.elf
BARE_BIN     ?= bare.bin

# Common flags
CFLAGS_COMMON  := -std=c11 -Wall -Wextra -Iinclude

CFLAGS_HOST   ?= $(CFLAGS_COMMON) -O2

# Bare-metal / freestanding flags
CFLAGS_BARE   ?= $(CFLAGS_COMMON) -O2 -ffreestanding -nostdlib -nostartfiles -fno-builtin \
                 -march=rv32ima -mabi=ilp32 -DBAREMETAL
LDFLAGS_BARE  ?= -nostdlib -T linker.ld -Wl,-Map=$(BARE_ELF:.elf=.map)

# Source files
HOST_SRCS := $(wildcard src/hosted/*.c) $(wildcard src/common/*.c)
BARE_SRCS := $(wildcard src/bare/*.c)   $(wildcard src/common/*.c)

# Object files
HOST_OBJS := $(HOST_SRCS:src/%.c=build/hosted/%.o)
BARE_OBJS := $(BARE_SRCS:src/%.c=build/bare/%.o)

.PHONY: all hosted bare clean

all: hosted bare

# Hosted native binary (uses clang and host libc)
hosted: $(HOST_OBJS)
	$(CC_HOST) $(CFLAGS_HOST) $^ -o $(HOSTED_ELF)

# Bare-metal ELF (freestanding RISC-V)
$(BARE_ELF): $(BARE_OBJS)
	$(CC_BARE) $(CFLAGS_BARE) $(LDFLAGS_BARE) $^ -o $@

# Flat binary from bare-metal ELF
bare: $(BARE_ELF)
	$(OBJCOPY) -O binary $(BARE_ELF) $(BARE_BIN)

# Compilation rules

# Hosted objects
build/hosted/%.o: src/%.c
	@mkdir -p $(@D)
	$(CC_HOST) $(CFLAGS_HOST) -c $< -o $@

# Bare-metal objects
build/bare/%.o: src/%.c
	@mkdir -p $(@D)
	$(CC_BARE) $(CFLAGS_BARE) -c $< -o $@

clean:
	rm -rf build $(HOSTED_ELF) $(BARE_ELF) $(BARE_BIN) *.map
