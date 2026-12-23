/* PTRADDSUB: *((p + i) - c) computes p + i via g_addr_operand (index first, then base copy + add),
 * then subtracts c in place (069 fmon_list_remove 0x2BB7A, 0x2BB96; 037 0x2EED4, 0x2EEF0). */
typedef unsigned char uint8;
void f_2BB68(uint8 *list, uint8 n, uint8 k)
{
	for (k = k + 1; k < n; k = k + 1)
		*((list + k) - 1) = *(list + k);
	*((list + n) - 1) = 0;
}
