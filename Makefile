# MS43 matching decompilation.
#
#   make                       run every MS43 version (same as make ms43)
#   make ms430037              build MS43 430037 and byte-check it against roms/MS430037.bin
#   make ms430037-extract      extract local MS43 files for 430037
#   make ms430037-build        build images/ms43_430037_{code,zerocal}.bin
#   make ms430037-check        byte-check MS43 430037 against its stock dump
#   make ms43                  run every MS43 version
#   make ms43-extract          extract local MS43 files
#   make ms43-check            byte-check every MS43 version
#   make check                 same as make ms43-check
#   make ci-stubs, ms43-ci-stubs   ROM-free MS43 stubs, for checkouts without roms/
#   make clean                 remove build outputs and the c166cc binaries
#   make distclean             also remove locally extracted files
# Use make -jN to run in parallel.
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
IMAGES     ?= roms
export SW_VERSION

MS43_VERSIONS := 430037 430055 430056 430064 430066 430069 430070

.DEFAULT_GOAL := ms43

.PHONY: c166cc clean distclean
.PHONY: check ci-stubs ms43 ms43-extract ms43-check ms43-ci-stubs
.PHONY: ms43-link ms43-link-test ms43-carve ms43-carve-check ms43-merge ms43-test

# Always recurse: src/c166cc/Makefile rebuilds the compiler only when its sources changed.
c166cc:
	$(MAKE) -C src/c166cc

ms43-merge: ms$(SW_VERSION)-build
	@test -n "$(DONOR)" || (echo "usage: make ms43-merge DONOR=file.bin [MERGE_FLAGS=--fix-checksums]"; exit 2)
	$(PY) tools/ms43_merge_cal.py --base $(IMG)_zerocal.bin --donor "$(DONOR)" -o $(IMG)_merged.bin $(MERGE_FLAGS)

ms43-test: c166cc ms43-extract
	$(PY) tools/test_cal.py

clean:
	$(MAKE) -C src/c166cc clean
	rm -f images/ms43_*.bin
	rm -rf link/out link/obj link/cache link/snap link/snap430037 link/snap430055 link/snap430056 link/snap430064 link/snap430066 link/snap430070 link/snap*.tmp

distclean: clean
	rm -rf src/ms43/generated src/ms43/asm src/ms43/boot/asm src/ms43/data

# ---- link of the code area from the linker script link/ms<version>.ld (+ link/ms43.ld): see link/README.md
ms43-link: c166cc ms43-extract
	$(PY) tools/ms43_link.py all

ms43-link-test: c166cc ms43-extract
	$(PY) tools/test_link.py

# Local data sources from the stock images + the tracked layout lists link/carve (no stock bytes in the tree).
ms43-carve:
	$(PY) tools/ms43_carve.py gen

ms43-carve-check: c166cc ms43-extract
	$(PY) tools/ms43_carve.py check --link

# ---- MS43 extraction
# Any present dump selects the extraction; the extracted files include every dump found.
MS43_PRESENT := $(foreach v,$(MS43_VERSIONS),$(if $(wildcard $(IMAGES)/MS$(v).bin),$(v)))
ms43-extract:
	@test -n "$(MS43_PRESENT)" || { echo "ms43-extract: no stock dump in $(IMAGES)"; exit 2; }
	$(PY) tools/ms43_extract_tables.py --version $(firstword $(MS43_PRESENT)) --images "$(IMAGES)"
	$(PY) tools/ms43_extract_asm.py --version $(firstword $(MS43_PRESENT)) --images "$(IMAGES)"

# ---- MS43 version targets
define MS43_RULES
.PHONY: ms$(1) ms$(1)-extract ms$(1)-build ms$(1)-check
ms$(1): ms$(1)-build ms$(1)-check

ms$(1)-extract: ms43-extract
	@test -f "$(IMAGES)/MS$(1).bin" || { echo "ms$(1)-extract: missing $(IMAGES)/MS$(1).bin"; exit 2; }

ms$(1)-build: c166cc ms$(1)-extract link/obj/$(1)/image.bin link/obj/$(1)/units.out
	SW_VERSION=$(1) $$(PY) tools/ms43_build.py --version $(1)

ms$(1)-check: c166cc ms$(1)-extract link/obj/$(1)/units.out
	@test -f "$(IMAGES)/MS$(1).bin" || { echo "ms$(1)-check: missing $(IMAGES)/MS$(1).bin"; exit 2; }
	SW_VERSION=$(1) STOCK="$(IMAGES)/MS$(1).bin" $$(PY) tools/harness.py
endef
$(foreach v,$(MS43_VERSIONS),$(eval $(call MS43_RULES,$(v))))

ms43: $(addprefix ms,$(MS43_VERSIONS))
ms43-check: $(addsuffix -check,$(addprefix ms,$(MS43_VERSIONS)))
ms43-ci-stubs:
	$(PY) tools/ms43_ci_stubs.py

check: ms43-check
ci-stubs: ms43-ci-stubs

