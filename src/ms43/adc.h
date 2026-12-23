/* adc.h - the ADC result words x_E51E..adc_v_fuc, one per converted channel.  A result word holds the 10-bit
 * conversion value in bits 0..9 (the upper bits carry the channel tag of the converter's result register). */
#ifndef ADC_H
#define ADC_H
#define ADC_VALUE_MASK  0x03FF
#define ADC_VALUE(w)    ((w) & ADC_VALUE_MASK)          /* 10-bit conversion value */
#define ADC_BYTE(w)     (ADC_VALUE(w) >> 2)             /* its 8 most significant bits */
#endif
