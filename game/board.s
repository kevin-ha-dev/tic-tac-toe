.text
.global clear_board

clear_board:
    adrp x1, board@PAGE
    add x1, x1, board@PAGEOFF

    mov w2, #0

loop:
    cmp w2, #9
    b.ge clear_rows
    # address + i*4
    add x3, x1, w2, UXTW #2
    # store 0 into board[i]
    mov x4, #0
    str w4, [x3]

    #  i += 1
    add w2, w2, #1

    b loop

clear_rows:
    adrp x1, rows@PAGE
    add x1, x1, rows@PAGEOFF
    mov w2, #0
    mov x3, #0

rows_loop:
    cmp w2, #3
    b.ge clear_cols
    
    add x3, x1, w2, UXTW #2
    mov x4, #0
    str w4, [x3]

    add w2, w2, #1

    b rows_loop

clear_cols:
    adrp x1, cols@PAGE
    add x1, x1, cols@PAGEOFF
    mov w2, #0
    mov x3, #0

cols_loop:
    cmp w2, #3
    b.ge clear_diag
    
    add x3, x1, w2, UXTW #2
    mov x4, #0
    str w4, [x3]

    add w2, w2, #1

    b cols_loop

clear_diag:
    adrp x1, diag@PAGE
    add x1, x1, diag@PAGEOFF
    mov w2, #0
    mov x3, #0

diag_loop:
    cmp w2, #2
    b.ge loop_done
    
    add x3, x1, w2, UXTW #2
    mov x4, #0
    str w4, [x3]

    add w2, w2, #1

    b diag_loop

loop_done:
    adrp x1, moves_played@PAGE
    add x1, x1, moves_played@PAGEOFF
    mov w2, #0
    str w2, [x1]
    ret




.global place_mark

place_mark:
    // 0 <= i <= 8
    cmp w0, #8
    b.gt invalid_move
    cmp w0, #0
    b.lt invalid_move

    // checks if board[i] == 0
    adrp x1, board@PAGE
    add x1, x1, board@PAGEOFF
    add x2, x1, w0, UXTW #2
    ldr w3, [x2]
    cmp w3, #0
    b.ne invalid_move

    // loads current player 
    adrp x4, current_player@PAGE
    add x4, x4, current_player@PAGEOFF
    ldr w5, [x4]

    cmp w5, #1
    b.eq player_one
    b player_two


player_one:
    adrp x8, player1_symbol@PAGE
    add x8, x8, player1_symbol@PAGEOFF
    ldr w9, [x8]
    b store_mark

player_two:
    adrp x8, player2_symbol@PAGE
    add x8, x8, player2_symbol@PAGEOFF
    ldr w9, [x8]
    b store_mark

store_mark:
    str w9, [x2]

    // increament moves played and sets w0 = 1 for successful move
    adrp x6, moves_played@PAGE
    add x6, x6, moves_played@PAGEOFF
    ldr w7, [x6]
    add w7, w7, #1
    str w7, [x6]

    mov w0, #1

    ret

invalid_move:
    mov w0, #0
    ret 