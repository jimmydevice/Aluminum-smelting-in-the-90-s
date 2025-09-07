/***********************************************************************/
/*                                                                     */
/*    Device include files for Vrtx 32 / Umac 6000 EMC pot computer    */
/*                                                                     */
/*        Version 1.0, 6-29-90, Copyright RealTime Engineering         */
/*                                                                     */
/***********************************************************************/

  	*char ftoa();
  	float ain();
  	int atype(), dtype(), din(), dio_config_val();
  	int dot(), evload(), evset(), evstart();
  	int evstop(), getnum(), iain(), loc();
  	int printf(), scanf(), setTables(), sprintf();
  	int sscanf(), sysconfig()
   struct *rctime gtime();
  	unsigned long evread();
  	void busxmt(), listen(), putc(), putc_a();
  	void putc_b(), reset_clock(), sdate(), start_clock();
  	void stime(), stop_clock()struct *date gdate();
