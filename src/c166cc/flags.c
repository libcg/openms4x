#include "c166cc.h"
#include "flags.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
Flags F;
static int env_on(const char *n, int def) {
    const char *v = getenv(n);
    if (!v) return def;
    if (v[0] == '1' && v[1] == 0) return 1;
    if (v[0] == '0' && v[1] == 0) return 0;
    fprintf(stderr, "c166cc: invalid boolean switch %s=%s (expected 0 or 1)\n", n, v);
    exit(2);
}
static int env_int(const char *n, int def) {
    const char *v = getenv(n);
    return v ? atoi(v) : def;
}
static void flags_apply_global(void);
char *flags_address_map;

void flags_load(void) {
    F.RVLEFT = env_on("RVLEFT", 1);
    F.INCPTR = env_on("INCPTR", 1);
    F.ARGLD = env_on("ARGLD", 1);
    F.GPINC = env_on("GPINC", 1);
    F.PROMO_USES = env_on("PROMO_USES", 1);
    F.CPDISP = env_on("CPDISP", 1);
    F.KEEPDESC = env_on("KEEPDESC", 1);
    F.CMPRMEM = env_on("CMPRMEM", 1);
    F.XRNP = env_on("XRNP", 1);
    F.ARGLD2 = env_on("ARGLD2", 1);
    F.KNOTHR = env_on("KNOTHR", 1);
    F.R12B_W = env_on("R12B_W", 1);
    F.R12B = env_on("R12B", 1);
    F.XRNPW = env_on("XRNPW", 0);
    F.MDST = env_on("MDST", 1);
    F.IDXFOLD = env_on("IDXFOLD", 1);
    F.DIVFIRST = env_on("DIVFIRST", 1);
    F.MDDESC = env_on("MDDESC", 1);
    F.CALLST = env_on("CALLST", 1);
    F.BYTEPAR = env_on("BYTEPAR", 1);
    F.ARGWID = env_on("ARGWID", 1);
    F.IDXBMEM = env_on("C166CC_IDXBMEM", 1);
    F.ARGWNEST = env_on("C166CC_ARGWNEST", 1);
    F.CHAINK = env_on("C166CC_CHAINK", 1);
    F.JSTRE = env_on("C166CC_JSTRE", 1);
    F.TERNARG0 = env_on("C166CC_TERNARG0", 1);
    F.TNESTW = env_on("C166CC_TNESTW", 1);
    F.TCMPAV = env_on("C166CC_TCMPAV", 1);
    F.STCMPB = env_on("C166CC_STCMPB", 1);
    F.HOMEOVF = env_on("HOMEOVF", 1);
    F.INDCOPY = env_on("INDCOPY", 1);
    F.FHOLDPTR = env_on("FHOLDPTR", 1);
    F.FRREGV = env_on("FRREGV", 1);
    F.FRZST = env_on("FRZST", 1);
    F.FRPROT = env_on("FRPROT", 1);
    F.FRCPD = env_on("FRCPD", 1);
    F.FRNARROW = env_on("FRNARROW", 1);
    F.FOLDBZ = env_on("FOLDBZ", 1);
    F.FOLDLDP = env_on("FOLDLDP", 1);
    F.PIDXSCALE = env_on("PIDXSCALE", 1);
    F.ARRFIRST = env_on("ARRFIRST", 1);
    F.MDLWORD = env_on("MDLWORD", 1);
    F.FSHOLD = env_on("FSHOLD", 1);
    F.R13M = env_on("R13M", 1);
    F.BYTE8 = env_on("BYTE8", 1);
    F.WIDRV = env_on("WIDRV", 1);
    F.EMPTYTHEN = env_on("EMPTYTHEN", 1);
    F.CASTARR = env_on("CASTARR", 1);
    F.BITTHR = env_on("BITTHR", 0);
    F.KEEPCONST = env_on("KEEPCONST", 1);
    F.KEEPCONST2 = env_on("KEEPCONST2", 0);
    F.MOVEDST = env_on("MOVEDST", 1);
    F.CONDROM = env_on("CONDROM", 1);
    F.INLCOND = env_on("INLCOND", 1);
    F.ASGCOND = env_on("ASGCOND", 1);
    F.HOMEB = env_on("HOMEB", 1);
    F.HIBYTEPRE = env_on("HIBYTEPRE", 1);
    F.PVSCALE = env_on("PVSCALE", 1);
    F.ARRFR = env_on("ARRFR", 1);
    F.BYTEWANT = env_on("BYTEWANT", 1);
    F.RSTRUCT = env_on("RSTRUCT", 1);
    F.WFALL = env_on("WFALL", 1);
    F.RETJ = env_on("RETJ", 1);
    F.IRNP = env_on("IRNP", 0);
    F.ASGEXPR = env_on("ASGEXPR", 1);
    F.CALLSAVE = env_on("CALLSAVE", 1);
    F.NEGWANT = env_on("NEGWANT", 1);
    F.CHAINRV = env_on("CHAINRV", 1);
    F.PTRDIFF = env_on("PTRDIFF", 1);
    F.CMPZPROT = env_on("CMPZPROT", 1);
    F.LASTPAR = env_on("LASTPAR", 1);
    F.GPDIRECT = env_on("GPDIRECT", 1);
    F.GPEXPR = env_on("GPEXPR", 1);
    F.INCMEMEL = env_on("INCMEMEL", 1);
    F.ALUIND = env_on("ALUIND", 1);
    F.STRUCTCPY = env_on("STRUCTCPY", 1);
    F.EXTRDROP = env_on("EXTRDROP", 1);
    F.EXTRDROPB = env_on("C166CC_EXTRDROPB", 1);
    F.IDXCOPY = env_on("C166CC_IDXCOPY", 1);
    F.BYTEZEXT = env_on("C166CC_BYTEZEXT", 1);
    F.CALLSTKEEP = env_on("C166CC_CALLSTKEEP", 1);
    F.LSXSCR = env_on("C166CC_LSXSCR", 1);
    F.WIDARG8 = env_on("C166CC_WIDARG8", 1);
    F.KCMPALL = env_on("C166CC_KCMPALL", 1);
    F.RELOADPREF = env_on("C166CC_RELOADPREF", 1);
    F.IFRELOAD = env_on("C166CC_IFRELOAD", 1);
    F.KCMPANY = env_on("C166CC_KCMPANY", 1);
    F.BCMPIRAM = env_on("C166CC_BCMPIRAM", 1);
    F.BITWB = env_on("C166CC_BITWB", 1);
    F.RVSTORE = env_on("C166CC_RVSTORE", 1);
    F.WIDPROT = env_on("C166CC_WIDPROT", 1);
    F.CMPROMXB = env_on("C166CC_CMPROMXB", 1);
    F.PDCMPPRE = env_on("C166CC_PDCMPPRE", 1);
    F.MEMMMSI = env_on("C166CC_MEMMMSI", 1);
    F.HUGEFPC = env_on("C166CC_HUGEFPC", 1);
    F.FAREXTP = env_on("C166CC_FAREXTP", 1);
    F.PRIORREG = env_on("C166CC_PRIORREG", 1);
    F.NOEPI = env_on("C166CC_NOEPI", 1);
    F.LBRCLR = env_on("C166CC_LBRCLR", 1);
    F.NOVOLB = env_on("C166CC_NOVOLB", 1);
    F.CMPWREG = env_on("C166CC_CMPWREG", 1);
    F.STKARG = env_on("C166CC_STKARG", 1);
    F.LSHR1 = env_on("C166CC_LSHR1", 1);
    F.SWDEFJMP = env_on("C166CC_SWDEFJMP", 1);
    F.INLANDTOP = env_on("C166CC_INLANDTOP", 1);
    F.SWSORT = env_on("C166CC_SWSORT", 1);
    F.LSHRPTR = env_on("C166CC_LSHRPTR", 1);
    F.LZERO = env_on("C166CC_LZERO", 1);
    F.ZXCALL = env_on("C166CC_ZXCALL", 1);
    F.MDHPROT = env_on("C166CC_MDHPROT", 1);
    F.SOFCOPY = env_on("SOFCOPY", 1);
    F.LCMPRV = env_on("LCMPRV", 1);
    F.LWCAT = env_on("LWCAT", 1);
    F.NEXTFIT = env_on("NEXTFIT", 1);
    F.BYTERFIRST = env_on("BYTERFIRST", 1);
    F.PREDECV = env_on("PREDECV", 1);
    F.MISDISP = env_on("MISDISP", 1);
    F.MEM0 = env_on("MEM0", 1);
    F.LHALF = env_on("LHALF", 1);
    F.BYTE8R = env_on("BYTE8R", 1);
    F.BASEFIRST = env_on("BASEFIRST", 1);
    F.FARK = env_on("FARK", 1);
    F.IDXCB = env_on("IDXCB", 0);
    F.LTRUNC = env_on("LTRUNC", 1);
    F.SWSRC = env_on("SWSRC", 1);
    F.POSTINCV = env_on("POSTINCV", 1);
    F.HIBOP = env_on("HIBOP", 1);
    F.BITCALL = env_on("BITCALL", 1);
    F.ZOBIDX = env_on("ZOBIDX", 1);
    F.NMIRAM = env_on("NMIRAM", 1);
    F.WBPRE = env_on("WBPRE", 1);
    F.CHOLDPTR = env_on("CHOLDPTR", 1);
    F.FRPW = env_on("FRPW", 1);
    F.CMPZW = env_on("CMPZW", 1);
    F.IND2IND = env_on("IND2IND", 1);
    F.CONSTB = env_on("CONSTB", 1);
    F.BITKNOWN = env_on("BITKNOWN", 1);
    F.ORPROP = env_on("ORPROP", 1);
    F.MEM0B = env_on("MEM0B", 1);
    F.KCBIT = env_on("KCBIT", 1);
    F.KBFIRST = env_on("KBFIRST", 1);
    F.ARRFOLD = env_on("ARRFOLD", 1);
    F.ADDRFOLD = env_on("C166CC_ADDRFOLD", 1);
    F.ADDRPV = env_on("C166CC_ADDRPV", 1);
    F.IDXDISPW = env_on("C166CC_IDXDISPW", 1);
    F.RHSCALL = env_on("C166CC_RHSCALL", 1);
    F.SYMADDRK = env_on("C166CC_SYMADDRK", 1);
    F.CDFIXSC = env_on("C166CC_CDFIXSC", 1);
    F.PARCOPYNP = env_on("C166CC_PARCOPYNP", 1);
    F.LSHLN = env_on("C166CC_LSHLN", 1);
    F.LTRCMP = env_on("C166CC_LTRCMP", 1);
    F.LDESTIND = env_on("C166CC_LDESTIND", 1);
    F.LREGK = env_on("C166CC_LREGK", 1);
    F.NCALLV = env_on("C166CC_NCALLV", 1);
    F.SFRADDRK = env_on("C166CC_SFRADDRK", 1);
    F.LHUGEV = env_on("C166CC_LHUGEV", 1);
    F.LSTREGV = env_on("C166CC_LSTREGV", 1);
    F.LDESTRK = env_on("C166CC_LDESTRK", 1);
    F.LPAIRSELF = env_on("C166CC_LPAIRSELF", 1);
    F.LPTRCPY = env_on("C166CC_LPTRCPY", 1);
    F.LPTRINC = env_on("C166CC_LPTRINC", 1);
    F.ELEM0IMM = env_on("C166CC_ELEM0IMM", 1);
    F.IDXDISPRV = env_on("C166CC_IDXDISPRV", 1);
    F.HUGEPINCR = env_on("C166CC_HUGEPINCR", 1);
    F.HUGEPADD = env_on("C166CC_HUGEPADD", 1);
    F.MEM0A = env_on("MEM0A", 1);
    F.BFLDADJ = env_on("BFLDADJ", 0);
    F.ANDLD = env_on("ANDLD", 1);
    F.IDXDISP = env_on("IDXDISP", 1);
    F.KBYTER = env_on("KBYTER", 1);
    F.CALLRF = env_on("C166CC_CALLRF", 1);
    F.HEXU = env_on("C166CC_HEXU", 1);
    F.CALLWID = env_on("C166CC_CALLWID", 1);
    F.LOGRLD = env_on("C166CC_LOGRLD", 0);
    F.BYTEOF = env_on("C166CC_BYTEOF", 1);
    F.BITOP = env_on("C166CC_BITOP", 1);
    F.BITVC = env_on("C166CC_BITVC", 1);
    F.CALLRV = env_on("C166CC_CALLRV", 1);
    F.CMPRANGE = env_on("C166CC_CMPRANGE", 1);
    F.RETZO = env_on("C166CC_RETZO", 1);
    F.ALIASST = env_on("C166CC_ALIASST", 1);
    F.PTRLD = env_on("C166CC_PTRLD", 1);
    F.ZOB = env_on("C166CC_ZOB", 1);
    F.CPZO = env_on("C166CC_CPZO", 1);
    F.BITOPEQ = env_on("C166CC_BITOPEQ", 1);
    F.SCAST = env_on("C166CC_SCAST", 1);
    F.CALLST2 = env_on("C166CC_CALLST2", 1);
    F.ASGMEM = env_on("C166CC_ASGMEM", 1);
    F.ALIASLD = env_on("C166CC_ALIASLD", 1);
    F.BITOPN = env_on("C166CC_BITOPN", 1);
    F.NOTINL = env_on("C166CC_NOTINL", 1);
    F.BITOPR = env_on("C166CC_BITOPR", 1);
    F.ZBIT = env_on("C166CC_ZBIT", 1);
    F.BITW = env_on("C166CC_BITW", 1);
    F.BSHR = env_on("C166CC_BSHR", 1);
    F.R8NARROW = env_on("C166CC_R8NARROW", 1);
    F.BCALLV = env_on("C166CC_BCALLV", 1);
    F.TERNRV = env_on("C166CC_TERNRV", 1);
    F.INLCOND2 = env_on("C166CC_INLCOND2", 1);
    F.SWSHR = env_on("C166CC_SWSHR", 1);
    F.SWSHRGRP = env_on("C166CC_SWSHRGRP", 1);
    F.CRVB = env_on("C166CC_CRVB", 1);
    F.PDNARROW = env_on("C166CC_PDNARROW", 1);
    F.DPPLONG = env_on("C166CC_DPPLONG", 1);
    F.BITOPCMP = env_on("C166CC_BITOPCMP", 1);
    F.ALIASB = env_on("C166CC_ALIASB", 1);
    F.BITB = env_on("C166CC_BITB", 1);
    F.CMPFL = env_on("C166CC_CMPFL", 1);
    F.PREINCST = env_on("C166CC_PREINCST", 1);
    F.CASTDISP = env_on("C166CC_CASTDISP", 1);
    F.ROMKEEP = env_on("C166CC_ROMKEEP", 1);
    F.ARRCONST = env_on("C166CC_ARRCONST", 1);
    F.ASGIDX = env_on("C166CC_ASGIDX", 1);
    F.BITKILL = env_on("C166CC_BITKILL", 1);
    F.FIXST = env_on("C166CC_FIXST", 1);
    F.POSTG = env_on("C166CC_POSTG", 1);
    F.STFL = env_on("C166CC_STFL", 1);
    F.FRMEM = env_on("C166CC_FRMEM", 1);
    F.FRZMEM = env_on("C166CC_FRZMEM", 1);
    F.LZHICALL = env_on("C166CC_LZHICALL", 1);
    F.BFPTR = env_on("C166CC_BFPTR", 1);
    F.BTERN = env_on("C166CC_BTERN", 1);
    F.LCMPRVK = env_on("C166CC_LCMPRVK", 1);
    F.TERNLNZ = env_on("C166CC_TERNLNZ", 1);
    F.RFKEEP = env_on("C166CC_RFKEEP", 1);
    F.MULWANT = env_on("C166CC_MULWANT", 1);
    F.MULARG = env_on("C166CC_MULARG", 1);
    F.CASTCMP = env_on("C166CC_CASTCMP", 1);
    F.POSTINCST = env_on("C166CC_POSTINCST", 1);
    F.CMPZONCE = env_on("C166CC_CMPZONCE", 1);
    F.DPPNOP = env_on("C166CC_DPPNOP", 1);
    F.NOPLONG = env_on("C166CC_NOPLONG", 1);
    F.PRECMPDLO = env_on("C166CC_PRECMPDLO", 1);
    F.CPTRONE = env_on("C166CC_CPTRONE", 1);
    F.STPROT = env_on("C166CC_STPROT", 1);
    F.MEMSETI = env_on("C166CC_MEMSETI", 1);
    F.PCMPR2 = env_on("C166CC_PCMPR2", 1);
    F.MEMBIDX = env_on("C166CC_MEMBIDX", 1);
    F.CPLRF = env_on("C166CC_CPLRF", 1);
    F.NOLASTPAR2 = env_on("C166CC_NOLASTPAR2", 1);
    F.PMOVFL = env_on("C166CC_PMOVFL", 1);
    F.PINCARG = env_on("C166CC_PINCARG", 1);
    F.DPINCUSE = env_on("C166CC_DPINCUSE", 1);
    F.TERNCALLRV = env_on("C166CC_TERNCALLRV", 1);
    F.MOVIFL = env_on("C166CC_MOVIFL", 1);
    F.NCALLA = env_on("C166CC_NCALLA", 1);
    F.VOLSTNP = env_on("C166CC_VOLSTNP", 1);
    F.BSTEND = env_on("C166CC_BSTEND", 1);
    F.WIPST4 = env_on("C166CC_WIPST4", 1);
    F.KCMPLDI = env_on("C166CC_KCMPLDI", 1);
    F.LMDSVW = env_on("C166CC_LMDSVW", 1);
    F.LHIMARK = env_on("C166CC_LHIMARK", 1);
    F.ELEMADDRP = env_on("C166CC_ELEMADDRP", 1);
    F.PVSCALEC = env_on("C166CC_PVSCALEC", 1);
    F.RHSPRE = env_on("C166CC_RHSPRE", 1);
    F.VOLPTRQ = env_on("C166CC_VOLPTRQ", 1);
    F.VOLONE = env_on("C166CC_VOLONE", 1);
    F.PREDECZ = env_on("C166CC_PREDECZ", 1);
    F.SHRBARGN = env_on("C166CC_SHRBARGN", 1);
    F.STPROTCALL = env_on("C166CC_STPROTCALL", 1);
    F.CRVBJ = env_on("C166CC_CRVBJ", 1);
    F.LINCM = env_on("C166CC_LINCM", 1);
    F.HUGEMEM = env_on("C166CC_HUGEMEM", 1);
    F.NOPKILL = env_on("C166CC_NOPKILL", 1);
    F.LSTPROT = env_on("C166CC_LSTPROT", 1);
    F.HUGEPCPY = env_on("C166CC_HUGEPCPY", 1);
    F.NEARPINCM = env_on("C166CC_NEARPINCM", 1);
    F.SOFMEM = env_on("C166CC_SOFMEM", 1);
    F.FRAMEMEM = env_on("C166CC_FRAMEMEM", 1);
    F.MKHPLO = env_on("C166CC_MKHPLO", 1);
    F.ADRPARAM = env_on("C166CC_ADRPARAM", 1);
    F.SOFCOPYRV = env_on("C166CC_SOFCOPYRV", 1);
    F.PROMOWF = env_on("C166CC_PROMOWF", 1);
    F.EXTSMERGE = env_on("C166CC_EXTSMERGE", 1);
    F.HUGERFDD = env_on("C166CC_HUGERFDD", 1);
    F.LCALLST = env_on("C166CC_LCALLST", 1);
    F.PTRKEEP = env_on("C166CC_PTRKEEP", 1);
    F.CONTSTMT = env_on("C166CC_CONTSTMT", 1);
    F.EXTRBITJ = env_on("C166CC_EXTRBITJ", 1);
    F.ASGMOVFL = env_on("C166CC_ASGMOVFL", 1);
    F.FOREVER = env_on("C166CC_FOREVER", 1);
    F.ANDACC = env_on("C166CC_ANDACC", 1);
    F.FARK2RV = env_on("C166CC_FARK2RV", 1);
    F.CDSIZE = env_on("C166CC_CDSIZE", 1);
    F.FLNEAR = env_on("C166CC_FLNEAR", 1);
    F.HUGEKRF = env_on("C166CC_HUGEKRF", 1);
    F.LCMPCALLRF = env_on("C166CC_LCMPCALLRF", 1);
    F.HUGEPINCW = env_on("C166CC_HUGEPINCW", 1);
    F.POSTINCPR = env_on("C166CC_POSTINCPR", 1);
    F.HUGEADR = env_on("C166CC_HUGEADR", 1);
    F.LASGV = env_on("C166CC_LASGV", 1);
    F.XRNPC = env_on("C166CC_XRNPC", 1);
    F.HUGEDISP = env_on("C166CC_HUGEDISP", 1);
    F.ZOWONLY = env_on("C166CC_ZOWONLY", 1);
    F.HOMENH = env_on("C166CC_HOMENH", 1);
    F.WIDFR = env_on("C166CC_WIDFR", 1);
    F.HOMEPW = env_on("C166CC_HOMEPW", 1);
    F.PDSUBM = env_on("C166CC_PDSUBM", 1);
    F.ZOSAVED = env_on("C166CC_ZOSAVED", 1);
    F.LEAFL = env_on("C166CC_LEAFL", 1);
    F.XRNPD = env_on("C166CC_XRNPD", 1);
    F.XRNPSHR = env_on("C166CC_XRNPSHR", 1);
    F.PTRINC = env_on("C166CC_PTRINC", 1);
    F.OPSELF = env_on("C166CC_OPSELF", 1);
    F.SFRZ = env_on("C166CC_SFRZ", 1);
    F.SFRMV = env_on("C166CC_SFRMV", 1);
    F.NEARFAR = env_on("C166CC_NEARFAR", 1);
    F.BITDISC = env_on("C166CC_BITDISC", 1);
    F.POFRV = env_on("C166CC_POFRV", 1);
    F.INTPTR = env_on("C166CC_INTPTR", 1);
    F.FARIDX = env_on("C166CC_FARIDX", 1);
    F.ORLD = env_on("C166CC_ORLD", 1);
    F.PRECMPD = env_on("C166CC_PRECMPD", 1);
    F.ISRFRAME = env_on("C166CC_ISRFRAME", 1);
    F.NCALLI = env_on("C166CC_NCALLI", 1);
    F.CALLRB = env_on("C166CC_CALLRB", 1);
    F.FNDIST = env_on("C166CC_FNDIST", 1);
    F.FARCIDX = env_on("C166CC_FARCIDX", 1);
    F.ELEMADDR = env_on("C166CC_ELEMADDR", 1);
    F.ELEMADDRW = env_on("C166CC_ELEMADDRW", 1);
    F.NCALLT4 = env_on("C166CC_NCALLT4", 1);
    F.LBINOPR = env_on("C166CC_LBINOPR", 1);
    F.HUGERFDDB = env_on("C166CC_HUGERFDDB", 1);
    F.POSTCMPEQ = env_on("C166CC_POSTCMPEQ", 1);
    F.MKHPKST = env_on("C166CC_MKHPKST", 1);
    F.LDESTCALL = env_on("C166CC_LDESTCALL", 1);
    F.CMPZMEMB = env_on("C166CC_CMPZMEMB", 1);
    F.SRSTLONG = env_on("C166CC_SRSTLONG", 1);
    F.HUGELD = env_on("C166CC_HUGELD", 1);
    F.ANDBYTE = env_on("C166CC_ANDBYTE", 1);
    F.LCMPCLOB = env_on("C166CC_LCMPCLOB", 1);
    F.NEARADR = env_on("C166CC_NEARADR", 1);
    F.VOLREAD = env_on("C166CC_VOLREAD", 1);
    F.FARALU = env_on("C166CC_FARALU", 1);
    F.FARCMPB = env_on("C166CC_FARCMPB", 1);
    F.DIVFIRSTB = env_on("C166CC_DIVFIRSTB", 1);
    F.LHOMEREG = env_on("C166CC_LHOMEREG", 1);
    F.LCMPRF = env_on("C166CC_LCMPRF", 1);
    F.INLCALL = env_on("C166CC_INLCALL", 1);
    F.PMRF = env_on("C166CC_PMRF", 1);
    F.INCCMPR = env_on("C166CC_INCCMPR", 1);
    F.LPROMO = env_on("C166CC_LPROMO", 1);
    F.LHOMEFB = env_on("C166CC_LHOMEFB", 1);
    F.LREGSH = env_on("C166CC_LREGSH", 1);
    F.LCMPZSK = env_on("C166CC_LCMPZSK", 1);
    F.BASGV = env_on("C166CC_BASGV", 1);
    F.CMPVAL = env_on("C166CC_CMPVAL", 1);
    F.HOMEB8 = env_on("C166CC_HOMEB8", 1);
    F.BCALLRF = env_on("C166CC_BCALLRF", 1);
    F.LDECM = env_on("C166CC_LDECM", 1);
    F.HUGEPINC = env_on("C166CC_HUGEPINC", 1);
    F.LANDLO = env_on("C166CC_LANDLO", 1);
    F.LMEMOP = env_on("C166CC_LMEMOP", 1);
    F.CACHEPREF = env_on("C166CC_CACHEPREF", 1);
    F.HADRDEST = env_on("C166CC_HADRDEST", 1);
    F.HADRK = env_on("C166CC_HADRK", 1);
    F.RAMCALL = env_on("C166CC_RAMCALL", 1);
    F.RTHELPER = env_on("C166CC_RTHELPER", 1);
    F.LSWITCH = env_on("C166CC_LSWITCH", 1);
    F.BLKEXTERN = env_on("C166CC_BLKEXTERN", 1);
    F.LZTRUE = env_on("C166CC_LZTRUE", 1);
    F.REDECLCHK = env_on("C166CC_REDECLCHK", 1);
    F.HUGELDC = env_on("C166CC_HUGELDC", 1);
    F.FNADDR = env_on("C166CC_FNADDR", 1);
    F.LEQLO = env_on("C166CC_LEQLO", 1);
    F.LDESTREG = env_on("C166CC_LDESTREG", 1);
    F.LCMPNE = env_on("C166CC_LCMPNE", 1);
    F.FARK2N = env_on("C166CC_FARK2N", 1);
    F.FARIDXV = env_on("C166CC_FARIDXV", 1);
    F.HUGEMIDX = env_on("C166CC_HUGEMIDX", 1);
    F.LCMPKC = env_on("C166CC_LCMPKC", 1);
    F.RELAXNEAR = env_on("C166CC_RELAXNEAR", 1);
    F.LSTDIRECT = env_on("C166CC_LSTDIRECT", 1);
    F.FARELEM = env_on("C166CC_FARELEM", 1);
    F.LWIDKEEP = env_on("C166CC_LWIDKEEP", 1);
    F.BYTEWID = env_on("C166CC_BYTEWID", 1);
    F.ASGZ = env_on("C166CC_ASGZ", 1);
    F.PROMOORD = env_on("C166CC_PROMOORD", 1);
    F.NOLASTPAR = env_on("C166CC_NOLASTPAR", 1);
    F.SCRLEAF = env_on("C166CC_SCRLEAF", 1);
    F.ANDBREG = env_on("C166CC_ANDBREG", 1);
    F.POSTINCHB = env_on("C166CC_POSTINCHB", 1);
    F.DEREFRF = env_on("C166CC_DEREFRF", 1);
    F.LREGNARROW = env_on("C166CC_LREGNARROW", 1);
    F.HUGELDB = env_on("C166CC_HUGELDB", 1);
    F.BYTE8MOV = env_on("C166CC_BYTE8MOV", 1);
    F.SRSTALL = env_on("C166CC_SRSTALL", 1);
    F.PTRNULL = env_on("C166CC_PTRNULL", 1);
    F.SCRLOC = env_on("C166CC_SCRLOC", 1);
    F.POSTCMPD = env_on("C166CC_POSTCMPD", 1);
    F.SCRCONST = env_on("C166CC_SCRCONST", 1);
    F.POSTCMPR = env_on("C166CC_POSTCMPR", 1);
    F.STEPUSE = env_on("C166CC_STEPUSE", 1);
    F.BOOTSAVE = env_on("C166CC_BOOTSAVE", 1);
    F.SFRMVL = env_on("C166CC_SFRMVL", 1);
    F.ZBITM = env_on("C166CC_ZBITM", 1);
    F.NCALLP = env_on("C166CC_NCALLP", 1);
    F.SCRMM = env_on("C166CC_SCRMM", 1);
    F.ARGLD3 = env_on("C166CC_ARGLD3", 1);
    F.ISRCALL = env_on("C166CC_ISRCALL", 1);
    F.PREG = env_on("C166CC_PREG", 1);
    F.HOMEBLD = env_on("C166CC_HOMEBLD", 1);
    F.DIVRB = env_on("C166CC_DIVRB", 1);
    F.DIVK = env_on("C166CC_DIVK", 1);
    F.FARLRD = env_on("C166CC_FARLRD", 1);
    F.FARWD = env_on("C166CC_FARWD", 1);
    F.FARVIEW = env_on("C166CC_FARVIEW", 1);
    F.LCMPR = env_on("C166CC_LCMPR", 1);
    F.EXTKROM = env_on("C166CC_EXTKROM", 1);
    F.ALUKX = env_on("C166CC_ALUKX", 1);
    F.ALUKXAGE = env_on("C166CC_ALUKXAGE", 1);
    F.ASGSCR = env_on("C166CC_ASGSCR", 1);
    F.MEMSZ = env_on("C166CC_MEMSZ", 1);
    F.PARMM = env_on("C166CC_PARMM", 1);
    F.INTFAR = env_on("C166CC_INTFAR", 1);
    F.FARLST = env_on("C166CC_FARLST", 1);
    F.BYTELEAF = env_on("C166CC_BYTELEAF", 1);
    F.ADDRT = env_on("C166CC_ADDRT", 0);
    F.B8ST = env_on("C166CC_B8ST", 0);
    F.B8CX = env_on("C166CC_B8CX", 0);
    F.BLRFIRST = env_on("C166CC_BLRFIRST", 1);
    F.MBRFIRST = env_on("C166CC_MBRFIRST", 1);
    F.FARRD = env_on("C166CC_FARRD", 1);
    F.HUGERFIRST = env_on("C166CC_HUGERFIRST", 1);
    F.LDEST = env_on("C166CC_LDEST", 1);
    F.FARDEST = env_on("C166CC_FARDEST", 1);
    F.VOLCALL = env_on("C166CC_VOLCALL", 0);
    F.ANDLDW = env_on("C166CC_ANDLDW", 0);
    F.ORLDW = env_on("C166CC_ORLDW", 1);
    F.MULK2 = env_on("C166CC_MULK2", 1);
    F.MULK3 = env_on("C166CC_MULK3", 0);
    F.FNOPFL = env_on("C166CC_FNOPFL", 0);
    F.FARLDNB = env_on("C166CC_FARLDNB", 0);
    F.DIVFIRSTK = env_on("C166CC_DIVFIRSTK", 0);
    F.ASGCOPY = env_on("C166CC_ASGCOPY", 0);
    F.SHLMERGE = env_on("C166CC_SHLMERGE", 1);
    F.LZOR = env_on("C166CC_LZOR", 1);
    F.ADDRNL = env_on("C166CC_ADDRNL", 1);
    F.FARCMP = env_on("C166CC_FARCMP", 1);
    F.ALIASPW = env_on("C166CC_ALIASPW", 1);
    F.LTRUNCM = env_on("C166CC_LTRUNCM", 1);
    F.HUGEPAIR = env_on("C166CC_HUGEPAIR", 1);
    F.CASTREG = env_on("C166CC_CASTREG", 1);
    F.SXLATE = env_on("C166CC_SXLATE", 1);
    F.PSTNP = env_on("C166CC_PSTNP", 1);
    F.NEGCOPY = env_on("C166CC_NEGCOPY", 1);
    F.PREGLD = env_on("C166CC_PREGLD", 1);
    F.ALURMEM = env_on("C166CC_ALURMEM", 1);
    F.KCMPLD = env_on("C166CC_KCMPLD", 1);
    F.KCMPIR = env_on("C166CC_KCMPIR", 1);
    F.KCMPLDX = env_on("C166CC_KCMPLDX", 1);
    F.LSHLTMP = env_on("C166CC_LSHLTMP", 1);
    F.CACHARG = env_on("C166CC_CACHARG", 1);
    F.REGCOPYV = env_on("C166CC_REGCOPYV", 1);
    F.TERNBWJ = env_on("C166CC_TERNBWJ", 1);
    F.SCRCMPDEAD = env_on("C166CC_SCRCMPDEAD", 1);
    F.LPRODRUN = env_on("C166CC_LPRODRUN", 1);
    F.DIVFIRSTR = env_on("C166CC_DIVFIRSTR", 1);
    F.CHAINRB = env_on("C166CC_CHAINRB", 1);
    F.MEMMMS = env_on("C166CC_MEMMMS", 1);
    F.NEGRV = env_on("C166CC_NEGRV", 1);
    F.B8RCAST = env_on("C166CC_B8RCAST", 1);
    F.IDXFIRSTB = env_on("C166CC_IDXFIRSTB", 1);
    F.LSHRTMP = env_on("C166CC_LSHRTMP", 1);
    F.ZARGMEM = env_on("C166CC_ZARGMEM", 1);
    F.CHAINARR = env_on("C166CC_CHAINARR", 1);
    F.RHSCALLMW = env_on("C166CC_RHSCALLMW", 1);
    F.BYTEKEEP = env_on("C166CC_BYTEKEEP", 1);
    F.ARRINCIDX = env_on("C166CC_ARRINCIDX", 1);
    F.DIVRVW = env_on("C166CC_DIVRVW", 1);
    F.CMPCALLRV = env_on("C166CC_CMPCALLRV", 1);
    F.NEGRVSH = env_on("C166CC_NEGRVSH", 1);
    F.CMPASGM = env_on("C166CC_CMPASGM", 1);
    F.WARRBASE = env_on("C166CC_WARRBASE", 1);
    F.MBZASGFL = env_on("C166CC_MBZASGFL", 1);
    F.ROLPRIOR = env_on("C166CC_ROLPRIOR", 1);
    F.PTRADDRHS = env_on("C166CC_PTRADDRHS", 1);
    F.COPYKEEP = env_on("C166CC_COPYKEEP", 1);
    F.ZEROKEEP = env_on("C166CC_ZEROKEEP", 1);
    F.CONSTW2B = env_on("C166CC_CONSTW2B", 1);
    F.PREINCP = env_on("C166CC_PREINCP", 1);
    F.SHRBARG = env_on("C166CC_SHRBARG", 1);
    F.MDLIND = env_on("C166CC_MDLIND", 1);
    F.MDLINDST = env_on("C166CC_MDLINDST", 1);
    F.LCPIND = env_on("C166CC_LCPIND", 1);
    F.LCSH = env_on("C166CC_LCSH", 1);
    F.HUGEGPINC = env_on("C166CC_HUGEGPINC", 1);
    F.FRARRV = env_on("C166CC_FRARRV", 1);
    F.BYTEPAR2 = env_on("C166CC_BYTEPAR2", 1);
    F.UCLIM = env_on("C166CC_UCLIM", 1);
    F.UCLIM2 = env_on("C166CC_UCLIM2", 1);
    F.BITLIM2 = env_on("C166CC_BITLIM2", 1);
    F.BITNEXT = env_on("C166CC_BITNEXT", 1);
    F.POPLATE = env_on("C166CC_POPLATE", 1);
    F.TERNRELOAD = env_on("C166CC_TERNRELOAD", 1);
    F.NEXTFITK = env_on("C166CC_NEXTFITK", 1);
    F.CZNOREQ = env_on("C166CC_CZNOREQ", 1);
    F.VOLCALLW = env_on("C166CC_VOLCALLW", 1);
    F.VOLCALLWI = env_on("C166CC_VOLCALLWI", 0);
    F.HOMEPTRC = env_on("C166CC_HOMEPTRC", 0);
    F.LMULBCACHE = env_on("C166CC_LMULBCACHE", 0);
    F.NEGRVBIN = env_on("C166CC_NEGRVBIN", 0);
    F.PTRSTKEEP = env_on("C166CC_PTRSTKEEP", 0);
    F.LCALLPROT = env_on("C166CC_LCALLPROT", 0);
    F.DIVMPROT = env_on("C166CC_DIVMPROT", 0);
    F.LCALLADD = env_on("C166CC_LCALLADD", 0);
    F.CTRB80 = env_on("C166CC_CTRB80", 1);
    F.CALLSAVE2 = env_on("C166CC_CALLSAVE2", 1);
    F.ARGLD3V = env_on("C166CC_ARGLD3V", 1);
    F.CS2RVT = env_on("C166CC_CS2RVT", 1);
    F.CHAINREG = env_on("C166CC_CHAINREG", 1);
    F.VOLREADB = env_on("C166CC_VOLREADB", 1);
    F.BYTE8CALL = env_on("C166CC_BYTE8CALL", 1);
    F.LCALLSAVE = env_on("C166CC_LCALLSAVE", 1);
    F.LTRUE = env_on("C166CC_LTRUE", 1);
    F.B8CALLRF = env_on("C166CC_B8CALLRF", 1);
    F.TERNB01 = env_on("C166CC_TERNB01", 1);
    F.TERNW01 = env_on("C166CC_TERNW01", 1);
    F.TRAPI = env_on("C166CC_TRAPI", 1);
    F.CDDP = env_on("C166CC_CDDP", 1);
    F.LMDPROT = env_on("C166CC_LMDPROT", 1);
    F.MDLRB = env_on("C166CC_MDLRB", 1);
    F.CMPZONCEI = env_on("C166CC_CMPZONCEI", 1);
    F.KSUBRF = env_on("C166CC_KSUBRF", 1);
    F.LWSIGN = env_on("C166CC_LWSIGN", 1);
    F.LCMPCALL = env_on("C166CC_LCMPCALL", 1);
    F.PDCMP = env_on("C166CC_PDCMP", 1);
    F.PDCMPL = env_on("C166CC_PDCMPL", 1);
    F.DIVARG = env_on("C166CC_DIVARG", 1);
    F.BFBIT = env_on("C166CC_BFBIT", 1);
    F.BFBIT2 = env_on("C166CC_BFBIT2", 1);
    F.BFZERO = env_on("C166CC_BFZERO", 1);
    F.ALUARG = env_on("C166CC_ALUARG", 1);
    F.PDALU = env_on("C166CC_PDALU", 1);
    F.RETGTC = env_on("C166CC_RETGTC", 1);
    F.CALLSAVEH = env_on("C166CC_CALLSAVEH", 1);
    F.RHSCALLM = env_on("C166CC_RHSCALLM", 1);
    F.RMWWIDEN = env_on("C166CC_RMWWIDEN", 1);
    F.WNARROW67 = env_on("C166CC_WNARROW67", 1);
    F.WLOAD67 = env_on("C166CC_WLOAD67", 1);
    F.RFWANT = env_on("C166CC_RFWANT", 1);
    F.NEGBWANT = env_on("C166CC_NEGBWANT", 1);
    F.NEGIDX = env_on("C166CC_NEGIDX", 1);
    F.KCMPLDW = env_on("C166CC_KCMPLDW", 1);
    F.VOLVOL = env_on("C166CC_VOLVOL", 1);
    F.LARGIND = env_on("C166CC_LARGIND", 1);
    F.BITCHAIN = env_on("C166CC_BITCHAIN", 1);
    F.BITCSTMT = env_on("C166CC_BITCSTMT", 1);
    F.TERNRF = env_on("C166CC_TERNRF", 1);
    F.TERNCV = env_on("C166CC_TERNCV", 1);
    F.VOLSRC = env_on("C166CC_VOLSRC", 1);
    F.CMPZD2 = env_on("C166CC_CMPZD2", 1);
    F.CMPRST = env_on("C166CC_CMPRST", 1);
    F.VOLWNP = env_on("C166CC_VOLWNP", 1);
    F.WIDNP = env_on("C166CC_WIDNP", 1);
    F.SHRBRV = env_on("C166CC_SHRBRV", 1);
    F.BYTELF = env_on("C166CC_BYTELF", 1);
    F.SHRWIDE = env_on("C166CC_SHRWIDE", 1);
    F.LEAFHP = env_on("C166CC_LEAFHP", 1);
    F.REGLF = env_on("C166CC_REGLF", 1);
    F.VOLWNP2 = env_on("C166CC_VOLWNP2", 1);
    F.VOLBRD = env_on("C166CC_VOLBRD", 1);
    F.TERNFREE = env_on("C166CC_TERNFREE", 1);
    F.TERNBW = env_on("C166CC_TERNBW", 1);
    F.INDWIDEN = env_on("C166CC_INDWIDEN", 1);
    F.LMULK = env_on("C166CC_LMULK", 1);
    F.LMULRT = env_on("C166CC_LMULRT", 1);
    F.ARGSPILLW = env_on("C166CC_ARGSPILLW", 1);
    F.FARHUGE = env_on("C166CC_FARHUGE", 1);
    F.CMPROMX = env_on("C166CC_CMPROMX", 1);
    F.VOLLDB = env_on("C166CC_VOLLDB", 1);
    F.B8RV = env_on("C166CC_B8RV", 1);
    F.ANDLDD = env_on("C166CC_ANDLDD", 1);
    F.MASKRF = env_on("C166CC_MASKRF", 1);
    F.MULKR = env_on("C166CC_MULKR", 1);
    F.VOLRRD = env_on("C166CC_VOLRRD", 1);
    F.VOLDST = env_on("C166CC_VOLDST", 1);
    F.ONE_EXIT = env_on("ONE_EXIT", 1);
    F.CMPROM = env_on("CMPROM", 1);
    F.MDL_STMT = env_on("MDL_STMT", 1);
    F.AZO = env_on("AZO", 1);
    F.CPLW = env_on("CPLW", 1);
    F.CALLWANT = env_on("CALLWANT", 1);
    F.MDL_PROT = env_on("MDL_PROT", 1);
    F.MERGE_EXTR = env_on("MERGE_EXTR", 1);
    F.SIMPLE_DEREF = env_on("SIMPLE_DEREF", 1);
    F.FHOLD = env_on("FHOLD", 1);
    F.FRST = env_on("FRST", 1);
    F.R14C = env_on("R14C", 1);
    F.SHCNT = env_on("SHCNT", 1);
    F.USHR = env_on("USHR", 1);
    F.R83_NARROW = env_on("R83_NARROW", 1);
    F.VOL_BR = env_on("VOL_BR", 1);
    F.ANNOT = env_on("C166CC_ANN", 1);
    F.LDIV = env_on("LDIV", 1);
    F.LZHI = env_on("LZHI", 1);
    F.LRVX = env_on("LRVX", 1);
    F.LSHRN = env_on("LSHRN", 1);
    F.FARK2 = env_on("FARK2", 1);
    F.LHUGE = env_on("C166CC_LHUGE", 1);
    F.BWRNP = env_on("C166CC_BWRNP", 1);
    F.LSTMEM = env_on("C166CC_LSTMEM", 1);
    F.LOCARR = env_on("C166CC_LOCARR", 1);
    F.LPCOPY = env_on("LPCOPY", 1);
    F.LMUL = env_on("LMUL", 1);
    F.LMULH = env_on("C166CC_LMULH", 1);
    F.LMULSVW = env_on("C166CC_LMULSVW", 1);
    F.LTRUNC_OP = env_on("LTRUNC_OP", 1);
    F.ZXLATE = env_on("ZXLATE", 1);
    F.LCMPZ = env_on("LCMPZ", 1);
    F.LMULARG = env_on("LMULARG", 1);
    F.LTRCP = env_on("LTRCP", 1);
    F.SACONST = env_on("SACONST", 1);
    F.CONST_AGE = env_int("CONST_AGE", 8);
    F.BITFLD = env_on("C166CC_BITFLD", 1);
    F.MEMDECAY = env_on("C166CC_MEMDECAY", 1);
    F.BSTRIDE2 = env_on("BSTRIDE2", 1);
    F.BSTRIDE = env_on("BSTRIDE", 1);
    F.MEMCIDX = env_on("C166CC_MEMCIDX", 1);
    F.BFWRITE = env_on("C166CC_BFWRITE", 1);
    F.LIDXMV = env_on("LIDXMV", 1);
    F.FRPACKB = env_on("C166CC_FRPACKB", 1);
    F.FRCMPRF = env_on("C166CC_FRCMPRF", 1);
    F.WRBCMP = env_on("C166CC_WRBCMP", 1);
    F.FARADD = env_on("C166CC_FARADD", 1);
    F.FARHUGER = env_on("C166CC_FARHUGER", 1);
    F.FRWORD = env_on("C166CC_FRWORD", 1);
    F.LMULADD = env_on("C166CC_LMULADD", 1);
    F.SWTABTHR = env_on("C166CC_SWTABTHR", 1);
    F.LCHAIN = env_on("C166CC_LCHAIN", 1);
    F.LSXCACHE = env_on("C166CC_LSXCACHE", 1);
    F.CALLSAVER = env_on("C166CC_CALLSAVER", 1);
    F.LVOLLO = env_on("C166CC_LVOLLO", 1);
    F.LTRUNCR = env_on("C166CC_LTRUNCR", 1);
    F.CHAINRBW = env_on("C166CC_CHAINRBW", 1);
    F.B8KSUBRF = env_on("C166CC_B8KSUBRF", 1);
    F.FRARGNC = env_on("C166CC_FRARGNC", 1);
    F.LVOLLOB = env_on("C166CC_LVOLLOB", 1);
    F.BITFALSE = env_on("C166CC_BITFALSE", 1);
    F.SXIND = env_on("C166CC_SXIND", 1);
    F.ZXIND = env_on("C166CC_ZXIND", 1);
    F.BFWPTR = env_on("C166CC_BFWPTR", 1);
    F.PIDXBASE = env_on("C166CC_PIDXBASE", 1);
    F.ADDIND = env_on("C166CC_ADDIND", 1);
    F.LTRARG = env_on("C166CC_LTRARG", 1);
    F.PSTOREMEM = env_on("C166CC_PSTOREMEM", 1);
    {
        const char *v = getenv("SW_VERSION");
        if (!v) F.SW_VERSION = 430069;
        else if (strcmp(v, "430069") == 0) F.SW_VERSION = 430069;
        else if (strcmp(v, "430037") == 0) F.SW_VERSION = 430037;
        else if (strcmp(v, "430066") == 0) F.SW_VERSION = 430066;
        else if (strcmp(v, "430056") == 0) F.SW_VERSION = 430056;
        else if (strcmp(v, "430064") == 0) F.SW_VERSION = 430064;
        else if (strcmp(v, "430055") == 0) F.SW_VERSION = 430055;
        else if (strcmp(v, "430070") == 0) F.SW_VERSION = 430070;
        else if (strcmp(v, "0110C6") == 0 || strcmp(v, "0x0110C6") == 0) F.SW_VERSION = 0x0110C6;
        else if (strcmp(v, "0110AD") == 0 || strcmp(v, "0x0110AD") == 0) F.SW_VERSION = 0x0110AD;
        else if (strcmp(v, "0110AB") == 0 || strcmp(v, "0x0110AB") == 0) F.SW_VERSION = 0x0110AB;
        else if (strcmp(v, "011025") == 0 || strcmp(v, "0x011025") == 0) F.SW_VERSION = 0x011025;
        else {
            fprintf(stderr, "c166cc: invalid SW_VERSION=%s (expected MS43 430037..430070 or MS42 011025/0110AB/0110AD/0110C6)\n", v);
            exit(2);
        }
    }
    F.STCMPW = 0;
    F.BITKILLNF = 0;
    F.LMULINL = 0;
    F.DIRECT_FLASH_ADDRESSES = 0;
    F.LOW_CALIBRATION_SYMBOLS = 0;
    F.CALIBRATION_DATA_PAGES = 0;
    F.DPP3_EXTERNAL_RAM = 0;
    F.NATIVE_ASM_LABEL_ADDRESSES = 0;
    F.CANONICAL_IMAGE_NAMES = 0;
    F.CALLS_KILL_ARGUMENT_BYTES = 0;
    F.EXCLUDE_SMALL_ALU_CONSTANTS = 0;
    F.SCAN_ASSIGNMENT_NODE_FIELDS = 0;
    F.PROTECT_FAR_AND_VOLATILE_CACHES = 0;
    F.RELEASE_R2_FOR_BYTE_OPERANDS = 0;
    F.PROTECT_CACHES_FOR_CONST_AND_INDIRECT = 0;
    F.TRACK_MULTIPLY_REGISTER_LIFETIMES = 0;
    F.NEXTFIT_AFTER_MDL_STORE = 0;
    F.RETAIN_SCRATCH_ALU_CONSTANTS = 0;
    F.COMPARE_PRESERVES_MDL = 0;
    F.CONSECUTIVE_LEAF_LONG_PAIRS = 0;
    F.CACHE_MEMSET_ZERO = 0;
    F.LONG_RESET_BRANCHES_IN_LOOPS = 0;
    F.CACHE_ZERO_HIGH_WORDS = 0;
    F.MIXED_SIGN_WORD_MULTIPLIES = 0;
    F.TARGET_LONG_REGISTER_PAIRS = 0;
    F.EXTENDED_LONG_WIDENING = 0;
    F.TARGETED_LONG_ARITHMETIC = 0;
    F.SEGMENT6_ARITHMETIC_HELPERS = 0;
    F.REORDER_LONG_MULTIPLY_OPERANDS = 0;
    F.BYTE_MOVES_FOR_LONG_SHIFT8 = 0;
    F.ORDERED_LONG_SHIFT_SCRATCH = 0;
    F.LOAD_ZERO_FROM_ZEROS_REGISTER = 0;
    F.HIGH_WORD_FIRST_LONG_STORES = 0;
    F.EXTENDED_HUGE_POINTER_CONSTANTS = 0;
    F.WIDEN_WORD_INTO_LONG_ASSIGNMENT = 0;
    F.SEPARATE_FAR_NULL_ASSIGNMENT = 0;
    F.TARGETED_LONG_TRUNCATION = 0;
    F.LOAD_SIGNED_LONG_MEMORY_SHIFTS = 0;
    F.CACHE_BITFIELD_MASK_REGISTERS = 0;
    F.EXTENDED_COMPUTED_COMPARISONS = 0;
    F.WIDEN_COMPARISON_BYTE_REGISTERS = 0;
    F.PRELOAD_SPECIAL_COMPARISON_RHS = 0;
    F.PROMOTE_MIXED_BYTE_POINTER_COMPARE = 0;
    F.HOLD_LOW_RAM_ZERO_COMPARISONS = 0;
    F.REGISTER_HIGH_ADDRESS_COMPARE = 0;
    F.SIGNED_HUGE_POINTER_COMPARE = 0;
    F.TEST_STORED_FRAME_SIGN = 0;
    F.EQUALITY_TEST_AFTER_BMOVN = 0;
    F.ALTERNATE_NEGATIVE_BIT_BRANCH = 0;
    F.IMMEDIATE_ZERO_INTO_R4 = 0;
    F.DESCRIBE_VOLATILE_EXTERNAL_READS = 0;
    F.AVOID_RECENT_EXTP_REGISTERS = 0;
    F.CACHE_FAR_INDEX_PAGES = 0;
    F.FAR_COMPUTED_BYTE_INDEX = 0;
    F.REUSE_INDIRECT_ADDRESS_REGISTERS = 0;
    F.EXTEND_CALL_ARGUMENT_TEMPORARIES = 0;
    F.COPY_HUGE_POSTINCREMENT_POINTERS = 0;
    F.CACHE_LOW_FAR_WORD_READS = 0;
    F.EXTENDED_RIGHT_FIRST_EVALUATION = 0;
    F.SKIP_DIVISOR_FIRST_FOR_CONSTANTS = 0;
    F.PROTECT_DIVISION_REMAINDER_BASE = 0;
    F.PROTECT_CACHED_MULTIPLIERS = 0;
    F.CACHE_LOADED_BYTE_VARIABLES = 0;
    F.REUSE_CACHED_INCREMENT_VALUES = 0;
    F.ARRAY_ELEMENT_SFR_INDIRECT_STORES = 0;
    F.CACHE_PAGE_ADDRESS_CONSTANTS = 0;
    F.VARIABLE_FRAME_STORE_INDICES = 0;
    F.RETAIN_CONSTANT_POINTER_DISPLACEMENT = 0;
    F.VOLATILE_INDIRECT_ZERO_STORES = 0;
    F.EXTENDED_INDIRECT_MEMORY_COPIES = 0;
    F.RELOAD_MEMORY_POINTER_FOR_STORE = 0;
    F.TRACK_SELF_REFERENCING_STRUCT_STORES = 0;
    F.DIRECT_MEMORY_TO_TOP_OF_STACK = 0;
    F.VOLATILE_LOW_ADDRESS_NOT_ROM = 0;
    F.LOOKAHEAD_DIVISION_STORES = 0;
    F.CACHE_INTERNAL_RAM_BITWISE_STORES = 0;
    F.ALWAYS_TRACK_ARRAY_BYTE_CONSTANTS = 0;
    F.PRELOAD_COMPOUND_INDIRECT_RHS = 0;
    F.CLEAR_CACHE_AFTER_COMPOUND_STORE = 0;
    F.SPECIALIZED_COMPOUND_LONG_OPS = 0;
    F.DEFAULT_DPP0 = 0;
    F.DEFAULT_DPP1 = 0;
    F.DEFAULT_DPP2 = 0;
    F.DEFAULT_DPP3 = 0;
    F.EXTERNAL_RAM_START = 0;
    F.EXTERNAL_RAM_END = 0;
    F.XRAM_START = 0;
    F.XRAM_END = 0;
    F.DEFAULT_INDIRECT_CALL_ADDRESS = 0;
    F.BACKWARD_CALL_LIMIT = 0;
    F.CHAINBK = env_on("C166CC_CHAINBK", 1);
    F.BYTE8SR = env_on("C166CC_BYTE8SR", 1);
    F.LIRAMK = env_on("C166CC_LIRAMK", 1);
    F.LSHR16Z = env_on("C166CC_LSHR16Z", 1);
    F.BMASKRF = env_on("C166CC_BMASKRF", 1);
    F.FARIDXR = env_on("C166CC_FARIDXR", 1);
    F.FARPINC = env_on("C166CC_FARPINC", 1);
    F.RFWANTP = env_on("C166CC_RFWANTP", 1);
    F.NOLASTPARP = env_on("C166CC_NOLASTPARP", 1);
    F.SFRMVESFR = env_on("C166CC_SFRMVESFR", 1);
    F.PRIORWANT = env_on("C166CC_PRIORWANT", 1);
    F.PARSTIRAM = env_on("C166CC_PARSTIRAM", 1);
    F.SUBCMPIND = env_on("C166CC_SUBCMPIND", 1);
    F.BITCALLASG = env_on("C166CC_BITCALLASG", 1);
    F.BWJMPRLIM = env_on("C166CC_BWJMPRLIM", 1);
    F.PTRADDSUB = env_on("C166CC_PTRADDSUB", 1);
    F.LCONSTW = env_on("C166CC_LCONSTW", 1);
    F.SCRLONG = env_on("C166CC_SCRLONG", 1);
    F.LMULDIV = env_on("C166CC_LMULDIV", 1);
    F.MEMSETLEAF = env_on("C166CC_MEMSETLEAF", 1);
    F.TERN0CALL = env_on("C166CC_TERN0CALL", 1);

    /* Preserve the merge jump when materializing a boolean value only if requested. */
    F.BOOLNOTHR = env_on("C166CC_BOOLNOTHR", 0);
    flags_apply_global();
}

