# MS43 430055 code area: link order.  Shared memory map, pins and ROM check fixups: link/ms43.ld;
# statement reference: tools/ms43_ld.py.  Objects are named, never addressed: each one follows the one before it.

include ms43.ld

# ROM check ranges of the program (link/ms43.ld 'fixup'; the boot sector's are in link/boot.ld): start and end of the objects that bound each checked range
symbol __prg0_start start f_10000
symbol __prg0_end end f_3FBAE -1
symbol __prg1_start start f_20000
symbol __prg1_end end f_3FBB4 -1
symbol __prg2_start start f_2BBA2
symbol __prg2_end end f_3FBC2 -1
symbol __prg3_start start f_39F78
symbol __prg3_end end f_3FC48 -1
symbol __prg4_start start pc_50000
symbol __prg4_end end f_5FFEE -1
symbol __prg5_start start f_6781A
symbol __prg5_end end f_6EE00 -1
symbol __mon0_start start pc_50000
symbol __mon0_end end mon_l2_load_limit_step
symbol __mon1_start start pc_6E876
symbol __mon1_end end pc_6E876
symbol romchk_seed_prog start pc_6FFB6
symbol __prog_part_num start pc_6FE80
symbol __prog_hw_ident start pc_6FEAA
symbol __prog_sw_num start pc_6FFCC

# Link order
# ---- boot sector 0x00000-0x0FFFF
include boot.ld

# ---- segment 1
tq_limit.c f_10000
ee_records.c f_10F24 f_114B2 f_114CC f_1158C
util.c f_11614 f_1163A
throttle.c f_1165E f_11674
ee_records.c f_116FE
state_helpers.c f_11714
obd.c f_1171A f_11864
hw_init.c f_11896 f_1195E
obd.c f_11974
hw_init.c f_11992 f_119D6
safety_mon_l2.c f_11A1A
asm/helpers_misc.s f_11F94
util.c f_11FB8
throttle.c f_11FC6 f_11FD6
pedal_diag.c f_1201A f_121FE
state_helpers.c f_1227E f_12286 f_1228E
throttle_pid.c f_1229A
hw_init.c f_1279C f_127D4
sensors.c f_127DA f_129F6
throttle.c f_12A50
pedal_diag.c f_12A84 f_12BC4 f_13162 f_135EC
util.c f_1371A
ee_records.c f_13748 f_137A6
init_copy.c f_13808 f_13834
flag_bits.c f_13860
bit_leaves.c f_13864 f_13868 f_1386E f_13870 f_13872
secondary_air.c f_13876
ds2_diag.c f_1409E
secondary_air.c f_140B4 f_140FE f_14100 f_14102 f_14104 f_14106 f_14108 f_1410A
secondary_air.c f_14144
obd.c f_141CC f_14220 f_142F4 f_14300 f_14324 f_14C06
obd_pid01.c f_14C58
obd.c f_14E7A f_14FC6 f55_14FA4 f_1504A f_1506E f_1508C f_1503C f_150B2
obd.c f_150D8 f_15102 f_15112 f_1512E f_1514E
init_copy.c f_15184
obd_mon_bytes.c f_15194
obd.c f_151AC f_151D8 f_151F0 f_15252
ee_records.c f_1525A f_152E4
fault_memory.c f_1535A
ee_records.c f_15388 f_1542A f_154BA f_156BC f_15714
obd.c f_15758 f_157A6 f_157EC f_15830 f_1585E f_158A8 f_158EC f_1590E
obd.c f_1592C f_15948 f_159D8 f_15CA8 f_15E2C f_15EC0 f_1610E f_1613E
obd_calid.c f_1614C
state_helpers.c f_164B6 f_164C4
fuel.c f_16B3A
util.c f_16B9C
hw_init.c f_16BAA
sensors.c f_16BB8 f_16C0A f_16DC2 f_17012
call_stubs.c f_1709E f_170A0 f_170A2
tabcalc.c f_170A4
fuel.c f_1887A f_188CC
hw_init.c f_188D4
sensors.c f_1891E f_189F4
fuel.c f_18FB4
util.c f_19002 f_1904A
throttle.c f_190C6
util.c f_190E8
throttle.c f_19102
state_helpers.c f_19892
throttle_adapt.c f_19896
state_helpers.c f_19A7A
throttle.c f_19A86 f_1A858
throttle_adapt.c f_1A884
throttle.c f_1A8BA
throttle_adapt.c f_1AF9A
ee_records.c f_1B2F2 f_1B38C
speed_limits.c f_1B3FC
scheduler.c f_1BC50
speed_limits.c f_1BCA8 f_1BD2C
ee_records.c f_1BDBE f_1BE20
speed_limits.c f_1BE7E
idle.c f_1C8B8 f_1C8CE f_1C8E0
throttle.c f_1C8F8 f_1C91E f_1C948 f_1C95E
idle.c f_1C97A f_1C99C f_1C9C8 f_1C9EC f_1CA16 f_1CA8A f_1CAB2 f_1CAEE
idle.c f_1CB0E f_1CB2E f_1D1B0 f_1D254
ac_callbacks.c f_1D296 f_1D2D6 f_1D2D8 f_1D2F8 f_1D30C f_1D33E
opstate.c f_1D342 f_1D872 f_1D8BE
throttle.c f_1D912
flag_bits.c f_1D95C
state_helpers.c f_1D960 f_1D964
ee_records.c f_1D968 f_1DA76
util.c f_1DACE
hw_init.c f_1DB3E
vanos.c f_1DC06
util.c f_1DCC8 f_1DCF2 f_1DD0C f_1DD26
hw_init.c f_1DD58
lambda.c f_1DD90
hw_init.c f_1E15A
util.c f_1E1B8
ds2_diag.c f_1E232
fault_memory.c f_1E27E
lambda.c f_1E3B0
vanos.c f_1E7CC f_1E80C
lambda.c f_1EC24 f_1EEBE
idle.c f_1F038
scheduler.c f_1F076
fuel.c f_1F0AE
sfr_leaves.c f_1F444
purge.c f_1F456
ds2_diag.c f_1F5B4
flag_bits.c f_1F5DA
sensors.c f_1F5DE
purge.c f_1F656 f_1F864
ee_records.c f_215D2 f_220AC f_221EC
call_stubs.c f_2FFEC
ds2_diag.c f_3FA98 f_3FAAC
call_stubs.c f_3FB40
asm/helpers_misc.s f_3FBAE

