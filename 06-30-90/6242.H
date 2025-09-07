/* ********************************************************************** */
/*   6242.h  --  OKI 6242 Time of Day / Date clock register definitions   */
/*  Copyright 1989, Industrial Control Resources                          */
/*                                                                        */
/*  file name:	 6242.h                                                    */
/*                                                                        */
/*  6242 - time of day / date clock routines                              */
/*                                                                        */
/*  Board: 		UMAC 6000                                              */
/*                                                                        */
/*  Date:		Apr 10, 1990             Jim Davis                         */
/*                                                                        */
/*                                                                        */
/* ********************************************************************** */


#define  tod_1_sec       0x180	        /* 1 Second BCD register */
#define  tod_10_sec      0x181	        /* 10 Second register */
#define  tod_1_min       0x182	        /* 1 Minute register */
#define  tod_10_min      0x183	        /* 10 Minute register */
#define  tod_1_hr        0x184	        /* 1 Hour register */
#define  tod_10_hr       0x185	        /* 10 Hour register */
#define  tod_1_day       0x186	        /* 1 Day register */
#define  tod_10_day      0x187	        /* 10 Days register */
#define  tod_1_mtn       0x188	        /* 1 Month register */
#define  tod_10_mtn      0x189	        /* 10 Month register */
#define  tod_1_yr        0x18A	        /* 1 Year register */
#define  tod_10_yr       0x18B	        /* 10 Year register */
#define  tod_week        0x18C	        /* Week Register */
#define  tod_ctrl_d      0x18D	        /* Control register "D" */
#define  tod_ctrl_e      0x18E	        /* Control register "E" */
#define  tod_ctrl_f      0x18F	        /* Control register "F" */

#define  tod_d_30_adj    0x08		    /* 30 second adjust bit in D */
#define  tod_d_irq       0x04		    /* IRQ flag */
#define  tod_d_busy      0x02		    /* Busy Bit */
#define  tod_d_hold      0x01		    /* Hold flag */

#define  tod_e_t1        0x08		    /* Timing STD.P select ( see man ) */
#define  tod_e_t0        0x04		    /* Timing STD.P select */
#define  tod_e_is        0x02		    /* Interrupt / std timing STD.P */
#define  tod_e_mask      0x01		    /* STD.P Disable if true */

#define  tod_f_test      0x08		    /* Make seconds count at 5.41 Khz */
#define  tod_f_24_12     0x04		    /* 12 / 24 Hour mode, See Manual */
#define  tod_f_stop      0x02		    /* Stop, Inhibit the 8192/ stage */
#define  tod_f_reset     0x01		    /* reset, Actually a SYNC input */