typedef struct {
    const char *option;
    int *value;
    int enabled_value;
    int group;
} FeatureOption;

enum { GROUP_NONE, GROUP_CODEGEN, GROUP_LAYOUT };
typedef struct {
    char *file;
    char *name;
    char *value;
} RecordedOption;
static RecordedOption *recorded;
static int nrecorded;

static void option_error(const char *name, const char *value) {
    fprintf(stderr, "c166cc: invalid value %s for %s\n", value ? value : "(missing)", name);
    exit(2);
}

static int parse_number(const char *s, const char *name) {
    char *end;
    long n;
    if (!s || !*s) { option_error(name, s); return 0; }
    n = strtol(s, &end, 0);
    if (*end || n <= 0 || n > 0xFFFFFF) option_error(name, s);
    return (int)n;
}

static FeatureOption features[] = {
    {"--direct-flash-addresses", &F.DIRECT_FLASH_ADDRESSES, 1, GROUP_LAYOUT},
    {"--low-calibration-symbols", &F.LOW_CALIBRATION_SYMBOLS, 1, GROUP_LAYOUT},
    {"--calibration-data-pages", &F.CALIBRATION_DATA_PAGES, 1, GROUP_LAYOUT},
    {"--dpp3-external-ram", &F.DPP3_EXTERNAL_RAM, 1, GROUP_LAYOUT},
    {"--native-asm-label-addresses", &F.NATIVE_ASM_LABEL_ADDRESSES, 1, GROUP_LAYOUT},
    {"--canonical-image-names", &F.CANONICAL_IMAGE_NAMES, 1, GROUP_NONE},
    {"--calls-kill-argument-bytes", &F.CALLS_KILL_ARGUMENT_BYTES, 1, GROUP_CODEGEN},
    {"--exclude-small-alu-constants", &F.EXCLUDE_SMALL_ALU_CONSTANTS, 1, GROUP_CODEGEN},
    {"--scan-assignment-node-fields", &F.SCAN_ASSIGNMENT_NODE_FIELDS, 1, GROUP_CODEGEN},
    {"--protect-far-and-volatile-caches", &F.PROTECT_FAR_AND_VOLATILE_CACHES, 1, GROUP_CODEGEN},
    {"--release-r2-for-byte-operands", &F.RELEASE_R2_FOR_BYTE_OPERANDS, 1, GROUP_CODEGEN},
    {"--protect-caches-for-const-and-indirect", &F.PROTECT_CACHES_FOR_CONST_AND_INDIRECT, 1, GROUP_CODEGEN},
    {"--track-multiply-register-lifetimes", &F.TRACK_MULTIPLY_REGISTER_LIFETIMES, 1, GROUP_CODEGEN},
    {"--nextfit-after-mdl-store", &F.NEXTFIT_AFTER_MDL_STORE, 1, GROUP_CODEGEN},
    {"--retain-scratch-alu-constants", &F.RETAIN_SCRATCH_ALU_CONSTANTS, 1, GROUP_CODEGEN},
    {"--compare-preserves-mdl", &F.COMPARE_PRESERVES_MDL, 1, GROUP_CODEGEN},
    {"--consecutive-leaf-long-pairs", &F.CONSECUTIVE_LEAF_LONG_PAIRS, 1, GROUP_CODEGEN},
    {"--cache-memset-zero", &F.CACHE_MEMSET_ZERO, 1, GROUP_CODEGEN},
    {"--long-reset-branches-in-loops", &F.LONG_RESET_BRANCHES_IN_LOOPS, 1, GROUP_CODEGEN},
    {"--cache-zero-high-words", &F.CACHE_ZERO_HIGH_WORDS, 1, GROUP_CODEGEN},
    {"--mixed-sign-word-multiplies", &F.MIXED_SIGN_WORD_MULTIPLIES, 1, GROUP_CODEGEN},
    {"--target-long-register-pairs", &F.TARGET_LONG_REGISTER_PAIRS, 1, GROUP_CODEGEN},
    {"--extended-long-widening", &F.EXTENDED_LONG_WIDENING, 1, GROUP_CODEGEN},
    {"--targeted-long-arithmetic", &F.TARGETED_LONG_ARITHMETIC, 1, GROUP_CODEGEN},
    {"--segment6-arithmetic-helpers", &F.SEGMENT6_ARITHMETIC_HELPERS, 1, GROUP_CODEGEN},
    {"--reorder-long-multiply-operands", &F.REORDER_LONG_MULTIPLY_OPERANDS, 1, GROUP_CODEGEN},
    {"--byte-moves-for-long-shift8", &F.BYTE_MOVES_FOR_LONG_SHIFT8, 1, GROUP_CODEGEN},
    {"--ordered-long-shift-scratch", &F.ORDERED_LONG_SHIFT_SCRATCH, 1, GROUP_CODEGEN},
    {"--load-zero-from-zeros-register", &F.LOAD_ZERO_FROM_ZEROS_REGISTER, 1, GROUP_CODEGEN},
    {"--high-word-first-long-stores", &F.HIGH_WORD_FIRST_LONG_STORES, 1, GROUP_CODEGEN},
    {"--extended-huge-pointer-constants", &F.EXTENDED_HUGE_POINTER_CONSTANTS, 1, GROUP_CODEGEN},
    {"--widen-word-into-long-assignment", &F.WIDEN_WORD_INTO_LONG_ASSIGNMENT, 1, GROUP_CODEGEN},
    {"--separate-far-null-assignment", &F.SEPARATE_FAR_NULL_ASSIGNMENT, 1, GROUP_CODEGEN},
    {"--targeted-long-truncation", &F.TARGETED_LONG_TRUNCATION, 1, GROUP_CODEGEN},
    {"--load-signed-long-memory-shifts", &F.LOAD_SIGNED_LONG_MEMORY_SHIFTS, 1, GROUP_CODEGEN},
    {"--cache-bitfield-mask-registers", &F.CACHE_BITFIELD_MASK_REGISTERS, 1, GROUP_CODEGEN},
    {"--extended-computed-comparisons", &F.EXTENDED_COMPUTED_COMPARISONS, 1, GROUP_CODEGEN},
    {"--widen-comparison-byte-registers", &F.WIDEN_COMPARISON_BYTE_REGISTERS, 1, GROUP_CODEGEN},
    {"--preload-special-comparison-rhs", &F.PRELOAD_SPECIAL_COMPARISON_RHS, 1, GROUP_CODEGEN},
    {"--promote-mixed-byte-pointer-compare", &F.PROMOTE_MIXED_BYTE_POINTER_COMPARE, 1, GROUP_CODEGEN},
    {"--hold-low-ram-zero-comparisons", &F.HOLD_LOW_RAM_ZERO_COMPARISONS, 1, GROUP_CODEGEN},
    {"--register-high-address-compare", &F.REGISTER_HIGH_ADDRESS_COMPARE, 1, GROUP_CODEGEN},
    {"--signed-huge-pointer-compare", &F.SIGNED_HUGE_POINTER_COMPARE, 1, GROUP_CODEGEN},
    {"--test-stored-frame-sign", &F.TEST_STORED_FRAME_SIGN, 1, GROUP_CODEGEN},
    {"--equality-test-after-bmovn", &F.EQUALITY_TEST_AFTER_BMOVN, 1, GROUP_CODEGEN},
    {"--alternate-negative-bit-branch", &F.ALTERNATE_NEGATIVE_BIT_BRANCH, 1, GROUP_CODEGEN},
    {"--immediate-zero-into-r4", &F.IMMEDIATE_ZERO_INTO_R4, 1, GROUP_CODEGEN},
    {"--describe-volatile-external-reads", &F.DESCRIBE_VOLATILE_EXTERNAL_READS, 1, GROUP_CODEGEN},
    {"--avoid-recent-extp-registers", &F.AVOID_RECENT_EXTP_REGISTERS, 1, GROUP_CODEGEN},
    {"--cache-far-index-pages", &F.CACHE_FAR_INDEX_PAGES, 1, GROUP_CODEGEN},
    {"--far-computed-byte-index", &F.FAR_COMPUTED_BYTE_INDEX, 1, GROUP_CODEGEN},
    {"--reuse-indirect-address-registers", &F.REUSE_INDIRECT_ADDRESS_REGISTERS, 1, GROUP_CODEGEN},
    {"--extend-call-argument-temporaries", &F.EXTEND_CALL_ARGUMENT_TEMPORARIES, 1, GROUP_CODEGEN},
    {"--copy-huge-postincrement-pointers", &F.COPY_HUGE_POSTINCREMENT_POINTERS, 1, GROUP_CODEGEN},
    {"--cache-low-far-word-reads", &F.CACHE_LOW_FAR_WORD_READS, 1, GROUP_CODEGEN},
    {"--extended-right-first-evaluation", &F.EXTENDED_RIGHT_FIRST_EVALUATION, 1, GROUP_CODEGEN},
    {"--skip-divisor-first-for-constants", &F.SKIP_DIVISOR_FIRST_FOR_CONSTANTS, 1, GROUP_CODEGEN},
    {"--protect-division-remainder-base", &F.PROTECT_DIVISION_REMAINDER_BASE, 1, GROUP_CODEGEN},
    {"--protect-cached-multipliers", &F.PROTECT_CACHED_MULTIPLIERS, 1, GROUP_CODEGEN},
    {"--cache-loaded-byte-variables", &F.CACHE_LOADED_BYTE_VARIABLES, 1, GROUP_CODEGEN},
    {"--reuse-cached-increment-values", &F.REUSE_CACHED_INCREMENT_VALUES, 1, GROUP_CODEGEN},
    {"--array-element-sfr-indirect-stores", &F.ARRAY_ELEMENT_SFR_INDIRECT_STORES, 1, GROUP_CODEGEN},
    {"--cache-page-address-constants", &F.CACHE_PAGE_ADDRESS_CONSTANTS, 1, GROUP_CODEGEN},
    {"--variable-frame-store-indices", &F.VARIABLE_FRAME_STORE_INDICES, 1, GROUP_CODEGEN},
    {"--retain-constant-pointer-displacement", &F.RETAIN_CONSTANT_POINTER_DISPLACEMENT, 1, GROUP_CODEGEN},
    {"--volatile-indirect-zero-stores", &F.VOLATILE_INDIRECT_ZERO_STORES, 1, GROUP_CODEGEN},
    {"--extended-indirect-memory-copies", &F.EXTENDED_INDIRECT_MEMORY_COPIES, 1, GROUP_CODEGEN},
    {"--reload-memory-pointer-for-store", &F.RELOAD_MEMORY_POINTER_FOR_STORE, 1, GROUP_CODEGEN},
    {"--track-self-referencing-struct-stores", &F.TRACK_SELF_REFERENCING_STRUCT_STORES, 1, GROUP_CODEGEN},
    {"--direct-memory-to-top-of-stack", &F.DIRECT_MEMORY_TO_TOP_OF_STACK, 1, GROUP_CODEGEN},
    {"--volatile-low-address-not-rom", &F.VOLATILE_LOW_ADDRESS_NOT_ROM, 1, GROUP_CODEGEN},
    {"--lookahead-division-stores", &F.LOOKAHEAD_DIVISION_STORES, 1, GROUP_CODEGEN},
    {"--cache-internal-ram-bitwise-stores", &F.CACHE_INTERNAL_RAM_BITWISE_STORES, 1, GROUP_CODEGEN},
    {"--always-track-array-byte-constants", &F.ALWAYS_TRACK_ARRAY_BYTE_CONSTANTS, 1, GROUP_CODEGEN},
    {"--preload-compound-indirect-rhs", &F.PRELOAD_COMPOUND_INDIRECT_RHS, 1, GROUP_CODEGEN},
    {"--clear-cache-after-compound-store", &F.CLEAR_CACHE_AFTER_COMPOUND_STORE, 1, GROUP_CODEGEN},
    {"--specialized-compound-long-ops", &F.SPECIALIZED_COMPOUND_LONG_OPS, 1, GROUP_CODEGEN},
    {"--copy-frame-bytes-via-register", &F.FRMEM, 0, GROUP_CODEGEN},
    {"--short-reset-branches", &F.SRSTLONG, 0, GROUP_CODEGEN},
    {"--direct-r6-r7-byte-narrowing", &F.WNARROW67, 0, GROUP_CODEGEN},
    {"--three-term-constant-multiply", &F.MULK3, 1, GROUP_CODEGEN},
    {"--keep-compare-after-far-load", &F.FNOPFL, 1, GROUP_CODEGEN},
    {"--preserve-far-byte-load-base", &F.FARLDNB, 1, GROUP_CODEGEN},
    {"--divisor-before-constant-dividend", &F.DIVFIRSTK, 1, GROUP_CODEGEN},
    {"--copy-assigned-byte-to-scratch", &F.ASGCOPY, 1, GROUP_CODEGEN},
    {"--release-volatile-call-result", &F.VOLCALLWI, 1, GROUP_CODEGEN},
    {"--compare-after-word-store", &F.STCMPW, 1, GROUP_CODEGEN},
    {"--nextfit-after-bit-kill", &F.BITKILLNF, 1, GROUP_CODEGEN},
    {"--extend-mdl-readback-protection", &F.MDLINDST, 0, GROUP_CODEGEN},
    {"--extend-mdl-indirect-protection", &F.MDLIND, 0, GROUP_CODEGEN},
    {"--cache-stack-pointer-parameters", &F.HOMEPTRC, 1, GROUP_CODEGEN},
    {"--cache-long-multiply-operands", &F.LMULBCACHE, 1, GROUP_CODEGEN},
    {"--negate-register-binary-operands", &F.NEGRVBIN, 1, GROUP_CODEGEN},
    {"--protect-stored-pointers", &F.PTRSTKEEP, 1, GROUP_CODEGEN},
    {"--cache-long-call-results", &F.LCALLPROT, 1, GROUP_CODEGEN},
    {"--inline-long-multiply", &F.LMULINL, 1, GROUP_CODEGEN},
    {"--protect-division-registers", &F.DIVMPROT, 1, GROUP_CODEGEN},
    {"--skip-long-call-addition-cache", &F.LCALLADD, 1, GROUP_CODEGEN},
    {"--skip-pointer-preload-across-left", &F.PDCMPL, 0, GROUP_CODEGEN},
    {"--preserve-boolean-merge-jumps", &F.BOOLNOTHR, 1, GROUP_NONE},
    {NULL, NULL, 0, 0}
};