# ---- segment 2
org 0x20000
hw_init.c f_20000
state_helpers.c f_20008 f_20012 f_2001A
ee_records.c f_20024
ds2_diag.c f_20040
state_helpers.c f_2004A f_20052
dmtl.c f_2005C
purge.c f_20070 f_201AC f_20718 f_20756 f_207FC
util.c f_20944
util_interp.c f_20972
purge.c f_209BC f_209E0
lambda.c f_20AEE f_20B58
purge.c f_20BD8 f_20D96 f_20DD2 f_20F1C
purge_adapt.c f_21264
purge.c f_214E2
sensors.c f_22264
fault_monitor.c f_223E6
hw_init.c f_223F4
fault_monitor.c f_22404 f_224FA f_22522 f_2252E
ee_records.c f_2253C f_2257E f_22646
util.c f_226FE
fault_monitor.c f_22842 f_23CAC
ee_records.c f_23E0C f_23EAC
rom_check.c f_23F00
vanos.c f_23FEA
fault_monitor.c f_24022
flag_bits.c f_240B2
fault_monitor.c f_240B6 f_2428C
sensors.c f_24396
state_helpers.c f_243BC
util.c f_243C6
state_helpers.c f_24436
sensors.c f_2443C
fuel.c f_2449A
util.c f_244C0
ee_records.c f_244C8 f_24550 f_245A8 f_245EC
throttle.c f_246D4
call_stubs.c f_2474A
fault_monitor.c f_24758 f_24912
scheduler.c f_1FA1E f_1FA50
hw_init.c f_1FA82 f_1FAAE f_1FB3E
ds2_diag.c f_1FB76
hw_init.c f_1FCAE
util.c f_1FCE8
ds2_diag.c f_1FD16
fault_memory.c f_1FE9A
ds2_diag.c f_249A8 f_24A22 f_24B6C f_24BB2 f_24BE4
ee_records.c f_24C16 f_24C86
util.c f_24CDA
ds2_diag.c f_24D02 f_24D20 f_251D0 f_2586A f_25904 f_25B48 f_25B76 f_25B84
ds2_diag.c f_25BA0 f_25BCA f_25C1E f_26A38 f_26B64 f_27006 f_27F06 f_28618
hw_init.c f_29022
ds2_diag.c f_290A4 f_29278 f_292E4
sensors.c f_29320
ds2_diag.c f_1FF96 f_1FFA6 f_1FFB6 f_1FFC2 f_1FFD2 f_1FFE2
hw_init.c f_1FFF0
opstate.c f_293DC
sensors.c f_2976C
opstate.c f_297F6
sensors.c f_562D6
hw_init.c f_5631C
ignition.c f_5640E
state_helpers.c f_57E78 f_57EB2
ee_records.c f_57EB8 f_57FB8
opstate.c f_29A00
hw_init.c f_29B6A
fuel.c f_2A1F2
opstate.c f_2A3EC
ee_records.c f_2B112 f_2B15E
scheduler.c f_580AC f_580BE f_580DE
sys_init.c f_582DE
fuel.c f_5844A
scheduler.c f_584D8
vanos.c f_58504
scheduler.c f_58740 f_58A18 f_58A56
throttle.c f_58B00 f_58B0A f_58B10
asm/helpers_misc.s f_58B1A
call_stubs.c f_58B4E
util.c f_58B50
scheduler.c f_58BBE
speed_limits.c f_58BE2
eeprom_rec0.c f_58FB2 f_58FE0
hw_init.c f_5900E
ee_records.c f_590F2 f_59156
speed_limits.c f_59192
fault_monitor.c f_2B19A
fault_report.c f_2B27C
fault_monitor.c f_2B46E
fault_memory.c f_2B584
fault_report.c f_2B666
fault_monitor.c f_2B85E
util_interp.c f_2B954
call_stubs.c f_2B972
ee_records.c f_2B974 f_2BA94
fault_monitor.c f_2BB68
sys_init.c f_30000 f_30030
eeprom.c f_30418
speed_limits.c f_3051E
idle.c f_30560 f_30FC8 f_313E8
throttle.c f_31558
idle.c f_3163E
scheduler.c f_3179C
idle.c f_317D8
call_stubs.c f_31916
state_helpers.c f_31924
ee_records.c f_31928 f_319C6
state_helpers.c f_31A30
idle_adapt.c f_31A38
idle.c f_31B54
asm/helpers_misc.s f_31BFA
call_stubs.c f_31C10
idle.c f_31C12
init_copy.c f_31C42
idle.c f_31C52 f_31C6E
state_helpers.c f_31C7E
purge_adapt.c f_2FFEE
util.c f_3FB5C
asm/rtlib_3FBB4.s f_3FBB4

