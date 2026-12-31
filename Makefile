# MS43 matching decompilation.
#
# Version targets are lowercase, e.g. make ms430037.
# The uppercase spelling, e.g. make MS430037, is accepted too.
#   make ms430037              build MS43 430037 and byte-check it against roms/MS430037.bin
#   make ms430037-extract      extract local MS43 files for 430037
#   make ms430037-build        build MS43 430037 without the byte check
#   make ms430037-check        byte-check MS43 430037 against its stock dump
#   make ms43                  run every MS43 version, sequentially, oldest first
#   make ms43-extract, ms43-check, ms43-ci-stubs
#
#   make                       build the default MS43 version, 430069
#   make extract               extract local files for SW_VERSION (default 430069)
#   make check                 byte-check every MS43 version against its stock dump
#   make ci-stubs              ROM-free MS43 stubs, for checkouts without roms/
#   make clean                 remove build outputs and the c166cc binaries
#   make distclean             also remove locally extracted files
# Pass IMAGES=/path/to/dir to read stock dumps from another directory (default: roms/).
#
# MS43-only targets, kept for compatibility:
#   make build                 build images/ms43_<SW_VERSION>_{code,zerocal}.bin
#   make harness               per-function sha256 vs link/hashes.json; STOCK=1 also compares the stock dump
#   make link, link-test       relocatable link and its tests
#   make carve, carve-check    local src/ms43/data/ for the relocatable link
#   make merge DONOR=x.bin     merge a calibration into the MS43 build
#   make test                  synthetic calibration tests
# The same MS43-only targets are also named ms43-build, ms43-harness, ms43-link,
# ms43-link-test, ms43-carve, ms43-carve-check, ms43-merge, and ms43-test.
SW_VERSION ?= 430069
PY         ?= python3
IMG        := images/ms43_$(SW_VERSION)
IMAGES     ?= roms
export SW_VERSION

MS43_VERSIONS := 430037 430055 430056 430064 430066 430069 430070

.PHONY: all build c166cc extract merge test harness clean distclean link link-test carve carve-check
.PHONY: check ci-stubs ms43 ms43-extract ms43-check ms43-ci-stubs
.PHONY: ms43-build ms43-harness ms43-link ms43-link-test ms43-carve ms43-carve-check ms43-merge ms43-test
.PHONY: ms43-extract-sw

all: build

# Historical MS43 extraction for SW_VERSION, used by the compatibility targets.
ms43-extract-sw:
	$(PY) tools/ms43_extract_tables.py --version $(SW_VERSION) --images "$(IMAGES)"
	$(PY) tools/ms43_extract_asm.py --version $(SW_VERSION) --images "$(IMAGES)"

build: c166cc ms43-extract-sw
	$(PY) tools/ms43_build.py --version $(SW_VERSION)

# Always recurse: src/c166cc/Makefile rebuilds the compiler only when its sources changed.
c166cc:
	$(MAKE) -C src/c166cc

merge: build
	@test -n "$(DONOR)" || (echo "usage: make merge DONOR=file.bin [MERGE_FLAGS=--fix-checksums]"; exit 2)
	$(PY) tools/ms43_merge_cal.py --base $(IMG)_zerocal.bin --donor "$(DONOR)" -o $(IMG)_merged.bin $(MERGE_FLAGS)

test: c166cc ms43-extract-sw
	$(PY) tools/test_cal.py

harness: c166cc ms43-extract-sw
	$(PY) tools/harness.py

clean:
	$(MAKE) -C src/c166cc clean
	rm -f images/ms43_*.bin
	rm -rf link/out link/cache link/snap link/snap430037 link/snap430055 link/snap430056 link/snap430064 link/snap430066 link/snap430070 link/snap*.tmp

distclean: clean
	rm -rf src/ms43/generated src/ms43/asm src/ms43/boot/asm src/ms43/data

# ---- link of the code area from the linker script link/ms<version>.ld (+ link/ms43.ld): see link/README.md
link: c166cc ms43-extract-sw
	$(PY) tools/ms43_link.py all

link-test: c166cc ms43-extract-sw
	$(PY) tools/test_link.py

# Local data sources from the stock images + the tracked layout lists link/carve (no stock bytes in the tree).
carve:
	$(PY) tools/ms43_carve.py gen

carve-check: c166cc ms43-extract-sw
	$(PY) tools/ms43_carve.py check --link

ms43-build: build
ms43-harness: harness
ms43-link: link
ms43-link-test: link-test
ms43-carve: carve
ms43-carve-check: carve-check
ms43-merge: merge
ms43-test: test

# ---- MS43 version targets
define MS43_RULES
.PHONY: ms$(1) ms$(1)-extract ms$(1)-build ms$(1)-check MS$(1) MS$(1)-extract MS$(1)-build MS$(1)-check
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

MS$(1): ms$(1)
MS$(1)-extract: ms$(1)-extract
MS$(1)-build: ms$(1)-build
MS$(1)-check: ms$(1)-check
endef
$(foreach v,$(MS43_VERSIONS),$(eval $(call MS43_RULES,$(v))))

# Family runs prepare the shared local files once, then build the versions in parallel.
# Each version writes only its own images, link/snap*, link/cache and link/out paths.
JOBS ?= $(shell nproc 2>/dev/null || echo 4)

ms43: c166cc
	@$(MAKE) --no-print-directory ms43-prepare
	+$(MAKE) --no-print-directory -j$(JOBS) MS43_SERIAL_STEPS=1 CC_FILE_JOBS=1 $(addprefix ms,$(MS43_VERSIONS))

ms43-extract:
	@set -e; for v in $(MS43_VERSIONS); do $(MAKE) --no-print-directory ms$$v-extract; done

ms43-check: c166cc
	@$(MAKE) --no-print-directory ms43-prepare
	+$(MAKE) --no-print-directory -j$(JOBS) CC_FILE_JOBS=1 $(addsuffix -check,$(addprefix ms,$(MS43_VERSIONS)))

ms43-ci-stubs:
	$(PY) tools/ms43_ci_stubs.py

extract: ms43-extract-sw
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
