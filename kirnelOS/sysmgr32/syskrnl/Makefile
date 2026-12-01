# COMMANDS
CLANG := clang
NASM := nasm
OBJ_COPY := llvm-objcopy
FIND = /usr/bin/find.exe

MAKE_DIR = @mkdir -p $(dir $@)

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

C_LINK_FLAGS := -target i386-unknown-none-elf \
				-fuse-ld=lld \
				-nostdlib \
				-Wl,-m,elf_i386 \
				-Wl,--gc-sections

# OBJECTS
C_SOURCES := $(shell $(FIND) kirnelOS/sysmgr32/syskrnl -name '*.c')
C_OBJECTS := $(C_SOURCES:.c=.o)
C_OBJECTS := $(C_OBJECTS:kirnelOS/%=build_sub/kirnelOS/%)

ASM_SOURCES := $(shell $(FIND) kirnelOS/sysmgr32/syskrnl -name '*.asm')
ASM_OBJECTS := $(ASM_SOURCES:.asm=.o)
ASM_OBJECTS := $(ASM_OBJECTS:kirnelOS/%=build_sub/kirnelOS/%)

EXT_OBJECTS := $(shell $(FIND) build_sub/kirnelOS/sysmgr32/krnllib -name '*.o') $(shell $(FIND) build_sub/kirnelOS/sysmgr32/syslib -name '*.o')

# DEPENDENCIES
first: $(C_OBJECTS) $(ASM_OBJECTS)
final: build/kirnelOS/sysmgr32/syskrnl.bin

# Compile all .asm to .elf files.
build_sub/kirnelOS/%.o: kirnelOS/%.asm
	$(MAKE_DIR)
	$(NASM) -f elf32 $< -o $@

# Compile all .c to .elf files.
build_sub/kirnelOS/%.o: kirnelOS/%.c
	$(MAKE_DIR)
	$(CLANG) $(C_FLAGS) -c $< -o $@

# Link all to syskrnl.elf file.
build_sub/kirnelOS/sysmgr32/syskrnl.elf: kirnelOS/sysmgr32/syskrnl/linker.ld $(C_OBJECTS) $(ASM_OBJECTS) $(EXT_OBJECTS)
	$(MAKE_DIR)
	$(CLANG) $(C_LINK_FLAGS) -Wl,-T,kirnelOS/sysmgr32/syskrnl/linker.ld build_sub/kirnelOS/sysmgr32/syskrnl/entry.o $(filter-out build_sub/kirnelOS/sysmgr32/syskrnl/entry.o,$(C_OBJECTS) $(ASM_OBJECTS)) $(EXT_OBJECTS) -o $@

# Convert to binary object.
build/kirnelOS/sysmgr32/syskrnl.bin: build_sub/kirnelOS/sysmgr32/syskrnl.elf
	$(MAKE_DIR)
	$(OBJ_COPY) -O binary $< $@


clean:
	rm -rf build_sub/kirnelOS/sysmgr32/syskrnl/
	rm -f build/kirnelOS/sysmgr32/syskrnl.bin
