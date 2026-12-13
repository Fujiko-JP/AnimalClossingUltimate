.SUFFIXES:

ifeq ($(strip $(DEVKITARM)),)
$(error DEVKITARM is not set. Use the devkitpro/devkitarm container.)
endif
ifeq ($(strip $(DEVKITPRO)),)
$(error DEVKITPRO is not set. Use the devkitpro/devkitarm container.)
endif

TOPDIR   := $(CURDIR)
include $(DEVKITARM)/3ds_rules

TARGET   := AnimalCrossingUltimate
PLGINFO  := plugin.plgInfo
BUILD    := build
SOURCES  := source
INCLUDES := include

# CTRPluginFramework is supplied by the CTRPF Blank Template environment.
CTRPFLIB ?= $(DEVKITPRO)/libctrpf

ARCH     := -march=armv6k -mtune=mpcore -mfloat-abi=hard -mtp=soft
CFLAGS   := $(ARCH) -Os -mword-relocations -fomit-frame-pointer \
            -ffunction-sections -fno-strict-aliasing -D__3DS__ \
            -finput-charset=UTF-8 -fexec-charset=UTF-8
CXXFLAGS := $(CFLAGS) -fno-rtti -fno-exceptions -std=gnu++11
ASFLAGS  := $(ARCH)
LDFLAGS  := -T $(TOPDIR)/3gx.ld $(ARCH) -Os \
            -Wl,--gc-sections,--strip-discarded,--strip-debug

LIBS     := -lctrpf -lctru
LIBDIRS  := $(CTRPFLIB) $(CTRULIB) $(PORTLIBS)

ifneq ($(BUILD),$(notdir $(CURDIR)))
export OUTPUT   := $(CURDIR)/$(TARGET)
export TOPDIR   := $(CURDIR)
export VPATH    := $(CURDIR)/$(SOURCES)
export DEPSDIR  := $(CURDIR)/$(BUILD)

CPPFILES := $(notdir $(wildcard $(SOURCES)/*.cpp))
CFILES   := $(notdir $(wildcard $(SOURCES)/*.c))
SFILES   := $(notdir $(wildcard $(SOURCES)/*.s))
export LD       := $(CXX)
export OFILES   := $(CPPFILES:.cpp=.o) $(CFILES:.c=.o) $(SFILES:.s=.o)
export INCLUDE  := -I$(CURDIR)/$(INCLUDES) \
                   -I$(CTRPFLIB)/include \
                   -I$(CTRULIB)/include \
                   -I$(BUILD)
export LIBPATHS := -L$(CTRPFLIB)/lib -L$(CTRULIB)/lib $(foreach d,$(PORTLIBS),-L$(d)/lib)

.PHONY: all clean re check-deps
all: check-deps $(BUILD)

check-deps:
	@test -f "$(CTRPFLIB)/include/CTRPluginFramework.hpp" || \
	  (echo "ERROR: CTRPluginFramework headers not found at $(CTRPFLIB)/include"; exit 1)
	@test -f "$(CTRPFLIB)/lib/libctrpf.a" || \
	  (echo "ERROR: libctrpf.a not found at $(CTRPFLIB)/lib"; exit 1)
	@command -v 3gxtool >/dev/null || \
	  (echo "ERROR: 3gxtool is not installed"; exit 1)

$(BUILD):
	@mkdir -p $@
	@$(MAKE) --no-print-directory -C $(BUILD) -f $(TOPDIR)/Makefile

clean:
	rm -rf $(BUILD) $(OUTPUT).3gx $(OUTPUT).elf

re: clean all

else
DEPENDS := $(OFILES:.o=.d)

$(OUTPUT).3gx: $(OFILES)

%.3gx: %.elf
	@echo "Creating $(notdir $@)"
	@3gxtool -s $(word 1,$^) $(TOPDIR)/$(PLGINFO) $@

-include $(DEPENDS)
endif
