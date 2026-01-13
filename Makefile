# SPDX-FileCopyrightText: 2025 IObundle
#
# SPDX-License-Identifier: MIT

CORE := iob_soc

SIMULATOR ?= xcelium
SYNTHESIZER ?= yosys
LINTER ?= spyglass
BOARD ?= iob_aes_ku040_db_g

BUILD_DIR ?= $(shell nix-shell --run "py2hwsw $(CORE) print_build_dir")

USE_INTMEM ?= 1
USE_EXTMEM ?= 0
INIT_MEM ?= 1

# Vivado customization hooks directory (relative to maindir)
# Example: VIVADO_INPUT=hardware/fpga/vivado/my_tcl_hooks/
VIVADO_INPUT ?=

# Optional benchmark directory (empty = use default hello_world)
BENCHMARK_DIR ?=

# Convert to absolute path if provided (so it works from build dir)
ifneq ($(VIVADO_INPUT),)
    VIVADO_INPUT_ABS := $(shell cd $(VIVADO_INPUT) 2>/dev/null && pwd)
    ifeq ($(VIVADO_INPUT_ABS),)
        $(error VIVADO_INPUT path does not exist: $(VIVADO_INPUT))
    endif
else
    VIVADO_INPUT_ABS :=
endif

VERSION ?=$(shell cat iob_soc.py | grep version | cut -d '"' -f 4)

ifneq ($(DEBUG),)
EXTRA_ARGS +=--debug_level $(DEBUG)
endif

setup:
	nix-shell --run "py2hwsw $(CORE) setup --no_verilog_lint --py_params 'use_intmem=$(USE_INTMEM):use_extmem=$(USE_EXTMEM):init_mem=$(INIT_MEM)' $(EXTRA_ARGS)"

ibex-setup:
	@echo "=== Generating Ibex RTL files ==="
	$(MAKE) -C submodules/iob_ibex generate-ibex

	@echo "=== Copying Ibex files to build directory ==="
	$(MAKE) -C submodules/iob_ibex copy-ibex COPY_DIR=../../../$(CORE)_V$(VERSION)/hardware/src/

	@echo "=== Cleaning temporary Ibex build files ==="
	$(MAKE) -C submodules/iob_ibex clean-ibex


pc-emul-run:
	nix-shell --run "make clean setup"
	make ibex-setup
	nix-shell --run "make -C ../$(CORE)_V$(VERSION)/ pc-emul-run"

pc-emul-test:
	nix-shell --run "make clean setup"
	make ibex-setup
	nix-shell --run "make -C ../$(CORE)_V$(VERSION)/ pc-emul-run"

sim-run:
	nix-shell --run "make clean setup"
	make ibex-setup
	nix-shell --run "make -C ../$(CORE)_V$(VERSION)/ sim-run SIMULATOR=$(SIMULATOR)"

sim-test:
	nix-shell --run "make clean setup USE_INTMEM=1 USE_EXTMEM=0 INIT_MEM=1"
	make ibex-setup
	nix-shell --run "make -C ../$(CORE)_V$(VERSION)/ sim-run SIMULATOR=icarus"
	nix-shell --run "make clean setup USE_INTMEM=1 USE_EXTMEM=0 INIT_MEM=0"
	make ibex-setup
	nix-shell --run "make -C ../$(CORE)_V$(VERSION)/ sim-run SIMULATOR=verilator"
	nix-shell --run "make clean setup USE_INTMEM=1 USE_EXTMEM=1 INIT_MEM=0"
	make ibex-setup
	nix-shell --run "make -C ../$(CORE)_V$(VERSION)/ sim-run SIMULATOR=verilator"
	nix-shell --run "make clean setup USE_INTMEM=0 USE_EXTMEM=1 INIT_MEM=0"
	make ibex-setup
	nix-shell --run "make -C ../$(CORE)_V$(VERSION)/ sim-run SIMULATOR=verilator"

fpga-run:
	nix-shell --run "make clean setup"
	make ibex-setup 
	nix-shell --run "make -C ../$(CORE)_V$(VERSION)/ fpga-fw-build BOARD=$(BOARD) BENCHMARK_DIR='$(BENCHMARK_DIR)'"
	make -C ../$(CORE)_V$(VERSION)/ fpga-run BOARD=$(BOARD) VIVADO_INPUT='$(VIVADO_INPUT_ABS)'


