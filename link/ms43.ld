# MS43 code area: what 430069 and 430037 share.  link/ms<version>.ld includes this file and gives the link order.
# Statement reference: tools/ms43_ld.py.  Addresses of objects are never listed; they follow from the order and the
# sizes of the compiled and assembled objects.

memory flash 0x00000 0x70000    # program flash; the calibration sector starts at 0x70000 (DPP0 page 0x1C)
fill 0xFF                       # erased flash
segment 0x10000                 # code addresses are segment:offset (calls seg:off, 16-bit jmpa/calla targets)

pin .vectors start              # reset, trap and interrupt vectors: the C167 fetches the reset vector at 0x00000
pin .trailer end                # ident block, ROM check tables and the 90 48 24 42 marker end at the top of the code area; flash tools and the ident readers address 0x6FFB2-0x6FFF3 directly

# ROM checks, recomputed over the linked image (the range symbols are in each version's script)
fixup boot_crc crc16arc store=romchk_boot seed=romchk_seed_boot ranges=__boot_start:__boot_end
fixup prog_crc crc16arc store=romchk_prog seed=romchk_seed_prog ranges=__prg0_start:__prg0_end,__prg1_start:__prg1_end,__prg2_start:__prg2_end,__prg3_start:__prg3_end,__prg4_start:__prg4_end,__prg5_start:__prg5_end
fixup mon_sum wsum32 store=.trailer seed=0xA5A5A5A5 ranges=__mon0_start:__mon0_end,__mon1_start:__mon1_end ends=excl