static void set_layout_defaults(void) {
    F.DEFAULT_DPP0 = 0x12;
    F.DEFAULT_DPP1 = 0x14;
    F.DEFAULT_DPP2 = 0x13;
    F.DEFAULT_DPP3 = 0x03;
    F.EXTERNAL_RAM_START = 0xC000;
    F.EXTERNAL_RAM_END = 0xF000;
    F.XRAM_START = 0xE000;
    F.XRAM_END = 0xE800;
}

static int takes_value(const char *name) {
    return !strcmp(name, "--codegen-profile") || !strcmp(name, "--memory-layout") ||
           !strcmp(name, "--address-map") || !strcmp(name, "--default-indirect-call") ||
           !strcmp(name, "--default-data-pages") || !strcmp(name, "--external-ram-range") ||
           !strcmp(name, "--xram-range") ||
           !strcmp(name, "--backward-call-limit");
}

static int find_feature(const char *name, int *disable) {
    int i;
    for (i = 0; features[i].option; i++) {
        if (!strcmp(name, features[i].option)) { *disable = 0; return i; }
    }
    if (!strncmp(name, "--no-", 5)) {
        for (i = 0; features[i].option; i++)
            if (!strcmp(name + 5, features[i].option + 2)) { *disable = 1; return i; }
    }
    return -1;
}

