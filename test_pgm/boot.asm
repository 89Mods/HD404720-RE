DMR equ $012
FDR equ $011
FSR equ $010
DCR6 equ $036
RAM_START equ $0A0
	
	org 0
	nop
	lmid 0,DMR
	lmid 0,FDR
	lmid 0,FSR
loop:
	nop
	lmid 15,DCR6
	
	redd 11
	sec
	tc
	cal delay_sub
	sedd 11
	sec
	tc
	cal delay_sub
	lbr 6
	inc b
	lrb 6
	
	nop
	sec
	tc
	br loop

delay_sub:
	lmid 0,RAM_START
	lmid 0,RAM_START+1
delay_loop:
	nop
	nop
	nop
	nop
	nop
	lai 1
	rec
	amcd RAM_START
	lmad RAM_START
	lai 0
	amcd RAM_START+1
	lmad RAM_START+1
	inemd 0, RAM_START
	br delay_loop
	inemd 11, RAM_START+1
	br delay_loop
	rtn
