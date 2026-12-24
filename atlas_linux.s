.section .rodata
.global hdOrbit
hdOrbit:
.incbin "orbit_hd.bin"
.global plushData
plushData:
.incbin "plush.bin"
.section .note.GNU-stack,"",@progbits