int flags_option_is_known(const char *arg) {
    char name[128];
    const char *eq = strchr(arg, '=');
    size_t n = eq ? (size_t)(eq - arg) : strlen(arg);
    int dis;
    if (n >= sizeof name) return 0;
    memcpy(name, arg, n);
    name[n] = 0;
    if (takes_value(name)) return 1;
    return !eq && find_feature(name, &dis) >= 0;
}

static char *copy_option(const char *s) {
    char *p;
    if (!s) return NULL;
    p = malloc(strlen(s) + 1);
    if (!p) { fprintf(stderr, "c166cc: out of memory\n"); exit(2); }
    strcpy(p, s);
    return p;
}

static void apply_feature(int i, int disable) {
    FeatureOption *o = &features[i];
    int enabled = !disable;
    *o->value = enabled ? o->enabled_value : !o->enabled_value;
    if (enabled && o->value == &F.CALIBRATION_DATA_PAGES) {
        F.DEFAULT_DPP0 = 0x12; F.DEFAULT_DPP1 = 0x14;
        F.DEFAULT_DPP2 = 0x13; F.DEFAULT_DPP3 = 0x03;
    }
    if (enabled && o->value == &F.DPP3_EXTERNAL_RAM) {
        F.EXTERNAL_RAM_START = 0xC000; F.EXTERNAL_RAM_END = 0xF000;
        F.XRAM_START = 0xE000; F.XRAM_END = 0xE800;
    }
}

