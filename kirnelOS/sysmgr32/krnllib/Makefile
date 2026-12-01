# COMMANDS
CLANG := clang
NASM := nasm
MAKE_DIR = @mkdir -p $(dir $@)
FIND = /usr/bin/find.exe

C_FLAGS := -target i386-unknown-none-elf \
			-std=c23 \
			-ffreestanding -nostdlib -nostdinc \
			-falign-functions=1 -falign-loops=1 \
			-m32 -mno-sse -mno-sse2 -mno-mmx \
			-Wall -Wextra \
			-O2 \
			-fno-stack-protector -fno-pic -fno-pie -ffunction-sections -fdata-sections \
			-MMD -MP \
			-IkirnelOS/sysmgr32/krnllib -IkirnelOS/sysmgr32/syslib/declaration

# OBJECTS
C_SOURCES := $(shell $(FIND) kirnelOS/sysmgr32/krnllib -name '*.c')
C_OBJECTS := $(C_SOURCES:.c=.o)
C_OBJECTS := $(C_OBJECTS:kirnelOS/sysmgr32/krnllib/%=build_sub/kirnelOS/sysmgr32/krnllib/%)

ASM_SOURCES := $(shell $(FIND) kirnelOS/sysmgr32/krnllib -name '*.asm')
ASM_OBJECTS := $(ASM_SOURCES:.asm=.o)
ASM_OBJECTS := $(ASM_OBJECTS:kirnelOS/sysmgr32/krnllib/%=build_sub/kirnelOS/sysmgr32/krnllib/%)

# DEPENDENCIES
first: $(ASM_OBJECTS) $(C_OBJECTS)
final:

# Compile all .asm to .elf files.
build_sub/kirnelOS/sysmgr32/krnllib/%.o: kirnelOS/sysmgr32/krnllib/%.asm
	$(MAKE_DIR)
	$(NASM) -f elf32 $< -o $@

# Compile all .c to .elf files.
build_sub/kirnelOS/sysmgr32/krnllib/%.o: kirnelOS/sysmgr32/krnllib/%.c
	$(MAKE_DIR)
	$(CLANG) $(C_FLAGS) -c $< -o $@


clean:
	rm -rf build_sub/kirnelOS/sysmgr32/krnllib/