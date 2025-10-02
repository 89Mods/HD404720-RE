ASL_PREFIX = /run/media/tholin/8a6b8802-051e-45a8-8492-771202e4c08a/asl-avalonsemi
ASL = $(ASL_PREFIX)/asl
P2BIN = $(ASL_PREFIX)/p2bin
ARCH = HD614081

%.p: %.asm
	$(ASL) -L -cpu $(ARCH) $<

%.bin: %.p
	$(P2BIN) $<

boot: boot.bin
	java ToConstArray.java boot.bin > boot_data.h

clean:
	rm -rf *.bin *.p *.lst

all: clean boot

.PHONY: all
