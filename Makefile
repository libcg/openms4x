# Matching decompilation of Siemens MS42 and MS43 firmware.
#
# Version targets are lowercase, e.g. make ms420110c6 or make ms430037.
#   make ms420110c6            extract and byte-check MS42 0110C6 against roms/MS420110C6.bin
#   make ms420110c6-extract    extract local MS42 assembly for 0110C6
#   make ms420110c6-check      byte-check MS42 0110C6 against its stock dump
#   make ms42                  run every MS42 version, oldest first
#   make ms42-extract, ms42-check, ms42-ci-stubs
#
#   make ms430037              build MS43 430037 and byte-check it against roms/MS430037.bin
#   make ms430037-extract      extract local MS43 files for 430037
#   make ms430037-build        build images/ms43_430037_{code,zerocal}.bin without the byte check
#   make ms430037-check        byte-check MS43 430037 against its stock dump
#   make ms43                  run every MS43 version, sequentially, oldest first
#   make ms43-extract, ms43-check, ms43-ci-stubs
#
# Shared targets:
#   make                       run every MS42 and MS43 version
#   make check                 byte-check every version of both families against its stock dump
#   make ci-stubs              ROM-free stubs for both families, for checkouts without roms/
#   make clean                 remove build outputs and the c166cc binaries
#   make distclean             also remove locally extracted files
# Pass IMAGES=/path/to/dir to read stock dumps from another directory (default: roms/).
#
# MS43-only tools, selected by SW_VERSION (default 430069):
#   make ms43-link, ms43-link-test       relocatable link and its tests
#   make ms43-carve, ms43-carve-check    local src/ms43/data/ for the relocatable link
#   make ms43-merge DONOR=x.bin          merge a calibration into the MS43 build
#   make ms43-test                       synthetic calibration tests
SW_VERSION ?= 430069
PY         ?= python3
IMG        := images/ms43_$(SW_VERSION)
IMAGES     ?= $(if $(MS42_IMAGES),$(MS42_IMAGES),roms)
export SW_VERSION

MS42_VERSIONS := 011025 0110ab 0110ad 0110c6
MS43_VERSIONS := 430037 430055 430056 430064 430066 430069 430070

.DEFAULT_GOAL := _internal_default

.PHONY: c166cc clean distclean
.PHONY: check ci-stubs ms42 ms43 ms42-extract ms43-extract ms42-check ms43-check ms42-ci-stubs ms43-ci-stubs
.PHONY: ms43-link ms43-link-test ms43-carve ms43-carve-check ms43-merge ms43-test
.PHONY: _internal_ms43_extract

# Extraction for the MS43-only tools, using SW_VERSION.
_internal_ms43_extract:
	$(PY) tools/ms43_extract_tables.py --version $(SW_VERSION) --images "$(IMAGES)"
	$(PY) tools/ms43_extract_asm.py --version $(SW_VERSION) --images "$(IMAGES)"

# Always recurse: src/c166cc/Makefile rebuilds the compiler only when its sources changed.
c166cc:
	$(MAKE) -C src/c166cc

ms43-merge: c166cc ms$(SW_VERSION)-build
	@test -n "$(DONOR)" || (echo "usage: make ms43-merge DONOR=file.bin [MERGE_FLAGS=--fix-checksums]"; exit 2)
	$(PY) tools/ms43_merge_cal.py --base $(IMG)_zerocal.bin --donor "$(DONOR)" -o $(IMG)_merged.bin $(MERGE_FLAGS)

ms43-test: c166cc _internal_ms43_extract
	$(PY) tools/test_cal.py

clean:
	$(MAKE) -C src/c166cc clean
	rm -f images/ms43_*.bin
	rm -rf link/out link/obj link/cache link/snap link/snap430037 link/snap430055 link/snap430056 link/snap430064 link/snap430066 link/snap430070 link/snap*.tmp

distclean: clean
	rm -rf src/ms43/generated src/ms43/asm src/ms43/boot/asm src/ms43/data src/ms42/asm src/ms42/boot/asm