# ---- segment 3
org 0x30000
asm/helpers_misc.s f_2BBA2
ignition.c f_2BBB4
fault_monitor.c f_2BC4A
util.c f_2BE88 f_2BE92 f_2C27C
ignition.c f_2C2E0 f_2D4A6
ee_records.c f_2D556 f_2D5D6
flag_bits.c f_2D638
ignition.c f_2D63C f_2D7A8 f_2D7BA
ignition_aux.c f_2D922
ee_records.c f_2DA30 f_2DB62
ignition.c f_2DB9E
immobilizer.c f_2DD6C f_2E2DE
asm/immo_code.s f_2E326
immobilizer.c f_2E358 f_2E418 f_2E76C f_2EAD8
opstate.c f_2EB2E
immobilizer.c f_2ECA0 f_2EF40 f_2F328
immobilizer_ee.c f_2F628 f_2F77E
ee_records.c f_2F8FC f_2F976
fuel.c f_2F9F8
ee_records.c f_2FAEA
fuel.c f_2FB22
immobilizer.c f_2FCE4
idle.c f_31C86
idle_adapt_limit.c f_32056
idle.c f_320EA f_32114 f_32230 f_32848
flag_bits.c f_32884
state_helpers.c f_32888
idle.c f_3288E
bit_leaves.c f_328BA
idle.c f_328BE
ee_records.c f_32A94 f_32B08
idle.c f_32B4A
ee_records.c f_32B98 f_32BE8
idle.c f_32C36
vanos_main.c f_32C92
vanos.c f_348AC
ee_records.c f_3496E f_34AE8
flag_bits.c f_34BA2 f_34BA6
vanos_main.c f_34BAA f_34C10
fault_monitor.c f_34C74 f_34C80
camctl.c f_34C8C
ignition.c f_35B78 f_35C84
fault_monitor.c f_369DA
ee_records.c f_36D00 f_36DCC
lambda.c f_36E88 f_3794C
util.c f_37A4E
lambda.c f_37B40
state_helpers.c f_37FAC f_37FB2 f_37FB8 f_37FC2 f_37FCE f_37FD0 f_37FD2 f_37FD4
state_helpers.c f_37FD6 f_37FCC
lambda.c f_37FD8
ds2_diag.c f_38A9E
throttle.c f_38B26 f_38BA6 f_38F34
flag_bits.c f_395A0
lambda.c f_395A4
util.c f_5937A
lambda.c f_59422 f_59630 f_59842 f_59E68 f_5A376
fuel.c f_5A486
state_helpers.c f_5A844 f_5A84A
fuel.c f_5A84E
util.c f_5A95C
fuel.c f_5A982
fuel_adapt.c f_5AA9E f_5AAEC
lambda_limits.c f_5ABE8
fuel_adapt.c f_5AC1A
state_helpers.c f_5AC70
scheduler.c f_5AC74
fault_memory.c f_5AD4E
cond_clear.c f_5AD7A f_5AD8E
util.c f_5ADA2
flag_bits.c f_5ADE6
sensors.c f_5ADEA f_5AECA f_5AF3C
ee_records.c f_5B310 f_5B472 f_5B4F8
ee_records_dly_ad.c f_5B62E
ee_records.c f_5B79C f_5B7E8
sensors.c f_5B858
hw_init.c f_5BA3A
lambda.c f_5BAAC
vanos.c f_5BCCC
lambda.c f_5BD0C f_5BE12 f_5BE52 f_5BFEA f_5C182
fuel.c f_5C258
util.c f_5C32C f_5C38A f_5C3D8
fuel.c f_5C448
lambda.c f_5C4E4 f_5C7A4 f_5C9F0
lambda_limits.c f_5CA2E
lambda.c f_5CD9E
asm/helpers_misc.s f_5D050
lambda_limits.c f_5D086
speed_limits.c f_5D106
fault_monitor.c f_2FDB4
scheduler.c f_2FE9E
sensors.c f_3DD88
opstate.c f_2FED6
ret_const.c f_3F550 f_3F55A f_3F55E f_3F562
util.c f_3F566 f_3F5B4 f_3F5C6
ee_records.c f_3F5F0 f_3F664
util.c f_3FAD8 f_3FB14
call_stubs.c f_3FB3C f_3FB3E
asm/rtlib_3FBB4.s f_3FBC2