static void apply_recorded(const RecordedOption *r) {
    const char *n = r->name, *v = r->value;
    int i, dis;
    if (!strcmp(n, "--codegen-profile")) {
        if (strcmp(v, "tasking-inline-mul")) option_error(n, v);
        for (i = 0; features[i].option; i++)
            if (features[i].group == GROUP_CODEGEN) apply_feature(i, 0);
        F.DEFAULT_INDIRECT_CALL_ADDRESS = 0x06002A;
        F.BACKWARD_CALL_LIMIT = 0x80;
        return;
    }
    if (!strcmp(n, "--memory-layout")) {
        if (strcmp(v, "direct-512k")) option_error(n, v);
        for (i = 0; features[i].option; i++)
            if (features[i].group == GROUP_LAYOUT) apply_feature(i, 0);
        set_layout_defaults();
        return;
    }
    if (!strcmp(n, "--address-map")) {
        if (!*v) option_error(n, v);
        free(flags_address_map);
        flags_address_map = copy_option(v);
        return;
    }
    if (!strcmp(n, "--default-indirect-call")) {
        F.DEFAULT_INDIRECT_CALL_ADDRESS = parse_number(v, n);
        return;
    }
    if (!strcmp(n, "--backward-call-limit")) {
        F.BACKWARD_CALL_LIMIT = parse_number(v, n);
        return;
    }
    if (!strcmp(n, "--default-data-pages")) {
        int pages[4], k = 0;
        const char *p = v;
        for (k = 0; k < 4; k++) {
            char *end;
            long q = strtol(p, &end, 0);
            if (end == p || q < 0 || q > 1023) option_error(n, v);
            pages[k] = (int)q;
            if (k < 3) {
                if (*end != ':') option_error(n, v);
                p = end + 1;
            } else if (*end) option_error(n, v);
        }
        F.CALIBRATION_DATA_PAGES = 1;
        F.DEFAULT_DPP0 = pages[0]; F.DEFAULT_DPP1 = pages[1];
        F.DEFAULT_DPP2 = pages[2]; F.DEFAULT_DPP3 = pages[3];
        return;
    }
    if (!strcmp(n, "--external-ram-range") || !strcmp(n, "--xram-range")) {
        char *end;
        long lo, hi;
        lo = strtol(v, &end, 0);
        if (end == v || *end != ':') { option_error(n, v); return; }
        v = end + 1;
        hi = strtol(v, &end, 0);
        if (end == v || *end || lo < 0 || hi > 0x10000 || lo >= hi) option_error(n, v);
        if (!F.DPP3_EXTERNAL_RAM) {
            F.DPP3_EXTERNAL_RAM = 1;
            F.EXTERNAL_RAM_START = 0xC000; F.EXTERNAL_RAM_END = 0xF000;
            F.XRAM_START = 0xE000; F.XRAM_END = 0xE800;
        }
        if (!strcmp(n, "--external-ram-range")) {
            F.EXTERNAL_RAM_START = (int)lo; F.EXTERNAL_RAM_END = (int)hi;
        } else {
            F.XRAM_START = (int)lo; F.XRAM_END = (int)hi;
        }
        return;
    }
    i = find_feature(n, &dis);
    if (i >= 0) { apply_feature(i, dis); return; }
    option_error(n, v);
}

