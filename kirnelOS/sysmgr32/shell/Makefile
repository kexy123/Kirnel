# COMMANDS
CLANG := clang
CLANGPP := clang++
NASM := nasm
OBJ_COPY := llvm-objcopy
FIND = /usr/bin/find.exe

MAKE_DIR = @mkdir -p $(dir $@)

# C_FLAGS := -target i386-unknown-none-elf \
# 			-std=c23 \
# 			-ffreestanding -nostdlib -nostdinc \
#			-falign-functions=1 -falign-loops=1 \
#			-m32 -mno-sse -mno-sse2 -mno-mmx \
# 			-Wall -Wextra \
# 			-O2 \
# 			-fno-stack-protector -fno-pic -fno-pie -ffunction-sections -fdata-sections \
# 			-MMD -MP \
# 			-IkirnelOS/sysmgr32/syslib/declaration

CPP_FLAGS := -target i386-unknown-none-elf \
			-std=c++23 \
			-ffreestanding -nostdlib -nostdinc++ \
			-falign-functions=1 -falign-loops=1 \
			-m32 -mno-sse -mno-sse2 -mno-mmx \
			-Wall -Wextra \
			-O2 \
			-fno-exceptions -fno-rtti -fno-stack-protector -fno-pic -fno-pie -ffunction-sections -fdata-sections -fmodules-driver  \
			-MMD -MP \
			-IkirnelOS/sysmgr32/shell -IkirnelOS/sysmgr32/syslib/declaration

CPP_LINK_FLAGS := -target i386-unknown-none-elf \
				-fuse-ld=lld \
				-nostdlib \
				-Wl,-m,elf_i386 \
				-Wl,--gc-sections

# OBJECTS
CPP_SOURCES := $(shell $(FIND) kirnelOS/sysmgr32/shell -name '*.cpp')
CPP_OBJECTS := $(CPP_SOURCES:.cpp=_cpp.o)
CPP_OBJECTS := $(CPP_OBJECTS:kirnelOS/%=build_sub/kirnelOS/%)

EXT_OBJECTS := $(shell $(FIND) build_sub/kirnelOS/sysmgr32/syslib -name '*.o')

# DEPENDENCIES
first: $(CPPM_SOURCES) $(CPP_OBJECTS) $(ASM_OBJECTS)
final: build/kirnelOS/sysmgr32/shell.bin

# Compile all .cpp to .elf files.
build_sub/kirnelOS/%_cpp.o: kirnelOS/%.cpp
	$(MAKE_DIR)
	$(CLANGPP) $(CPP_FLAGS) -c $< -o $@

# Link all to shell.elf file.
build_sub/kirnelOS/sysmgr32/shell.elf: kirnelOS/sysmgr32/shell/linker.ld $(CPP_OBJECTS)
	$(MAKE_DIR)
	$(CLANG) $(CPP_LINK_FLAGS) -Wl,-T,kirnelOS/sysmgr32/shell/linker.ld build_sub/kirnelOS/sysmgr32/shell/entry_cpp.o $(filter-out build_sub/kirnelOS/sysmgr32/shell/entry_cpp.o,$(CPP_OBJECTS)) $(EXT_OBJECTS) -o $@

# Convert to binary object.
build/kirnelOS/sysmgr32/shell.bin: build_sub/kirnelOS/sysmgr32/shell.elf
	$(MAKE_DIR)
	$(OBJ_COPY) -O binary $< $@


clean:
	rm -rf build_sub/kirnelOS/sysmgr32/shell/
	rm -f build/kirnelOS/sysmgr32/shell.bin