# ---- link of the code area from the linker script link/ms<version>.ld (+ link/ms43.ld): see link/README.md
ms43-link: c166cc _internal_ms43_extract
	$(PY) tools/ms43_link.py all

ms43-link-test: c166cc _internal_ms43_extract
	$(PY) tools/test_link.py

# Local data sources from the stock images + the tracked layout lists link/carve (no stock bytes in the tree).
ms43-carve:
	$(PY) tools/ms43_carve.py gen

ms43-carve-check: c166cc _internal_ms43_extract
	$(PY) tools/ms43_carve.py check --link

# ---- MS43 version targets
define MS43_RULES
.PHONY: ms$(1) ms$(1)-extract ms$(1)-build ms$(1)-check
ms$(1): c166cc
	@set -e; \
	if [ -f "$(IMAGES)/MS$(1).bin" ]; then \
	  if [ -n "$${MS43_SERIAL_STEPS}" ]; then \
	    $$(MAKE) --no-print-directory ms$(1)-build; \
	    $$(MAKE) --no-print-directory ms$(1)-check; \
	  else \
	    $$(MAKE) --no-print-directory ms$(1)-extract; \
	    bout=$$$$(mktemp); cout=$$$$(mktemp); \
	    $$(MAKE) --no-print-directory ms$(1)-build > $$$$bout 2>&1 & bpid=$$$$!; \
	    $$(MAKE) --no-print-directory ms$(1)-check > $$$$cout 2>&1 & cpid=$$$$!; \
	    brc=0; crc=0; wait $$$$bpid || brc=$$$$?; wait $$$$cpid || crc=$$$$?; \
	    cat $$$$bout; cat $$$$cout; rm -f $$$$bout $$$$cout; \
	    if [ $$$$brc -ne 0 ] || [ $$$$crc -ne 0 ]; then exit 1; fi; \
	  fi; \
	else \
	  if [ -f src/ms43/generated/tables_c_data.h ] && grep -q 'ROM-free CI stub' src/ms43/generated/tables_c_data.h; then \
	    :; \
	  else \
	    existing=$$$$(ls -A src/ms43/generated src/ms43/asm src/ms43/boot/asm 2>/dev/null || true); \
	    if [ -n "$$$$existing" ]; then \
	      echo "ms$(1): missing $(IMAGES)/MS$(1).bin; existing local MS43 files were left unchanged" >&2; exit 2; \
	    fi; \
	    $$(PY) tools/ms43_ci_stubs.py --force; \
	  fi; \
	  echo "ms$(1): $(IMAGES)/MS$(1).bin not present; building and checking with ROM-free stubs"; \
	  $$(PY) tools/ms43_ci_check.py --version $(1); \
	fi

ms$(1)-extract:
	SW_VERSION=$(1) $$(PY) tools/ms43_extract_tables.py --version $(1) --images "$$(IMAGES)"
	SW_VERSION=$(1) $$(PY) tools/ms43_extract_asm.py --version $(1) --images "$$(IMAGES)"

ms$(1)-build: c166cc ms$(1)-extract
	SW_VERSION=$(1) $$(PY) tools/ms43_build.py --version $(1)

ms$(1)-check: c166cc ms$(1)-extract
	@test -f "$(IMAGES)/MS$(1).bin" || { echo "ms$(1)-check: missing $(IMAGES)/MS$(1).bin"; exit 2; }
	SW_VERSION=$(1) STOCK="$(IMAGES)/MS$(1).bin" $$(PY) tools/harness.py

endef
$(foreach v,$(MS43_VERSIONS),$(eval $(call MS43_RULES,$(v))))

# Family runs prepare the shared local files once, then build the versions in parallel.
# Each version writes only its own images, link/snap*, link/cache and link/out paths.
JOBS ?= $(shell nproc 2>/dev/null || echo 4)
# Run jobs in parallel by default. Only the top-level make sets this;
# sub-makes share its jobserver. An explicit -j wins.
ifeq ($(MAKELEVEL),0)
ifeq ($(filter -j%,$(MAKEFLAGS)),)
MAKEFLAGS += -j$(JOBS)
endif
endif