# ---- segment 4
org 0x40000
speed_limits.c f_39F78
opstate.c f_3A296
ee_records.c f_3A4C0 f_3A57C
lambda_limits.c f_3A61A
lambda.c f_3AEC6
hw_init.c f_3AF14
state_helpers.c f_3AF60 f_3AF6A f_3AF74
bit_leaves.c f_3AF7E
hw_init.c f_3AF88 f_3AFA6 f_3AFD0
lambda.c f_3B020 f_3B0EC f_3B1D0
hw_init.c f_3B2DA f_3B318 f_3B356 f_3B38E f_3B3C6
sensors.c f_3B4B2 f_3B518
load_model.c f_3B5DA
opstate.c f_3BD0C f_3BD32
sensors_map.c f_3BD70
fault_monitor.c f_3BDB2
state_helpers.c f_3BED4
ee_records.c f_3BEDE f_3BF2E
fault_monitor.c f_3BF6A
util.c f_3C454 f_3C456 f_3C458 f_3C45A f_3C45C f_3C45E f_3C460 f_3C466
util.c f_3C46C f_3C47E
fault_memory.c f_3C490 f_3C4C2
util.c f_3C538
throttle.c f_3C552 f_3C584 f_3C5BA f_3D328
opstate.c f_3D3AA
state_helpers.c f_3D6AC
util.c f_3D6B0
eeprom.c f_3D6B2 f_3D6EC f_3D7B0 f_3D88E f_3D8E6 f_3D918 f_3DB28 f_3DBFA
ee_records.c f_3DC2C f_3DC92
fuel.c f_3DCE4
eeprom.c f_3DD3C
ee_records.c f_40000 f_40078
fault_memory.c f_400D0 f_40412
ds2_session_ctl.c f_407AA
fault_memory.c f_40C1A f_40DAC f_40E7A f_40F64 f_41010 f_411CA f_4120A
fault_monitor.c f_412AC f_41ABE
hw_init.c f_41C80
fault_report.c f_41D76
fault_memory.c f_41E28 f_41E32
fault_entry_flags.c f_41F08 f_4209A f_422AE
fault_memory.c f_423B8
ds2_diag.c f_423EC
util.c f_424B8 n_424EC n_4250C n_425D2
fault_memory.c n_425EC
secondary_air.c f_3DEB6 f_3E2BA f_3E464 f_3EB94 f_3EC2E
secondary_air_curve.c f_3EC4C
secondary_air.c f_3EC70 f_3ED54
state_helpers.c f_3EDA2
secondary_air.c f_3EDAC f_3EDB0 f_3EDCC f_3EE10 f_3EE3C
ee_records.c f_3EE68 f_3EF00
secondary_air.c f_3EF56
init_copy.c f_3EF80
secondary_air.c f_3EF8C f_3EFD4
util.c f_3EFEC
scheduler.c f_3F044
trace_ring.c f_3F290
scheduler.c f_3F2C0 f_3F43E
call_stubs.c f_3F53E
sensors.c f_4276A f_4278A f_42B2C f_43180 f_4327A f_432DA
flag_bits.c f_433D4
scheduler.c f_433D8
flag_bits.c f_43D56
ee_records.c f_43D5A f_43DB2 f_43DF6 f_43EF8
sensors.c f_43FA0
util.c f_43FFA
fuel.c f_4403C
hw_init.c f_441B4
fuel.c f_441EC
lambda.c f_44BA6
fuel.c f_45108
leaf_sets.c f_453E8
fuel.c f_453F0
util.c f_45434 f_45470
fuel.c f_45474
vanos.c f_45B38
flag_bits.c f_45C36
util.c f_45C3A
can.c f_45C80
ccp.c f_45D28
scheduler.c f_46BEC
can.c f_46C5A f_46D08 f_46D24
can_msg_service.c f_46D38
can.c f_46D88
ccp_helpers.c f_46DAC f_46DE8 f_46E16
crc16_ccitt.c f_46E98
ccp_helpers.c f_46EC8 f_46EE0
asm/helpers_misc.s f_46F36
vanos.c f_5D75E f_5D776
state_helpers.c f_5D81E
flag_bits.c f_5D828
ignition.c f_5D82C
vanos.c f_5D8B0 f_5D8D4
flag_bits.c f_5D976
ignition.c f_5D97A f_5D9D4
util.c f_5D9FA f_5DA0C
state_helpers.c f_5DA30 f_5DA38
flag_bits.c f_5DA40
ignition.c f_5DA44 f_5DA6A f_5DBFC f_5DD0E
dmtl.c f_46F40
util.c f_48CBE
ee_records.c f_48CEA f_48F84
dmtl.c f_492FC f_493A8
ds2_diag.c f_49482 f_4948C
util.c f_494AA
dmtl.c f_494B6 f_494EE f_49578
sys_init.c f_495DC f_49646 f_49678
call_stubs.c f_49698 f_496A2
sys_init.c f_496AC f_49700 f_49752 f_49770 f_497D2 f_49816 f_498A6 f_4994C
sys_init.c f_499D8
cmp_bit.c f_49A20 f_49A40 f_49A5C
hw_init.c f_49A78
util.c f_49A9A f_49AA2
pedal_diag.c f_49AB0
fuel.c f_49BEE
asm/crc_49CF8.s f_49CF8
flash_table.c f_49D1A f_4A258
flash.c f_4A314 f_4A344
util.c f_4A3A8
flash.c f_4A3C2
util.c f_4A3DA
flash.c f_4A3F4
flash_table.c f_4A778
flash.c f_4A86C
asm/rtlib_3FBB4.s f_3FC48

