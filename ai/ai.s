// make win move, block player opps win move, random (middle, corner, or middle of sides)
// 0 empty, 1 is user, -1 is

// x0 is board, w1 is player, x9 lines
//w2 is i


.global opponent_move

.text

opponent_move: // use the others to do this
	stp x19, x30, [sp, #-16]!
	mov x19, x0
	
	mov x0, x19
	bl win_move
	cmp w0, #0
	b.ge opp_done
	
	mov x0, x19
	bl block_opp_win
	cmp w0, #0
	b.ge opp_done
	
	mov x0, x19
	bl random_choose
	
opp_done:
	ldp x19, x30, [sp], #16
	ret
	
//////////////////////////

win_move: // make the winning move
	mov w1, #-1
	b line_check

block_opp_win: // block opponent players winning move
	mov w1, #1
	b line_check
	
random_choose:
	stp x19, x30, [sp, #-16]!
	mov x19, x0
	
	ldr w2, [x19, #16]
	cbnz w2, rand_corners
	mov w0, #4
	b rand_done
	
rand_corners: 
	mov x0, x19
	adrp x1, corner@PAGE 
	add x1, x1, corner@PAGEOFF
	
	mov w2, #4
	bl first_emp
	
	cmp w0, #0
	b.ge rand_done
	
	mov x0, x19
	
	adrp x1, side_mids@PAGE
	add x1, x1, side_mids@PAGEOFF
	mov w2, #4
	bl first_emp
	
	
	
rand_done:

	ldp x19, x30, [sp], #16
	ret
	
/////////////////////////////////////
	
line_check: 

	adrp x9, lines@PAGE
	add x9, x9, lines@PAGEOFF
	
	mov w2, #0       // i 
	
check_outer: // outer loop - checkc lines

	cmp w2, #8
	b.ge none
	mov w3, #0      // player's move thing
	mov w4, #-1            // position
	mov w5, #0       // j
	
check_inner: // inner loop - the values in the lines

	cmp w5, #3
	b.ge pwin_check // player winning? check
	
	add w6, w2, w2, lsl #1
	add w6, w6, w5
	ldrb w7, [x9, x6] // positon of current value in line
	ldr w8, [x0, x7, lsl #2] // wha in the value
	
	cmp w8, w1
	b.eq pmove		// payer move here
	cbz w8, empty // nothing in spot
	b move_again // just move nothing to do
	
pmove: // players thing 
	add w3, w3, #1
	b move_again
	
empty:
	mov w4, w7
	
move_again: 
	add w5, w5, #1
	b check_inner
	
pwin_check:

	cmp w3, #2
	b.ne not_two	// not two spots
	cmp w4, #0
	b.lt not_two	// no splace to put in
	mov w0, w4
	ret
	
not_two:
	add w2, w2, #1
	b check_outer
	
none:
	mov w0, #-1
	ret

///////////////////////////////////////

first_emp:
	mov w3, #0   // i = 0
	
find_loop:
	cmp w3, w2
	b.ge not_found
	
	ldrb w4, [x1, x3]
	ldr w5, [x0, x4, lsl #2]
	
	cbz w5, found
	add w3, w3, #1
	b find_loop
	
found: 
	mov w0, w4
	ret
	
not_found: 
	mov w0, #-1
	ret
       
.section __TEXT,__const
lines:  .byte 0, 1, 2, 3, 4, 5, 6, 7, 8, 0, 3, 6, 1, 4, 7, 2, 5, 8, 0, 4, 8, 2, 4, 6
corner: .byte 0, 2, 6, 8
side_mids:  .byte 1, 3, 5, 7
        