ms43: c166cc
	@$(MAKE) --no-print-directory ms43-prepare
	+$(MAKE) --no-print-directory MS43_SERIAL_STEPS=1 $(addprefix ms,$(MS43_VERSIONS))

ms43-extract:
	@set -e; for v in $(MS43_VERSIONS); do $(MAKE) --no-print-directory ms$$v-extract; done

ms43-check: c166cc
	@$(MAKE) --no-print-directory ms43-prepare
	+$(MAKE) --no-print-directory $(addsuffix -check,$(addprefix ms,$(MS43_VERSIONS)))

ms43-ci-stubs:
	$(PY) tools/ms43_ci_stubs.py

define MS42_RULES
.PHONY: ms42$(1) ms42$(1)-extract ms42$(1)-check
ms42$(1) ms42$(1)-check: c166cc ms42$(1)-extract
	@test -f "$(IMAGES)/MS42$(2).bin" || { echo "ms42$(1)-check: missing $(IMAGES)/MS42$(2).bin"; exit 2; }
	@tmp=$$$$(mktemp); $(PY) tools/ms42_match.py --version $(2) --images "$(IMAGES)" > $$$$tmp 2>&1; rc=$$$$?; cat $$$$tmp; \
	if grep -q UNCOVERED $$$$tmp; then rc=1; fi; rm -f $$$$tmp; exit $$$$rc

ms42$(1)-extract:
	$$(PY) tools/ms42_extract_asm.py --images "$(IMAGES)" --version $(2)

endef
$(eval $(call MS42_RULES,011025,011025))
$(eval $(call MS42_RULES,0110ab,0110AB))
$(eval $(call MS42_RULES,0110ad,0110AD))
$(eval $(call MS42_RULES,0110c6,0110C6))

ms42: c166cc
	@$(MAKE) --no-print-directory ms42-prepare
	+$(MAKE) --no-print-directory $(addprefix ms42,$(MS42_VERSIONS))

ms42-extract:
	@set -e; for v in $(MS42_VERSIONS); do $(MAKE) --no-print-directory ms42$$v-extract; done

ms42-check: c166cc
	@$(MAKE) --no-print-directory ms42-prepare
	+$(MAKE) --no-print-directory $(addsuffix -check,$(addprefix ms42,$(MS42_VERSIONS)))

ms42-ci-stubs:
	$(PY) tools/ms42_ci_stubs.py

.PHONY: _internal_default
_internal_default: c166cc
	+@$(MAKE) --no-print-directory ms42; a=$$?; $(MAKE) --no-print-directory ms43; b=$$?; test $$a -eq 0 -a $$b -eq 0

check: ms42-check ms43-check

ci-stubs: ms42-ci-stubs ms43-ci-stubs

check: ms43-check
ci-stubs: ms43-ci-stubs

.PHONY: ms43-prepare
# Extract the shared local MS43 files once (or write ROM-free stubs when no stock dump and no local files exist).
ms43-prepare:
	@set -e; \
	selected=; \
	for v in $(MS43_VERSIONS); do \
	  if [ -f "$(IMAGES)/MS$$v.bin" ]; then selected=$$v; break; fi; \
	done; \
	if [ -n "$$selected" ]; then \
	  $(MAKE) --no-print-directory ms$$selected-extract; \
	elif [ -f src/ms43/generated/tables_c_data.h ] && grep -q 'ROM-free CI stub' src/ms43/generated/tables_c_data.h; then \
	  :; \
	else \
	  existing=$$(ls -A src/ms43/generated src/ms43/asm src/ms43/boot/asm 2>/dev/null || true); \
	  if [ -n "$$existing" ]; then \
	    echo "ms43: stock dumps missing from $(IMAGES); existing local MS43 files were left unchanged" >&2; exit 2; \
	  fi; \
	  $(PY) tools/ms43_ci_stubs.py --force; \
	fi

