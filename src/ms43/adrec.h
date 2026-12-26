/* adrec.h - EEPROM record of the adaptation values (written by ee_store_rec_adapt, read back by ee_load_coding_block).
 * The record is built in the EEPROM buffer i_F9C0.  430056 and 430037 keep the four words w41B0E..w41B14
 * after the byte block instead of before it, so the byte offsets differ from 430069.
 */
#ifndef ADREC_H
#define ADREC_H

#if SW_VERSION == 430069
#include "ver/430069/layout.h"
#elif SW_VERSION == 430066
#include "ver/430066/layout.h"
#elif SW_VERSION == 430064
#include "ver/430064/layout.h"
#elif SW_VERSION == 430056
#include "ver/430056/layout.h"
#elif SW_VERSION == 430055
#include "ver/430055/layout.h"
#elif SW_VERSION == 430070
#include "ver/430070/layout.h"
#elif SW_VERSION == 430037
#include "ver/430037/layout.h"
#else
#error "Unsupported SW_VERSION"
#endif

struct adapt_rec {
    uint16 w41B32;              /* stored as v_40702 - v_41B34 */
    uint16 w41B5E;
    uint16 flags1;              /* one bit per status flag, see ee_store_rec_adapt */
    uint16 flags2;
    uint16 w41AF4, w41AF6, w41AF8, w41AFA;
    uint16 w41B04, w41B06, w41B08;
#if SW_GEN >= 430066
    uint16 w41B0E, w41B10, w41B12, w41B14;
#endif
    uint8 b404A8, b404A9, b404AA, b404BA, b404B9;
    uint8 b404A2, b404A4, b404A3;
    uint8 b404A5, b40178, b404B2, b404B3, b404B4;
    uint8 pad;
#if SW_GEN < 430066
    uint16 w41B0E, w41B10, w41B12, w41B14;
    uint16 pad2;
#endif
    uint16 chk;                 /* crc16_far over the bytes before it */
};


#endif
