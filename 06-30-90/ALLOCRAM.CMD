main.lnk to main.abs &  Filename: \vrtx\rtscope\allocate.cmd
NOIC &               Do not generate new segment for register initialization
ORDER(CLASSES( &     Order segments according to class name
	CODE,CODE_END, &                        Program code
	FAR_DATA_BEG,FAR_DATA,FAR_DATA_END, &  Initialized far data 
	FAR_BSS_BEG,FAR_BSS,FAR_BSS_END, &     Uninitialized far data
	HUGE_BSS_BEG,HUGE_BSS,HUGE_BSS_END, &  Uninitialized huge data
	DATA_BEG,DATA,CONST,DATA_END, &        Initialized near data
	BSS,BSS_END, &			       Uninitialized near data
	STACK &                               Stack
	)) &
ADDRESSES(CLASSES( & Assign absolute address according to class name
	CODE(01000H), &        Specify program code start address in ram
	FAR_DATA_BEG(020000H) &  Specify program data start address in RAM
	))


