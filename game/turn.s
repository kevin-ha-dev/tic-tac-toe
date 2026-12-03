.text

.global switch_player


switch_player:
    adrp x1, current_player@PAGE
    add x1, x1, current_player@PAGEOFF
    ldr w2, [x1]
    cmp w2, #1
    b.eq player_one
    b player_two

player_one:
    mov w2, #2
    str w2, [x1]
    ret


player_two:
    mov w2, #1
    str w2, [x1]
    ret

