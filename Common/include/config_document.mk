#-------------------------------------------------
# Documents libs & defines config
#-------------------------------------------------
INC				:= $(INC) -I../../../Application/include
LIBDIR			:= $(LIBDIR) -lole32 -loleaut32 -lshell32 -lmsvcrt-os
CDEFS			:= $(CDEFS) -DTESTDRIVE_DOCUMENT -DDOCUMENT_EXPORTS -DUSE_TESTDRIVE
EXTRA_CFLAGS	:= -O3 -DNDEBUG

BUILD_TARGET	= $(TARGET_SO)

include $(TESTDRIVE_PROFILE)/common/utils/include/util.mk
