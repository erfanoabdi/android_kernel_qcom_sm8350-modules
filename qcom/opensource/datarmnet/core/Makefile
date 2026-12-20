KERNEL_SRC ?= /lib/modules/$(shell uname -r)/build

# $(M) may be relative to the kernel source so that the object files land in
# the kernel output directory instead of the read-only module source tree.
M ?= $(shell pwd)

KBUILD_OPTIONS := RMNET_CORE_ROOT=$(KERNEL_SRC)/$(M)
KBUILD_OPTIONS += MODNAME?=rmnet_core

all:
	$(MAKE) -C $(KERNEL_SRC) M=$(M) modules $(KBUILD_OPTIONS)

modules_install:
	$(MAKE) INSTALL_MOD_STRIP=1 -C $(KERNEL_SRC) M=$(M) modules_install

clean:
	$(MAKE) -C $(KERNEL_SRC) M=$(M) clean
