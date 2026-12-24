/* loader.h - shared declarations for RAM diagnostic loader routines (boot/loader_*.c, boot/boot_tables.c). */
#ifndef BOOT_LOADER_H
#define BOOT_LOADER_H

extern volatile uint16 CAPREL_FE4A;
extern volatile uint16 CCM6_FF26;
extern volatile bit P3_FFC4_8;
extern volatile bit PSW_FF10_1;
extern volatile uint16 SSCRB_F0B2;
extern volatile uint16 T5_FE46;
extern volatile uint16 T6_FE48;
extern uint8 ldr_status; /* 430069: 0xF702; loader reply status (name inferred) */
extern void ldr_can_loopback_test(void);
extern void ldr_can_msg_ram_test(void);
extern void ldr_capcom_pulse_meas(void);
extern void ldr_mem_crc16_calc(void);
extern void ldr_part_number_read(void);
extern void ldr_pin_list_read(void);
extern void ldr_pin_pulse_drive(void);
extern void ldr_port_bytes_read(void);
extern void ldr_ram_and_ssc_test(void);
extern void ldr_ssc_cc13_framed_toggle(void);
extern void ldr_ssc_full_mem_test(void);
extern void ldr_ssc_wire_exchange(void);

#endif
