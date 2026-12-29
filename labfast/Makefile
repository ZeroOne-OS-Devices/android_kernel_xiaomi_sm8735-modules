obj-m := labfast.o labbefore.o
ccflags-y += -I$(srctree)/drivers/iommu -I$(srctree) -Wno-unused-function
modules:
	$(MAKE) -C $(KERNEL_SRC) M=$(M) modules
