/* adrec.h - EEPROM record of the adaptation values (written by ee_store_rec_adapt, read back by ee_load_coding_block).
 * The record is built in the EEPROM buffer i_F9C0.  430037 keeps the four words w41B0E..w41B14
 * after the byte block instead of before it, so the byte offsets differ between versions.
 */
#ifndef ADREC_H
#define ADREC_H

struct adapt_rec {
    uint16 w41B32;              /* stored as v_40702 - v_41B34 */
    uint16 w41B5E;
    uint16 flags1;              /* one bit per status flag, see ee_store_rec_adapt */
    uint16 flags2;
    uint16 w41AF4, w41AF6, w41AF8, w41AFA;
    uint16 w41B04, w41B06, w41B08;
#if SW_VERSION == 430069
    uint16 w41B0E, w41B10, w41B12, w41B14;
#endif
    uint8 b404A8, b404A9, b404AA, b404BA, b404B9;
    uint8 b404A2, b404A4, b404A3;
    uint8 b404A5, b40178, b404B2, b404B3, b404B4;
    uint8 pad;
#if SW_VERSION == 430037
    uint16 w41B0E, w41B10, w41B12, w41B14;
    uint16 pad2;
#endif
    uint16 chk;                 /* crc16_far over the bytes before it */
};

#define ADREC_CHK_LEN   VSEL(0x002C, 0x002E)    /* bytes covered by chk = offset of chk */
#define ADREC_LEN       VSEL(0x002E, 0x0030)    /* bytes written to EEPROM */
#define ADREC_EE_ADDR   VSEL(0x0382, 0x035C)    /* EEPROM address of the record */

#endif