int flags_option_record(int argc, char **argv, int a, const char *file) {
    char *name = copy_option(argv[a]), *eq = strchr(name, '=');
    const char *value = NULL;
    int used = 1;
    RecordedOption *r;
    if (eq) {
        *eq = 0;
        value = eq + 1;
    } else if (takes_value(name)) {
        if (a + 1 >= argc) option_error(name, NULL);
        value = argv[a + 1];
        used = 2;
    }
    if (value && !takes_value(name)) option_error(name, value);
    if (file && takes_value(name)) {
        fprintf(stderr, "c166cc: %s is a global option; use * in --file-flags\n", name);
        exit(2);
    }
    recorded = realloc(recorded, sizeof *recorded * (size_t)(nrecorded + 1));
    if (!recorded) { fprintf(stderr, "c166cc: out of memory\n"); exit(2); }
    r = &recorded[nrecorded++];
    r->file = copy_option(file);
    r->name = name;
    r->value = copy_option(value);
    if (!file) apply_recorded(r);
    return used;
}

static void flags_apply_global(void) {
    int i;
    for (i = 0; i < nrecorded; i++)
        if (!recorded[i].file) apply_recorded(&recorded[i]);
}

void flags_apply_file(const char *path) {
    const char *sl = strrchr(path, '/');
    const char *base = sl ? sl + 1 : path;
    int i;
    for (i = 0; i < nrecorded; i++)
        if (recorded[i].file && !strcmp(recorded[i].file, base)) apply_recorded(&recorded[i]);
}
