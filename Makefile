
TARGET = EBOOT
OBJS = main.o

INCDIR =
CFLAGS = -O2 -G0 -Wall
ASFLAGS = $(CFLAGS)

LIBS = -lpspgu -lpspdisplay -lpspctrl

EXTRA_TARGETS = EBOOT.PBP
PSP_EBOOT_TITLE = Super Mario Bros Native PSP

include $(PSPSDK)/lib/build.mak
