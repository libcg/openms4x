# MS43 symbol names

The MS43 sources in `src/ms43/` use 430069 addresses as the common reference across firmware versions.

## Reading the names

* A named declaration keeps its canonical address comment. A bit alias keeps
  the underlying `b_WORD_bit` declaration so the compiler can remap the pair.
  Native 430056 names carry a `_v56` suffix. Alternate typed accesses in
  `views.h` keep distinct storage symbols, including byte and signed views.
* C names use lowercase. Prefixes and type suffixes distinguish
  collisions. `__` separates a calibration name from its axes. Axis pointers
  address the count field, one element before the first axis value.
  Far addresses use the page times 0x4000 plus the offset.
* A bank member has one name for both banks. Its offset follows the active
  structure. Cylinder arrays marked `by_firing_order` use firing order
  1, 5, 3, 6, 2, 4.
* Function names describe their implementation. Address-based calls were
  resolved against
  definition comments and assembly labels. Prototypes with conflicting
  views remain separate. The last section of `views.h` contains names
  inferred from use in the code.

## Points where the names or addresses disagree

| 430069 identity | Interpretation |
| --- | --- |
| `0x408F6` and `0x40878` | `n_sp_is_base` is the coolant lookup. `n_sp_is` is the selected idle target after the setpoint logic. |
| `0x40856` | `isapwm_i_is` is inferred from initialization, the two I maps, integrator limits and the P + I + D sum. |
| `0x40C72` and `0x40C84` | `lam_1` is the bank 1 short-term correction. `ti_lam_1` is the combined injection factor. Bank 2 follows the same convention. |
| `0x4047F` and `0x401BA` | Both map to 056 address `0x40463`. The former is vehicle speed. The latter holds calculated load for OBD PID 04 in 066/069. Earlier builds obtain PID 04 from `eng_load`. |
| `0x40C76`, `0x40D32`, `0x40D68`, `0x40D70` | The direct address map disagrees with the 056 bank layout. Both copies support member offsets resolving to `0x40C44`, `0x40CFA`, `0x40D30`, `0x40D38` respectively. No address maps were changed. |
| `0x40888` | The idle controller calculates a signed duty correction. Some C code accesses its raw word as unsigned. Keep both views and interpret the signed value for physical scaling. |

Four bits have ambiguous meanings. They retain their address names.

| Canonical bit | Possible names |
| --- | --- |
| `FD86.9` | `LV_ERR_MU_MON2`, `LV_ERR_TMP_MU_MON2` |
| `FDA8.2` | `LV_LDC_N_DLY`, `N_DYN_DLY` |
| `FDA8.9` | `LV_LDC_MAF_DLY`, `MAF_DYN_DLY` |
| `FDAA.13` | `LV_SAP_ACT_SAV_DIAG`, `LV_SAV_DIAG_THD` |

Other cautions include existing inferred aliases. For example, `FD26.9`
is called `flt_vanos_any` in the source and maps to `LV_ISA_LIH_ACT`.
The DMTL macros `LAM_HOLD_OFF` and `LAM_HOLD_ON` select the opposite
`c_t_dly_fuc_can_on` and `c_t_dly_fuc_can_off` suffixes. These may name
different sides of a transition. The choices and behavior are preserved.

See also [MS43 architecture](architecture.md#3-naming-conventions) and [MS43 firmware](ms43.md).