# ---- per-file compiles
# Each C file is compiled by its own c166cc run into link/obj/<version>/; one more run
# compiles the assembly, and one the assembly stubs. Combine rules join the outputs.
CCFILE := $(PY) tools/ccfile.py
CC_SRC := src/ms43
CC_FILES := $(notdir $(wildcard src/ms43/*.c)) $(addprefix boot/,$(notdir $(wildcard src/ms43/boot/*.c)))
CC_INPUTS := $(shell find $(CC_SRC) -type f \( -name '*.c' -o -name '*.h' -o -name '*.s' -o -name '*.asm' -o -name '*.inc' \) 2>/dev/null)
CC_ASM := $(wildcard src/ms43/asm/*.s src/ms43/boot/asm/*.asm src/ms43/boot/asm/*.inc)
CC_KEY = $(subst /,__,$1)

.PHONY: cc-units cc-image
cc-units: link/obj/$(SW_VERSION)/units.out
cc-image: link/obj/$(SW_VERSION)/image.bin

define CC_VERSION_RULES
link/obj/$(1)/flags: link/boot.ld tools/ccunits.py
	@mkdir -p $$(dir $$@)
	@$$(CCFILE) stamp-flags --out $$@

link/obj/$(1)/binds: $$(CC_INPUTS) src/c166cc/c166cc
	@mkdir -p $$(dir $$@)
	@SW_VERSION=$(1) $$(CCFILE) stamp-binds --src $$(CC_SRC) --out $$@
endef

define CC_FILE_RULES
link/obj/$(1)/d/$(call CC_KEY,$(2)).d: $$(CC_SRC)/$(2)
	@mkdir -p $$(dir $$@)
	@SW_VERSION=$(1) $$(CCFILE) deps --src $$(CC_SRC) --file $(2) --out $$@ --target $$@

link/obj/$(1)/u/$(call CC_KEY,$(2)).out: $$(CC_SRC)/$(2) link/obj/$(1)/d/$(call CC_KEY,$(2)).d link/obj/$(1)/binds link/obj/$(1)/flags src/c166cc/c166cc tools/ccfile.py
	@mkdir -p $$(dir $$@)
	SW_VERSION=$(1) $$(CCFILE) units --src $$(CC_SRC) --file $(2) --out link/obj/$(1)/u/$(call CC_KEY,$(2)) -- --file-flags $$(abspath link/obj/$(1)/flags)

link/obj/$(1)/i/$(call CC_KEY,$(2)).bin: $$(CC_SRC)/$(2) link/obj/$(1)/d/$(call CC_KEY,$(2)).d link/obj/$(1)/binds link/obj/$(1)/flags src/c166cc/c166cc tools/ccfile.py
	@mkdir -p $$(dir $$@)
	SW_VERSION=$(1) $$(CCFILE) image --src $$(CC_SRC) --file $(2) --out link/obj/$(1)/i/$(call CC_KEY,$(2)) -- --file-flags $$(abspath link/obj/$(1)/flags)
endef

define CC_ASM_RULES
link/obj/$(1)/u/asm.out: $$(CC_ASM) link/obj/$(1)/binds link/obj/$(1)/flags src/c166cc/c166cc tools/ccfile.py
	@mkdir -p $$(dir $$@)
	SW_VERSION=$(1) $$(CCFILE) asm-units --src $$(CC_SRC) --out link/obj/$(1)/u/asm -- --file-flags $$(abspath link/obj/$(1)/flags)

link/obj/$(1)/i/asm.bin: $$(CC_ASM) link/obj/$(1)/binds link/obj/$(1)/flags src/c166cc/c166cc tools/ccfile.py
	@mkdir -p $$(dir $$@)
	SW_VERSION=$(1) $$(CCFILE) asm-image --src $$(CC_SRC) --out link/obj/$(1)/i/asm -- --file-flags $$(abspath link/obj/$(1)/flags)

link/obj/$(1)/i/stub.bin: $$(CC_ASM) link/obj/$(1)/binds link/obj/$(1)/flags src/c166cc/c166cc tools/ccfile.py
	@mkdir -p $$(dir $$@)
	SW_VERSION=$(1) $$(CCFILE) stub-image --src $$(CC_SRC) --out link/obj/$(1)/i/stub -- --file-flags $$(abspath link/obj/$(1)/flags)

link/obj/$(1)/units.out: $(foreach f,$(CC_FILES),link/obj/$(1)/u/$(call CC_KEY,$(f)).out) link/obj/$(1)/u/asm.out
	SW_VERSION=$(1) $$(CCFILE) combine-units --src $$(CC_SRC) --dir link/obj/$(1) --out link/obj/$(1)/units

link/obj/$(1)/image.bin: $(foreach f,$(CC_FILES),link/obj/$(1)/i/$(call CC_KEY,$(f)).bin) link/obj/$(1)/i/asm.bin link/obj/$(1)/i/stub.bin
	SW_VERSION=$(1) $$(CCFILE) combine-image --src $$(CC_SRC) --dir link/obj/$(1) --out link/obj/$(1)/image
endef

$(foreach v,$(MS43_VERSIONS),$(eval $(call CC_VERSION_RULES,$(v)))$(foreach f,$(CC_FILES),$(eval $(call CC_FILE_RULES,$(v),$(f))))$(eval $(call CC_ASM_RULES,$(v))))

-include $(wildcard link/obj/*/d/*.d)
