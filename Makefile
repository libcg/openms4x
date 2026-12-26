# MS43 matching decompilation (MS430069, MS430066, MS430064, MS430056, MS430055, MS430070, and MS430037).
#
#   make                       extract local stock tables & asm (if needed), compile src/ms43 and write
#                              images/ms43_<ver>_{code,zerocal}.bin. Verified against link/hashes.json.
#   make extract               extract local stock tables, ident strings & C166 assembly from roms/MS43<ver>.bin
#                              into gitignored src/ms43/generated/, src/ms43/asm/, and src/ms43/boot/asm/
#   make link                  relocatable link of the code area + published-hash check + relocatability tests
#   make link-test             verification, relocatability and link-script tests; a link error is a FAIL line, exit 1
#   make test                  synthetic calibration tests (tools/test_cal.py); no donor collection
#   make harness               per-function sha256 vs link/hashes.json
#   make harness STOCK=1       also byte-compare against the local roms/ dump (optional)
#   make merge DONOR=x.bin     images/ms43_<ver>_merged.bin = zerocal + calibration of DONOR
#   make SW_VERSION=430037 ... same sources, the other program (#if SW_VERSION guards)
#   make carve                 regenerate the local src/ms43/data/**/seg*.ds from the local stock images (roms/) and link/carve
#   make carve-check           regenerate into a temp dir, diff against the local data sources, link both versions from the copy
#   make clean                 remove built images, link outputs, and the c166cc binaries
#   make distclean             also remove locally extracted generated/, asm/, boot/asm/, and data/
SW_VERSION ?= 430069
PY         ?= python3
IMG        := images/ms43_$(SW_VERSION)
export SW_VERSION

.PHONY: all build c166cc extract merge test harness clean distclean link link-test carve carve-check
all: build

extract:
	$(PY) tools/ms43_extract_tables.py --version $(SW_VERSION)
	$(PY) tools/ms43_extract_asm.py --version $(SW_VERSION)

build: c166cc extract
	$(PY) tools/ms43_build.py --version $(SW_VERSION)

# Always recurse: src/c166cc/Makefile rebuilds the compiler only when its sources changed.
c166cc:
	$(MAKE) -C src/c166cc

merge: build
	@test -n "$(DONOR)" || (echo "usage: make merge DONOR=file.bin [MERGE_FLAGS=--fix-checksums]"; exit 2)
	$(PY) tools/ms43_merge_cal.py --base $(IMG)_zerocal.bin --donor "$(DONOR)" -o $(IMG)_merged.bin $(MERGE_FLAGS)

test: c166cc extract
	$(PY) tools/test_cal.py

harness: c166cc extract
	$(PY) tools/harness.py

clean:
	$(MAKE) -C src/c166cc clean
	rm -f images/ms43_*.bin
	rm -rf link/out link/cache link/snap link/snap430037 link/snap430055 link/snap430056 link/snap430064 link/snap430066 link/snap430070 link/snap*.tmp

distclean: clean
	rm -rf src/ms43/generated src/ms43/asm src/ms43/boot/asm src/ms43/data

# ---- link of the code area from the linker script link/ms<version>.ld (+ link/ms43.ld): see link/README.md
#   make link         link the code area from source, verify published hashes, relocatability tests
#   make link-test    verification, relocatability and link-script tests
link: c166cc extract
	$(PY) tools/ms43_link.py all

link-test: c166cc extract
	$(PY) tools/test_link.py

# Local data sources from the stock images + the tracked layout lists link/carve (no stock bytes in the tree).
carve:
	$(PY) tools/ms43_carve.py gen

carve-check: c166cc extract
	$(PY) tools/ms43_carve.py check --link
