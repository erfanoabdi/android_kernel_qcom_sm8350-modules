# the dataipa root (config/, drivers/) is three levels above this directory
KBUILD_OPTIONS += DATAIPA_ROOT=$(KERNEL_SRC)/$(M)/../../..

all: modules ;

clean:
	$(MAKE) -C $(KERNEL_SRC) M=$(M) clean

%:
	$(MAKE) -C $(KERNEL_SRC) M=$(M) $@ $(KBUILD_OPTIONS)
