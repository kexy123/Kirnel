# COMMANDS
CLANG := clang
OBJ_COPY := llvm-objcopy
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

C_LINK_FLAGS := -target i386-unknown-none-elf \
				-fuse-ld=lld \
				-nostdlib \
				-Wl,-m,elf_i386 \
				-Wl,--gc-sections

# OBJECTS
C_SOURCES := $(shell $(FIND) kirnelOS/boot_record -name '*.c')
C_OBJECTS := $(C_SOURCES:.c=.o)
C_OBJECTS := $(C_OBJECTS:kirnelOS/boot_record/%=build_sub/kirnelOS/boot_record/%)

ASM_SOURCES := $(shell $(FIND) kirnelOS/boot_record -name '*.asm')
ASM_OBJECTS := $(ASM_SOURCES:.asm=.o)
ASM_OBJECTS := $(ASM_OBJECTS:kirnelOS/boot_record/%=build_sub/kirnelOS/boot_record/%)

EXT_OBJECTS := $(shell $(FIND) build_sub/kirnelOS/sysmgr32/krnllib -name '*.o') $(shell $(FIND) build_sub/kirnelOS/sysmgr32/syslib -name '*.o')

# DEPENDENCIES
first: $(ASM_OBJECTS) $(C_OBJECTS)
final: build/bootrec.bin

# Compile all .asm to .elf files.
build_sub/kirnelOS/boot_record/%.o: kirnelOS/boot_record/%.asm
	$(MAKE_DIR)
	$(NASM) -f elf32 $< -o $@

# Compile all .c to .elf files.
build_sub/kirnelOS/boot_record/%.o: kirnelOS/boot_record/%.c
	$(MAKE_DIR)
	$(CLANG) $(C_FLAGS) -c $< -o $@

# Link all to the bootrec.elf file.
build_sub/bootrec.elf: kirnelOS/boot_record/linker.ld $(ASM_OBJECTS) $(C_OBJECTS) $(EXT_OBJECTS)
	$(MAKE_DIR)
	$(CLANG) $(C_LINK_FLAGS) -Wl,-T,kirnelOS/boot_record/linker.ld build_sub/kirnelOS/boot_record/kernel_boot.o $(filter-out build_sub/kirnelOS/boot_record/kernel_boot.o,$(C_OBJECTS)) $(ASM_OBJECTS) $(EXT_OBJECTS) -o $@

# Convert to binary object.
build/bootrec.bin: build_sub/bootrec.elf
	$(MAKE_DIR)
	$(OBJ_COPY) -O binary $< $@


clean:
	rm -rf build_sub/kirnelOS/boot_record/
	rm -f build/bootrec.bin