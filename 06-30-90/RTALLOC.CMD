rtscope.lnk to rtscope.abs &  Filename: \vrtx\rtscope\allocate.cmd
NOIC &               Do not generate new segment for register initialization
ORDER(CLASSES( &     Order segments according to class name
	rtscope_seg &                        Program code
	)) &
ADDRESSES(CLASSES( & Assign absolute address according to class name
	CODE(0F0000H) &        Specify program code start address in ROM
	))