# ---- segment 5
org 0x50000
tables_c.c .. pc_50000
asm/mathlib_50002.s f_50002 f_50060 f_500B6 f_50114 f_50168 f_5022A f_50262 f_5029A
asm/mathlib_50002.s f_50358 f_5039A f_503D2 f_503EE f_5042E f_5043A f_50454 f_50462
asm/mathlib_50002.s f_5049A f_505B2 f_506D6 f_50760 f_50888 f_509A6 f_50AC8 f_50B4A
asm/mathlib_50002.s f_50C72 f_50D96 f_50E22 f_50EAC f_50FD4 f_5100A f_51044 f_5107C
asm/mathlib_50002.s f_510EC f_5110C f_5111E f_5112E f_5114A f_5115E f_51174 f_51184
asm/mathlib_50002.s f_51192 f_511A6 f_511B6 f_511EE f_51218 f_51250 f_5127A f_51308
asm/mathlib_50002.s f_5135C f_51380 f_513A6 f_513EC f_51434 f_51452 f_51480 f_514A8
call_stubs.c f_51514
asm/mathlib_50002.s f_51516
call_stubs.c f_51570
asm/mathlib_50002.s f_51572 f_51584 f_51598 f_515AE f_515C2 f_515D6
util.c f_515F0
asm/mathlib_50002.s f_51604 f_51628 f_5164C f_5169A f_516B4 f_516E8 f_51700 f_51716
asm/mathlib_50002.s f_5174A f_51782 f_51798 f_517EA f_51800 f_51822 f_51838 f_51840
asm/mathlib_50002.s f_51850 f_51884 f_5189A f_518BA f_518F6 f_51900 f_5191A f_51930
asm/mathlib_50002.s f_5194C f_51962 f_5197A f_519AE f_519E2 f_51A16 f_51A28 f_51A3E
asm/mathlib_50002.s f_51A64 f_51AA6 f_51AC2 f_51AE8 f_51AFE f_51B12 f_51B1C f_51B42
asm/mathlib_50002.s f_51B50 f_51B66 f_51B8E f_51BAA f_51BC4 f_51BD0 f_51BDA f_51BEC
asm/mathlib_50002.s f_51BFE f_51C0A f_51C26 f_51C42 f_51C4C
throttle.c f_51C5C f_51CA2
scheduler.c f_51CD0 f_51CDE f_51D68 f_51DA6 f_51EA2 f_51EB0 f_51F1A f_51F4C
scheduler.c f_5206E
throttle.c f_52088
scheduler.c f_5227E f_52284 f_522B6
ignition.c f_5237E
safety_mon_l2.c f_523AE
scheduler.c f_5250A f_52518
speed_limits.c f_525BE f_52684
scheduler.c f_52CC4
speed_limits.c f_52D08
scheduler.c f_52E0E
throttle.c f_52E70
scheduler.c f_53234 f_5326E
safety_mon_l2.c f_5353A
scheduler.c f_53554
safety_mon_l2.c f_535D8
fuel.c f_539F0
safety_mon_l2.c f_53A3A
tables_c.c .. pc_53BF8
seg5.ds .. fill_53BB4
sensors.c amb_press_sensor_update f_53F14
fault_memory.c f_53F84 f_54146
sensors.c f_54240
call_stubs.c f_54276 f_54278
util.c f_5427A
ds2_diag.c f_542EC f_5437C f_543CC
can_rx_service.c f_543F4
can.c f_5599C f_55E74
ee_records.c f_55E96 f_55F58 f_55FF0
speed_limits.c f_560A0 f_560BC
hw_init.c f_5610E
init_copy.c f_5613A
util.c f_5622C
state_helpers.c f_56262 f_56272
util.c f_56276
state_helpers.c f_562D0
speed_limits.c f_5D12C
state_helpers.c f_5D668
speed_limits.c f_5D66C
asm/helpers_misc.s f_5D73E
sfr_leaves.c f_5E240 f_5E266
sensors.c f_5E272
hw_init.c f_5E444 f_5E45A
sensors.c f_5E516
hw_init.c f_5E538 f_5E646 f_5E68A
sys_init.c f_5E772
hw_init.c f_5E796 f_5E812
can.c f_5E836
sensors.c f_5E9C0
hw_init.c f_5EB76 f_5EC08 f_5ECB8 f_5EE54 f_5EED2 f_5EFF0 f_5F08A
asm/helpers_misc.s f_5F09A
hw_init.c f_5F0C8 f_5F264 f_5F2E2 f_5F2FA f_5F306 f_5F3BC f_5F3D2 f_5F3E8
hw_init.c f_5F4BE f_5F4CC f_5F4F2
sfr_leaves.c f_5F56C
hw_init.c f_5F58C
eeprom.c f_5F616 f_5F63A f_5F660 f_5F67A f_5F694 f_5F6B8 f_5F6D2
sfr_leaves.c f_5F6EC f_5F70A f_5F71E f_5F738
hw_init.c f_5F746 f_5F75A
asm/captime_5F764.s f_5F764 f_5F790
sfr_leaves.c f_5F7BC f_5F7E2
scheduler.c f_60000 f_60030 f_60060
main_loop.c f_60090
call_stubs.c f_609BC
scheduler.c f_609BE
hw_init.c f_5F7F6 f_5F8AA
asm/pwm_update.s f_5F928
sfr_leaves.c f_5F934
hw_init.c f_5F946 f_5F952 f_5F9BE f_5F9F4 f_5FA0C f_5FA34
safety_monitor.c f_609D2
ds2_diag.c f_61156
hw_init.c f_61192
safety_monitor.c f_611F4
sfr_leaves.c f_61212
safety_monitor.c f_6121E
cond_clear.c f_61250
safety_monitor.c f_61264
fuel.c f_5FA60 f_5FB80
rom_check.c f_5FD7C
asm/pswmix_6128A.s f_6128A
asm/pswflg_61412.s f_61412
asm/pswsum_61502.s f_61502
asm/pswchk_616B6.s f_616B6
immobilizer.c f_5FDA8 f_5FDD0
scheduler.c f_6184E
hw_init.c f_5FDDE f_5FDEA
util.c f_5FDF6
hw_init.c f_5FE0A
util.c f_5FE18 f_5FE2C
call_stubs.c f_61B6E
can_msg_service.c f_61B7C
can.c f_61B86
can_msg_service.c f_61C5E
can.c f_61EAC f_61ECA f_62020
can_objects.c f_62034
can_msg_service.c f_62064
can.c f_6210C f_6212A f_62162 f_621CA f_6226A
can_objects.c f_622E0
util.c f_624BE
can.c f_6250C
util.c f_62526
ds2_diag.c f_62532
hw_init.c f_6255A
ds2_diag.c f_6258C f_628E6
can.c f_62962
can_msg_service.c f_62AAA f_62AD6
ds2_session_ctl.c f_62AFA
ds2_diag.c f_62B2A
ds2_session_tx.c f_62B42 f_62B62
ds2_diag.c f_62B90 f_62BAC f_62BC8 f_62BCE f_62C36
can_msg_service.c f_62C42
can_objects.c f_62C5C
can.c f_62E10 f_62E50
can_msg_service.c f_62EBA
flash.c f_62ECC f_62ED6
asm/flcopy_62FAE.s f_62FAE
flash.c f_63050 f_63104 f_63234
rom_check.c f_63354
asm/helpers_misc.s f_63642
sys_init.c f_6366A
hw_init.c f_6386E f_6387A f_638FC
asm/isr_bank_F698.s f_63918 f_5FE42
asm/isr_bank_F7D8.s f_63D68 f_63D70 f_64E90 f_5FEDA
asm/isr_bank_F620.s f_64FD8
asm/isr_bank_F7D8.s f_5FF92 f_5FFB6
asm/isr_bank_F69E.s f_65062 f_6509E f_6541E
asm/isr_bank_F7F0.s f_654F4 f_6557E
asm/isr_bank_F6A8.s f_656D2
asm/isr_bank_F91A.s f_65744
asm/isr_bank_F922.s f_65804 f_65A98 f_65D2C f_65FBC f_66250 f_664E4 f_6677A f_66C08
asm/isr_bank_F922.s f_5FFCC
asm/isr_bank_F93A.s f_6AECE f_6AF6E f_6B050
asm/isr_bank_F7FA.s f_6B52C
tick_isr.c f_5FFE2 f_5FFE8
asm/isr_bank_F964.s f_6B9F0
asm/isr_bank_F968.s f_6BA34
hw_init.c f_6BB16 f_6BB2A
asm/isr_bank_F96E.s f_6BB46
asm/isr_bank_F974.s f_6BB92
port_isr.c f_5FFEE