fpga-bit-only:
	nix-shell --run "make clean setup"
	make ibex-setup
	nix-shell --run "make -C ../$(CORE)_V$(VERSION)/ fpga-build BOARD=$(BOARD) VIVADO_INPUT='$(VIVADO_INPUT_ABS)'"

fpga-fw-run:
	rm -f ../$(CORE)_V$(VERSION)/hardware/fpga/*.bin ../$(CORE)_V$(VERSION)/hardware/fpga/*.hex
	nix-shell --run "make -C ../$(CORE)_V$(VERSION)/software clean"
	nix-shell --run "make -C ../$(CORE)_V$(VERSION)/ fpga-fw-build BOARD=$(BOARD) BENCHMARK_DIR='$(BENCHMARK_DIR)'"
	make -C ../$(CORE)_V$(VERSION)/hardware/fpga iob_soc_firmware.hex
	make -C ../$(CORE)_V$(VERSION)/ fpga-run BOARD=$(BOARD) VIVADO_INPUT='$(VIVADO_INPUT_ABS)'

fpga-test:
	make clean setup fpga-run BOARD=iob_cyclonev_gt_dk USE_INTMEM=1 USE_EXTMEM=0 INIT_MEM=1 VIVADO_INPUT='$(VIVADO_INPUT_ABS)'
	make clean setup fpga-run BOARD=iob_cyclonev_gt_dk USE_INTMEM=0 USE_EXTMEM=1 INIT_MEM=0 VIVADO_INPUT='$(VIVADO_INPUT_ABS)'
	make clean setup fpga-run BOARD=iob_aes_ku040_db_g USE_INTMEM=1 USE_EXTMEM=0 INIT_MEM=1 VIVADO_INPUT='$(VIVADO_INPUT_ABS)'
	make clean setup fpga-run BOARD=iob_aes_ku040_db_g USE_INTMEM=0 USE_EXTMEM=1 INIT_MEM=0 VIVADO_INPUT='$(VIVADO_INPUT_ABS)'

syn-build: clean
	nix-shell --run "make clean setup"
	make ibex-setup
	nix-shell --run " make -C ../$(CORE)_V$(VERSION)/ syn-build SYNTHESIZER=$(SYNTHESIZER)"

lint-run: clean
	nix-shell --run "make clean setup"
	make ibex-setup
	nix-shell --run "make -C ../$(CORE)_V$(VERSION)/ lint-run LINTER=$(LINTER)"

doc-build:
	nix-shell --run "make clean setup"
	make ibex-setup
	nix-shell --run "make -C ../$(CORE)_V$(VERSION)/ doc-build"

doc-test:
	nix-shell --run "make clean setup"
	make ibex-setup
	nix-shell --run "make -C ../$(CORE)_V$(VERSION)/ doc-test"


test-all: pc-emul-test sim-test fpga-test syn-build lint-run doc-build doc-test



# Install board server and client
board_server_install:
	make -C lib board_server_install

board_server_uninstall:
	make -C lib board_server_uninstall

board_server_status:
	systemctl status board_server

.PHONY: setup ibex-setup sim-test fpga-test doc-test test-all board_server_install board_server_uninstall board_server_status


clean:
	nix-shell --run "py2hwsw $(CORE) clean --build_dir '$(BUILD_DIR)'"
	@rm -rf ../*.summary ../*.rpt
	@find . -name \*~ -delete

# Remove all __pycache__ folders with python bytecode
python-cache-clean:
	find . -name "*__pycache__" -exec rm -rf {} \; -prune

.PHONY: clean python-cache-clean

# Tester

tester-sim-run:
	nix-shell --run "make clean setup"
	make ibex-setup
	nix-shell --run "make -C ../$(CORE)_V$(VERSION)/tester/ sim-run SIMULATOR=$(SIMULATOR)"

tester-fpga-run:
	nix-shell --run "make clean setup"
	make ibex-setup
	nix-shell --run " make -C ../$(CORE)_V$(VERSION)/tester/ fpga-fw-build BOARD=$(BOARD) BENCHMARK_DIR='$(BENCHMARK_DIR)'"
	make -C ../$(CORE)_V$(VERSION)/tester/ fpga-run BOARD=$(BOARD) VIVADO_INPUT='$(VIVADO_INPUT_ABS)'

.PHONY: tester-sim-run tester-fpga-run