TARGET = MinerCraft
OBJS = main.o

INCDIR =
CFLAGS = -O3 -G0 -Wall -ffast-math
CXXFLAGS = $(CFLAGS) -fno-exceptions -fno-rtti
ASFLAGS = $(CFLAGS)

LIBDIR =
LIBS = -lpspgum -lpspgu -lpsppower -lpspaudio -lm -lpspdebug -lpspdisplay -lpspge -lpspctrl \
       -lpspnet -lpspnet_apctl -lpspnet_adhoc -lpspnet_adhocctl -lpspnet_adhocmatching -lpspwlan -lpsputility
LDFLAGS =

PSP_FW_VERSION = 600
PSP_LARGE_MEMORY = 2
EXTRA_TARGETS = EBOOT.PBP
PSP_EBOOT_TITLE = MinerCraft

PSPSDK = $(shell psp-config --pspsdk-path)
include $(PSPSDK)/lib/build.mak