# ---- segment 6
org 0x60000
asm/isr_bank_F922.s f_6781A
asm/isr_bank_F93A.s f_683C6 f_68AEC f_69218 f_69946 f_6A06C f_6A79C
asm/isr_bank_F952.s f_6B076 f_6B2FA f_6B470
hw_init.c f_6B526
asm/isr_bank_F960.s f_6B58C
asm/isr_bank_F974.s f_6BBE0
asm/isr_bank_F978.s f_6BC2E
asm/isr_bank_FADA.s f_6BD3A
asm/isr_bank_FAE0.s f_6BD82 f_6BE82
seg6.ds .. fill_6436A
align 0x4000
tables_c.c .. pc_6C000
jumptables iso9141_tx_fsm
tables_c.c .. pc_6C16A
jumptables sa_diag_flow_fsm
tables_c.c .. pc_6C198
jumptables obd_service_dispatch
tables_c.c .. pc_6C206
tables_c.c .. pc_6C212
tables_c.c .. pc_6C21B
jumptables obd_m06_tid02_reply obd_m06_tid05_reply obd_mode9_calid_reply
tables_c.c .. pc_6C2B2
jumptables tps_dual_ch_filter tps_ad_main
tables_c.c .. pc_6C448
jumptables opstate_overrun_fuel_adapt
jumptables ee_load_cat_variant
tables_c.c .. pc_6C48C
jumptables can_rx_service_poll
jumptables lam_cat_monitor_fsm
tables_c.c .. pc_6C598
jumptables fmon_load_cond_fsm_diag ds2_read_adaptations ds2_write_adaptations ds2_read_values temp_adc_sample opstate_fan_or_aux_req
tables_c.c .. pc_6C66C
tables_c.c .. pc_6C678
tables_c.c .. pc_6C684
tables_c.c .. pc_6C690
tables_c.c .. pc_6C69C
tables_c.c .. pc_6C6A8
tables_c.c .. pc_6C6B2
jumptables knk_diag_window_update
tables_c.c .. pc_6C6CC
jumptables vlim_gear_ratio_calc
tables_c.c .. pc_6C700
jumptables fmon_misfire_cyl_check
tables_c.c .. pc_6C8BC
tables_c.c .. pc_6C8C8
jumptables isa_load_and_pvs_calc
tables_c.c .. pc_6C96A
tables_c.c .. pc_6CA66
jumptables camctl_position_ctrl
tables_c.c .. pc_6CA72
tables_c.c .. pc_6CA78
tables_c.c .. pc_6CA9C
tables_c.c .. pc_6CAA8
tables_c.c .. pc_6CAB4
tables_c.c .. pc_6CAB6
tables_c.c .. pc_6CACC
tables_c.c .. pc_6CACE
tables_c.c .. pc_6CAE4
jumptables vls_eol_rich_lean_test_step sens_o2_heater_diag
jumptables n_max_limit
tables_c.c .. pc_6CC14
jumptables lsh_heater_bank_fsm
tables_c.c .. pc_6CC60
jumptables load_model_airmass_calc
tables_c.c .. pc_6CCF4
jumptables lam_postcat_trim_update
jumptables opstate_full_load_and_ac_step
tables_c.c .. pc_6CEB0
jumptables map_sched_rr
tables_c.c .. pc_6CEEC
tables_c.c .. pc_6D064
jumptables lam_bank_ramp_update
jumptables vlim_wheel_speed_calc
tables_c.c .. pc_6D08E
tables_c.c .. pc_6D0A2
tables_c.c .. pc_6D124
tables_c.c .. pc_6D3FE
tables_c.c .. pc_6D6EB
tables_c.c .. pc_6D6F4
tables_c.c .. pc_6DE7A
crc16_ccitt.c .. pc_6DEFE
tables_c.c .. pc_6E0FE
tables_c.c .. pc_6E128
tables_c.c .. pc_6E15E
jumptables ccp_cmd_dispatch
tables_c.c .. pc_6E1AC
jumptables dmtl_main can_cyl_data_select sens_cyl_byte_copy_dispatch
jumptables hw_cc6_11_set_high hw_cc6_11_set_low hw_ign_capcom_ch_arm hw_ign_capcom_ch_off
tables_c.c .. pc_6E27A
tables_c.c .. pc_6E286
tables_c.c .. pc_6E28E
tables_c.c .. pc_6E2DA
tables_c.c .. pc_6E372
tables_c.c .. pc_6E3BE
tables_c.c .. pc_6E4BE
tables_c.c .. pc_6E4D2
jumptables sched_task_supply_mon
tables_c.c .. pc_6E4FE
tables_c.c .. pc_6E500
tables_c.c .. pc_6E556
tables_c.c .. pc_6E55C
tables_c.c .. pc_6E56E
tables_c.c .. pc_6E58E
tables_c.c .. pc_6E596
tables_c.c .. pc_6E5A0
tables_c.c .. pc_6E5D0
tables_c.c .. pc_6E5DC
tables_c.c .. pc_6E664
tables_c.c .. pc_6E669
tables_c.c .. pc_6E67A
jumptables f_65804 f_65A98 f_65D2C f_65FBC f_66250 f_664E4 f_66C08
jumptables f_683C6 f_68AEC f_69218 f_69946 f_6A06C f_6A79C f_6AECE
tables_c.c .. pc_6E80A
jumptables f_6AF6E f_6B076 f_6B2FA f_6B470 f_6B58C
tables_c.c .. pc_6E870
tables_c.c .. pc_6E876
tables_c.c .. pc_6E878
tables_c.c .. pc_6E87A
seg6.ds .. fill_6E8BE
tables_c.c .. pc_6ED00
seg6.ds .. fill_6ED4A
tables_c.c .. pc_6ED56
seg6.ds .. fill_6ED62
asm/vectors_6EE00.s f_6EE00
seg6.ds .. .trailer
tables_c.c .. pc_6FDDE
seg6.ds .. fill_6FE14
tables_c.c .. pc_6FEAA
seg6.ds .. fill_6FEB4
tables_c.c .. pc_6FFF0
seg6.ds .. fill_6FFF4
