SKETCH := $(notdir $(CURDIR)).ino
PORT := /dev/ttyUSB0
FQBN := arduino:avr:uno
HWID := 1a86:7523
BAUDRATE := 9600

.PHONY: attatch detatch compile upload monitor clean

all: upload

attatch:
	@echo "Attatching ports to linux wrappers..."
	@usbipd.exe list | grep -q "$(HWID).*Attached" || usbipd.exe attach --wsl --hardware-id $(HWID)

detatch:
	@echo "Detatching ports..."
	-@usbipd.exe detach --hardware-id $(HWID)

compile:
	@echo "Created $(SKETCH) file..."
	@touch $(SKETCH)
	@echo "Compiling..."
	@arduino-cli compile --build-property "compiler.cpp.extra_flags=-I." --fqbn $(FQBN) .; ret=$$? && rm -f $(SKETCH); exit $$ret;

upload: attatch
	@echo "Creaated $(SKETCH) file..."
	@touch $(SKETCH)
	@sleep 1
	@echo "Compiling and uploading code to $(FQBN) at port $(PORT)..."
	@arduino-cli compile --build-property "compiler.cpp.extra_flags=-I." -u -p $(PORT) --fqbn $(FQBN) .; ret=$$? && rm -f $(SKETCH); exit $$ret

monitor:
	@echo "Starting serial monitor to listen for port $(PORT) at $(BAUDRATE) baud..."
	@arduino-cli monitor -p $(PORT) -c baudrate=$(BAUDRATE)

clean:
	@echo "Cleaning up build files..."
	@rm -f $(SKETCH) *.o