# ---- per-file compiles
# Each C file is compiled by its own c166cc process into link/obj/<version>/, and make -j
# runs those processes together.  A file is recompiled only when it, a header it includes,
# the address bindings, the per-file flags, the environment or the compiler changed.
# tools/ccfile.py prepares the one-file view of the tree and combines the outputs.
CCFILE := $(PY) tools/ccfile.py
CC_SRC := src/ms43
CC_CFLAGS := $(notdir $(wildcard src/ms43/*.c))
CC_BFILES := $(addprefix boot/,$(notdir $(wildcard src/ms43/boot/*.c)))
CC_FILES := $(CC_CFLAGS) $(CC_BFILES)
CC_INPUTS := $(shell find $(CC_SRC) -type f \( -name '*.c' -o -name '*.h' -o -name '*.s' -o -name '*.asm' -o -name '*.inc' \) 2>/dev/null)
CC_KEY = $(subst /,__,$1)
ccobj = link/obj/$(SW_VERSION)

.PHONY: cc-units cc-image FORCE
FORCE:

cc-units: $(ccobj)/units.out
cc-image: $(ccobj)/image.bin

link/obj/%/env: FORCE
	@mkdir -p $(dir $@)
	@$(CCFILE) stamp-env --out $@

$(ccobj)/flags: link/boot.ld tools/ccunits.py FORCE
	@mkdir -p $(dir $@)
	@$(CCFILE) stamp-flags --out $@

$(ccobj)/binds: $(CC_INPUTS) src/c166cc/c166cc $(ccobj)/env
	@mkdir -p $(dir $@)
	@SW_VERSION=$(SW_VERSION) $(CCFILE) stamp-binds --src $(CC_SRC) --out $@

CC_COMMON = $(ccobj)/binds $(ccobj)/flags $(ccobj)/env src/c166cc/c166cc tools/ccfile.py
CC_FF = --file-flags $(abspath $(ccobj)/flags)

define CC_FILE_RULES
$$(ccobj)/d/$(call CC_KEY,$(1)).d: $$(CC_SRC)/$(1)
	@mkdir -p $$(dir $$@)
	@$$(CCFILE) deps --src $$(CC_SRC) --file $(1) --out $$@ --target $$@

$$(ccobj)/u/$(call CC_KEY,$(1)).out: $$(CC_SRC)/$(1) $$(ccobj)/d/$(call CC_KEY,$(1)).d $$(CC_COMMON)
	@mkdir -p $$(dir $$@)
	$$(CCFILE) units --src $$(CC_SRC) --file $(1) --out $$(ccobj)/u/$(call CC_KEY,$(1)) -- $$(CC_FF)

$$(ccobj)/i/$(call CC_KEY,$(1)).bin: $$(CC_SRC)/$(1) $$(ccobj)/d/$(call CC_KEY,$(1)).d $$(CC_COMMON)
	@mkdir -p $$(dir $$@)
	$$(CCFILE) image --src $$(CC_SRC) --file $(1) --out $$(ccobj)/i/$(call CC_KEY,$(1)) -- $$(CC_FF)
endef
$(foreach f,$(CC_FILES),$(eval $(call CC_FILE_RULES,$(f))))

$(ccobj)/u/asm.out: $(CC_COMMON)
	@mkdir -p $(dir $@)
	$(CCFILE) asm-units --src $(CC_SRC) --out $(ccobj)/u/asm -- $(CC_FF)

$(ccobj)/i/asm.bin: $(CC_COMMON)
	@mkdir -p $(dir $@)
	$(CCFILE) asm-image --src $(CC_SRC) --out $(ccobj)/i/asm -- $(CC_FF)

$(ccobj)/i/stub.bin: $(CC_COMMON)
	@mkdir -p $(dir $@)
	$(CCFILE) stub-image --src $(CC_SRC) --out $(ccobj)/i/stub -- $(CC_FF)

$(ccobj)/units.out: $(foreach f,$(CC_FILES),$(ccobj)/u/$(call CC_KEY,$(f)).out) $(ccobj)/u/asm.out
	$(CCFILE) combine-units --src $(CC_SRC) --dir $(ccobj) --out $(ccobj)/units

$(ccobj)/image.bin: $(foreach f,$(CC_FILES),$(ccobj)/i/$(call CC_KEY,$(f)).bin) $(ccobj)/i/asm.bin $(ccobj)/i/stub.bin
	$(CCFILE) combine-image --src $(CC_SRC) --dir $(ccobj) --out $(ccobj)/image

-include $(wildcard link/obj/*/d/*.d)

.PHONY: ms42-prepare
# Extract the shared local MS42 assembly once.
ms42-prepare:
	@set -e; \
	for v in 011025 0110AB 0110AD 0110C6; do \
	  if [ -f "$(IMAGES)/MS42$$v.bin" ]; then $(PY) tools/ms42_extract_asm.py --images "$(IMAGES)" --version $$v; fi; \
	done

# ---- MS42 per-file compiles
# Same scheme as the MS43 rules above, for the c166cc --units run of src/ms42.
CC42_SRC := src/ms42
cc42obj = link/obj/ms42-$(SW_VERSION)
CC42_FILES := $(notdir $(wildcard src/ms42/*.c)) $(addprefix boot/,$(notdir $(wildcard src/ms42/boot/*.c)))
CC42_INPUTS := $(shell find $(CC42_SRC) -type f \( -name '*.c' -o -name '*.h' -o -name '*.s' -o -name '*.asm' -o -name '*.inc' \) 2>/dev/null)
CC42_RUN := --run 0xE07E:ldr_pwm_freq_set --run 0xE05C:ldr_ram_test_096CE --run 0xE000:ldr_ssc_pwm_0991C --run 0xE000:ldr_ssc_diag_09C0E

.PHONY: ms42-cc-units
ms42-cc-units: $(cc42obj)/ms42-units.out

$(cc42obj)/ms42-binds: $(CC42_INPUTS) src/c166cc/c166cc $(cc42obj)/env
	@mkdir -p $(dir $@)
	@SW_VERSION=$(SW_VERSION) $(CCFILE) stamp-binds --src $(CC42_SRC) --out $@

CC42_COMMON = $(cc42obj)/ms42-binds $(cc42obj)/env src/c166cc/c166cc tools/ccfile.py $(CC42_SRC)/ver/$(SW_VERSION)/c166cc.flags
CC42_FF = $(CC42_RUN) --file-flags $(abspath $(CC42_SRC)/ver/$(SW_VERSION)/c166cc.flags)

define CC42_FILE_RULES
$$(cc42obj)/d/$(call CC_KEY,$(1)).d: $$(CC42_SRC)/$(1)
	@mkdir -p $$(dir $$@)
	@$$(CCFILE) deps --src $$(CC42_SRC) --file $(1) --out $$@ --target $$@

$$(cc42obj)/u/$(call CC_KEY,$(1)).out: $$(CC42_SRC)/$(1) $$(cc42obj)/d/$(call CC_KEY,$(1)).d $$(CC42_COMMON)
	@mkdir -p $$(dir $$@)
	$$(CCFILE) units --src $$(CC42_SRC) --file $(1) --out $$(cc42obj)/u/$(call CC_KEY,$(1)) -- $$(CC42_FF)
endef
$(foreach f,$(CC42_FILES),$(eval $(call CC42_FILE_RULES,$(f))))

$(cc42obj)/u/asm42.out: $(CC42_COMMON)
	@mkdir -p $(dir $@)
	$(CCFILE) asm-units --src $(CC42_SRC) --out $(cc42obj)/u/asm42 -- $(CC42_FF)

$(cc42obj)/ms42-units.out: $(foreach f,$(CC42_FILES),$(cc42obj)/u/$(call CC_KEY,$(f)).out) $(cc42obj)/u/asm42.out
	$(CCFILE) combine-units --src $(CC42_SRC) --dir $(cc42obj) --out $(cc42obj)/ms42-units --asm asm42
