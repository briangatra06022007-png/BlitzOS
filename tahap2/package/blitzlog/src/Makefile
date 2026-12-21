obj-m += blitzlog.o
KDIR ?= $(LINUX_DIR)
all:
$(MAKE) -C $(KDIR) M=$(PWD) modules
clean:
$(MAKE) -C $(KDIR) M=$(PWD) clean
