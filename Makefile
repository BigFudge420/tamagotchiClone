SKETCH := $(notdir $(CURDIR)).ino
PORT := /dev/ttyUSB0
FQBN := arduino:avr:uno
BAUDRATE := 9600

.PHONY: clean-compile compile upload monitor clean

all: upload

format:
	@echo "Formatting files..."
	@clang-format -i src/*.cpp src/**/*.cpp src/**/*.h

clean-compile:
	@echo "Created $(SKETCH) file..."
	@touch $(SKETCH)
	@echo "Compiling cleanly..."
	@arduino-cli compile --clean  --build-property "compiler.cpp.extra_flags=-I." --fqbn $(FQBN) .; ret=$$? && rm -f $(SKETCH); exit $$ret;

compile:
	@echo "Created $(SKETCH) file..."
	@touch $(SKETCH)
	@echo "Compiling..."
	@arduino-cli compile --build-property "compiler.cpp.extra_flags=-I." --fqbn $(FQBN) .; ret=$$? && rm -f $(SKETCH); exit $$ret;

upload:
	@echo "Created $(SKETCH) file..."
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
