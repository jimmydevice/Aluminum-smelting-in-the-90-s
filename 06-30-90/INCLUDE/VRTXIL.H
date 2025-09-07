
                  /* VRTX C Interface Library */

extern int  sc_getc(),      sc_screate(),   sc_sinquiry(), sc_fcreate() ;
extern long sc_fclear(),    sc_finquiry(),  sc_fpend(),    sc_gtime();
extern char *sc_accept(),   *sc_gblock(),   *sc_pend(),    *sc_qaccept(),
	         *sc_qinquiry(), *sc_qpend(),    *sc_tinquiry();
extern void sc_call(),      sc_delay(),     sc_lock(),     sc_pcreate(),
            sc_pextend(),   sc_post(),      sc_putc(),     sc_qcreate(),
            sc_qpost(),     sc_rblock(),    sc_stime(),    sc_tcreate(),
            sc_tdelete(),   sc_tpriority(), sc_tresume(),  sc_tslice(),
            sc_tsuspend(),  sc_unlock(),    sc_waitc(),    sc_sdelete(),
            sc_spend(),     sc_spost(),     sc_fdelete(),  sc_fpost();
