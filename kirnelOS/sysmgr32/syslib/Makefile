# COMMANDS
CLANG := clang
CLANGPP := clang++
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
			-IkirnelOS/sysmgr32/syslib/declaration

CPP_FLAGS := -target i386-unknown-none-elf \
			-std=c++23 \
			-ffreestanding -nostdlib -nostdinc++ \
			-falign-functions=1 -falign-loops=1 \
			-m32 -mno-sse -mno-sse2 -mno-mmx \
			-Wall -Wextra \
			-O2 \
			-fno-exceptions -fno-rtti -fno-stack-protector -fno-pic -fno-pie -ffunction-sections -fdata-sections \
			-MMD -MP \
			-IkirnelOS/sysmgr32/syslib/declaration

MAKE_DIR = @mkdir -p $(dir $@)

# OBJECTS
C_SOURCES := $(shell $(FIND) kirnelOS/sysmgr32/syslib -name '*.c')
C_OBJECTS := $(C_SOURCES:.c=_c.o)
C_OBJECTS := $(C_OBJECTS:kirnelOS/sysmgr32/syslib/%=build_sub/kirnelOS/sysmgr32/syslib/%)

CPP_SOURCES := $(shell $(FIND) kirnelOS/sysmgr32/syslib -name '*.cpp')
CPP_OBJECTS := $(CPP_SOURCES:.cpp=_cpp.o)
CPP_OBJECTS := $(CPP_OBJECTS:kirnelOS/sysmgr32/syslib/%=build_sub/kirnelOS/sysmgr32/syslib/%)

ASM_SOURCES := $(shell $(FIND) kirnelOS/sysmgr32/syslib -name '*.asm')
ASM_OBJECTS := $(ASM_SOURCES:.asm=_asm.o)
ASM_OBJECTS := $(ASM_OBJECTS:kirnelOS/sysmgr32/syslib/%=build_sub/kirnelOS/sysmgr32/syslib/%)

# DEPENDENCIES
first: $(ASM_OBJECTS) $(C_OBJECTS) $(CPP_OBJECTS)
final:

# Compile all .asm to .elf files.
build_sub/kirnelOS/sysmgr32/syslib/%_asm.o: kirnelOS/sysmgr32/syslib/%.asm
	$(MAKE_DIR)
	$(NASM) -f elf32 $< -o $@

# Compile all .c to .elf files.
build_sub/kirnelOS/sysmgr32/syslib/%_c.o: kirnelOS/sysmgr32/syslib/%.c
	$(MAKE_DIR)
	$(CLANG) $(C_FLAGS) -c $< -o $@

# Compile all .cpp to .elf files.
build_sub/kirnelOS/sysmgr32/syslib/%_cpp.o: kirnelOS/sysmgr32/syslib/%.cpp
	$(MAKE_DIR)
	$(CLANGPP) $(CPP_FLAGS) -c $< -o $@


clean:
	rm -rf build_sub/kirnelOS/sysmgr32/syslib/
