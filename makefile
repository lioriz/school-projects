#all the libs I want
LIBS := Log.so \
	DS.so \
	CDR.so \
	SObj.a \

#Where the fuck are they?
LIB_PATH= ../../libs

#Give me the long version ../../libExample.so
FULL_LIBS = $(foreach DIR,$(LIBS), $(LIB_PATH)/lib$(DIR) )

#Make it short  -lExample
SHORT_LIBS = $(foreach DIR,$(basename $(LIBS)),-l$(DIR) )

all:
	@echo Here is a list of libs:
	@echo $(LIBS)
	@echo
	@echo Do you want it with full path?
	@echo $(FULL_LIBS)
	@echo
	@echo Or do you like short and simple?
	@echo $(SHORT_LIBS)
	@echo
	@echo Makefile is your friend.
	@echo Show him love, and he will love you back.
