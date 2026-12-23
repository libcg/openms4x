extern unsigned int v_40C1E;
extern const unsigned char c_6CA72[6];
extern const unsigned int c_6CA84[6];
unsigned char f_2FFEE(void);
void f_10000(unsigned i) { v_40C1E |= c_6CA84[i]; v_40C1E |= c_6CA72[i]; }
void f_10100(unsigned i) { v_40C1E |= c_6CA72[i]; }
void f_10200(unsigned i) { f_2FFEE(); v_40C1E |= c_6CA72[i]; }
