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
	rm -rf link/out link/cache link/snap link/snap430037 link/snap430055 link/snap430056 link/snap430064 link/snap430066 link/snap430070 link/snap*.tmp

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

ms$(1)-build: c166cc ms$(1)-extract
	SW_VERSION=$(1) $$(PY) tools/ms43_build.py --version $(1)

ms$(1)-check: c166cc ms$(1)-extract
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
