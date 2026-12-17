	.syntax			unified
	.cpu			cortex-a9
	.object_arch	armv7-a

	.section	.text.sceSha512
	.balign		2
	.thumb_func
	.thumb

	.macro	S0	_d, _s
		vshr.u64	d16, \_s, #1					// d16 = s >> 1
		vshl.u64	d17, \_s, #63					// d17 = s << 63
		vorr		\_d, d16, d17					// d   = d16 | d17 = rotr(s, 1)

		vshr.u64	d16, \_s, #8					// d16 = s >> 8
		vshl.u64	d17, \_s, #56					// d17 = s << 56
		vorr		d16, d16, d17					// d16 = d16 | d17 = rotr(s, 8)
		veor		\_d, \_d, d16					// d   = d ^ d16

		vshr.u64	d16, \_s, #7					// d16 = s >> 7
		veor		\_d, \_d, d16					// d   = d ^ d16
	.endm

	.macro	S1	_d, _s
		vshr.u64	d16, \_s, #19					// d16 = s >> 19
		vshl.u64	d17, \_s, #45					// d17 = s << 45
		vorr		\_d, d16, d17					// d   = d16 | d17 = rotr(s, 19)

		vshr.u64	d16, \_s, #61					// d16 = s >> 61
		vshl.u64	d17, \_s, #3					// d17 = s << 3
		vorr		d16, d16, d17					// d16 = d16 | d17 = rotr(s, 61)
		veor		\_d, \_d, d16					// d   = d ^ d16

		vshr.u64	d16, \_s, #6					// d16 = s >> 6
		veor		\_d, \_d, d16					// d   = d ^ d16
	.endm

	.macro	E0	_d, _s
		vshr.u64	d16, \_s, #28					// d16 = s >> 28
		vshl.u64	d17, \_s, #36					// d17 = s << 36
		vorr		\_d, d16, d17					// d  = d16 | d17 = rotr(s, 28)

		vshr.u64	d16, \_s, #34					// d16 = s >> 34
		vshl.u64	d17, \_s, #30					// d17 = s << 30
		vorr		d16, d16, d17					// d16 = d16 | d17 = rotr(s, 34)
		veor		\_d, \_d, d16					// d   = d ^ d16

		vshr.u64	d16, \_s, #39					// d16 = s >> 39
		vshl.u64	d17, \_s, #25					// d17 = s << 25
		vorr		d16, d16, d17					// d16 = d16 | d17 = rotr(s, 39)
		veor		\_d, \_d, d16					// d   = d ^ d16
	.endm

	.macro	E1	_d, _s
		vshr.u64	d16, \_s, #14					// d16 = s >> 14
		vshl.u64	d17, \_s, #50					// d17 = s << 50
		vorr		\_d, d16, d17					// d   = d16 | d17 = rotr(s, 14)

		vshr.u64	d16, \_s, #18					// d16 = s >> 18
		vshl.u64	d17, \_s, #46					// d17 = s << 46
		vorr		d16, d16, d17					// d16 = d16 | d17 = rotr(s, 18)
		veor		\_d, \_d, d16					// d   = d ^ d16

		vshr.u64	d16, \_s, #41					// d16 = s >> 41
		vshl.u64	d17, \_s, #23					// d17 = s << 23
		vorr		d16, d16, d17					// d16 = d16 | d17 = rotr(s, 41)
		veor		\_d, \_d, d16					// d   = d ^ d16
	.endm

	.macro	Ch		_d, _x, _y, _z
		veor		\_d, \_y, \_z					// d = y ^ z
		vand		\_d, \_d, \_x					// d = d & x
		veor		\_d, \_d, \_z					// d = d ^ z
	.endm

	.macro	Maj		_d, _x, _y, _z
		vorr		\_d, \_x, \_y					// d   = x | y
		vand		\_d, \_d, \_z					// d   = d & z
		vand		d16, \_x, \_y					// d16 = x & y
		vorr		\_d, \_d, d16					// d   = d | d16
	.endm

	.macro	round	_ofs, _a, _b, _c, _d, _e, _f, _g, _h
		E1			d18, \_e						// d18 = E1(e)
		vadd.i64	d18, \_h, d18					// d18 = h + E1(e)

		Ch			d19, \_e, \_f, \_g				// d19 = Ch(e,f,g)
		vadd.i64	d18, d18, d19					// d18 = d18 + d19 = h + E1(e) + Ch(e,f,g)

		vldr		d19, [a3, #\_ofs]				// d19 = [a3, ofs] = Key[I]
		vadd.i64	d18, d18, d19					// d18 = d18 + d19 = h + E1(e) + Ch(e,f,g) + Key[I]

		vldr		d19, [a1, #\_ofs]				// d19 = [a1, ofs] = W[I]
		vadd.i64	d18, d18, d19					// d18 = d18 + d19 = h + E1(e) + Ch(e,f,g) + Key[I] + W[I] = T1

		vadd.i64	\_d, \_d, d18					// d   = d + T1

		E0			\_h, \_a						// h   = E0(a)
		Maj			d19, \_a, \_b, \_c				// d19 = Maj(a,b,c)
		vadd.i64	\_h, \_h, d19					// h   = h + d19 = E0(e) + Maj(a,b,c) = T2
		vadd.i64	\_h, \_h, d18					// h   = h + d18 = T2 + T1
	.endm


// void _sceSha512Core(u_long64 *w, u_long64 *h)
	.type		_sceSha512Core, %function
	.global		_sceSha512Core
_sceSha512Core:
	.fnstart
		add			sp, sp, #-640					// sp = sp - 640
		.pad		#640

		mov			a3, sp							// a3    = sp = &W[0]
		vldm		a1!, {d0,d1,d2,d3,d4,d5,d6,d7}	// {d0-d7] = W[0-7]
		vstm		a3!, {d0,d1,d2,d3,d4,d5,d6,d7}	// W[0-7]  = {d0-d7]
		vldm		a1!, {d0,d1,d2,d3,d4,d5,d6,d7}	// {d0-d7] = W[8-15]
		vstm		a3!, {d0,d1,d2,d3,d4,d5,d6,d7}	// W[8-15] = {d0-d7]

		mov			a4, #64							// a4    = 64
sha512_w16_79_lop:
		vldr		d0, [a3, #-128]					// d0    = [a3, -128] = W[I-16]
		vldr		d1, [a3, #-120]					// d1    = [a3, -120] = W[I-15]
		vldr		d2, [a3, #-56]					// d2    = [a3, -56]  = W[I-7]
		vldr		d3, [a3, #-16]					// d3    = [a3, -16]  = W[I-2]

		vadd.i64	d0, d0, d2						// d0    = d0 + d2 = W[I-16] + W[I-7]
		S0			d4, d1							// d4    = s0(W[I-15])
		vadd.i64	d0, d0, d4						// d0    = d0 + d4
		S1			d4, d3							// d4    = s1(W[I-2])
		vadd.i64	d0, d0, d4						// d0    = d0 + d4
		vstr		d0, [a3]						// [a3]  = d0

		add			a3, a3, #8						// a3    = a3 + 8
		adds		a4, a4, #-1						// a4    = a4 - 1
		bne			sha512_w16_79_lop				// if (a4!=0) goto sha512_w16_79_lop


		vldm		a2, {d0,d1,d2,d3,d4,d5,d6,d7}	// {d0,d1,d2,d3,d4,d5,d6,d7} = h[0-7]

		mov			a1, sp							// a1 = sp = &W[0]

		movw		a3, #:lower16:key_value			// a3 = key_value
		movt		a3, #:upper16:key_value			// a3 = key_value

		mov			a4, #80							// a4 = 80
sha512_round8_lop:
		round		 0, d0, d1, d2, d3, d4, d5, d6, d7
		round		 8, d7, d0, d1, d2, d3, d4, d5, d6
		round		16, d6, d7, d0, d1, d2, d3, d4, d5
		round		24, d5, d6, d7, d0, d1, d2, d3, d4
		round		32, d4, d5, d6, d7, d0, d1, d2, d3
		round		40, d3, d4, d5, d6, d7, d0, d1, d2
		round		48, d2, d3, d4, d5, d6, d7, d0, d1
		round		56, d1, d2, d3, d4, d5, d6, d7, d0
		add			a1, a1, #64						// a1 = a1 + 64
		add			a3, a3, #64						// a3 = a3 + 64
		adds		a4, a4, #-8						// a4 = a4 - 8
		bne			sha512_round8_lop				// if (a4!=0) goto sha512_round_lop


		vldm		a2, {d16-d23}					// {d16-d23} = h[0-7]

@		vadd.i64	d0, d0, d16						// d0 = d0 + d16
@		vadd.i64	d1, d1, d17						// d1 = d1 + d17
@		vadd.i64	d2, d2, d18						// d2 = d2 + d18
@		vadd.i64	d3, d3, d19						// d3 = d3 + d19
@		vadd.i64	d4, d4, d20						// d4 = d4 + d20
@		vadd.i64	d5, d5, d21						// d5 = d5 + d21
@		vadd.i64	d6, d6, d22						// d6 = d6 + d22
@		vadd.i64	d7, d7, d23						// d7 = d7 + d23

		vadd.i64	q0, q0, q8						// d0 = d0 + d16
													// d1 = d1 + d17
		vadd.i64	q1, q1, q9						// d2 = d2 + d18
													// d3 = d3 + d19
		vadd.i64	q2, q2, q10						// d4 = d4 + d20
													// d5 = d5 + d21
		vadd.i64	q3, q3, q11						// d6 = d6 + d22
													// d7 = d7 + d23

		vstm		a2, {d0-d7}						// h[0-7] = {d0-d7}

		add			sp, sp, #+640					// sp     = sp + 640
		bx			lr								// return
	.fnend
	.size		_sceSha512Core, . - _sceSha512Core


	.section	.rodata.sceSha512
	.balign		64
	.type		key_value, %object
key_value:
	.quad	0x428A2F98D728AE22
	.quad	0x7137449123EF65CD
	.quad	0xB5C0FBCFEC4D3B2F
	.quad	0xE9B5DBA58189DBBC
	.quad	0x3956C25BF348B538
	.quad	0x59F111F1B605D019
	.quad	0x923F82A4AF194F9B
	.quad	0xAB1C5ED5DA6D8118
	.quad	0xD807AA98A3030242
	.quad	0x12835B0145706FBE
	.quad	0x243185BE4EE4B28C
	.quad	0x550C7DC3D5FFB4E2
	.quad	0x72BE5D74F27B896F
	.quad	0x80DEB1FE3B1696B1
	.quad	0x9BDC06A725C71235
	.quad	0xC19BF174CF692694
	.quad	0xE49B69C19EF14AD2
	.quad	0xEFBE4786384F25E3
	.quad	0x0FC19DC68B8CD5B5
	.quad	0x240CA1CC77AC9C65
	.quad	0x2DE92C6F592B0275
	.quad	0x4A7484AA6EA6E483
	.quad	0x5CB0A9DCBD41FBD4
	.quad	0x76F988DA831153B5
	.quad	0x983E5152EE66DFAB
	.quad	0xA831C66D2DB43210
	.quad	0xB00327C898FB213F
	.quad	0xBF597FC7BEEF0EE4
	.quad	0xC6E00BF33DA88FC2
	.quad	0xD5A79147930AA725
	.quad	0x06CA6351E003826F
	.quad	0x142929670A0E6E70
	.quad	0x27B70A8546D22FFC
	.quad	0x2E1B21385C26C926
	.quad	0x4D2C6DFC5AC42AED
	.quad	0x53380D139D95B3DF
	.quad	0x650A73548BAF63DE
	.quad	0x766A0ABB3C77B2A8
	.quad	0x81C2C92E47EDAEE6
	.quad	0x92722C851482353B
	.quad	0xA2BFE8A14CF10364
	.quad	0xA81A664BBC423001
	.quad	0xC24B8B70D0F89791
	.quad	0xC76C51A30654BE30
	.quad	0xD192E819D6EF5218
	.quad	0xD69906245565A910
	.quad	0xF40E35855771202A
	.quad	0x106AA07032BBD1B8
	.quad	0x19A4C116B8D2D0C8
	.quad	0x1E376C085141AB53
	.quad	0x2748774CDF8EEB99
	.quad	0x34B0BCB5E19B48A8
	.quad	0x391C0CB3C5C95A63
	.quad	0x4ED8AA4AE3418ACB
	.quad	0x5B9CCA4F7763E373
	.quad	0x682E6FF3D6B2B8A3
	.quad	0x748F82EE5DEFB2FC
	.quad	0x78A5636F43172F60
	.quad	0x84C87814A1F0AB72
	.quad	0x8CC702081A6439EC
	.quad	0x90BEFFFA23631E28
	.quad	0xA4506CEBDE82BDE9
	.quad	0xBEF9A3F7B2C67915
	.quad	0xC67178F2E372532B
	.quad	0xCA273ECEEA26619C
	.quad	0xD186B8C721C0C207
	.quad	0xEADA7DD6CDE0EB1E
	.quad	0xF57D4F7FEE6ED178
	.quad	0x06F067AA72176FBA
	.quad	0x0A637DC5A2C898A6
	.quad	0x113F9804BEF90DAE
	.quad	0x1B710B35131C471B
	.quad	0x28DB77F523047D84
	.quad	0x32CAAB7B40C72493
	.quad	0x3C9EBE0A15C9BEBC
	.quad	0x431D67C49C100D4C
	.quad	0x4CC5D4BECB3E42B6
	.quad	0x597F299CFC657E2A
	.quad	0x5FCB6FAB3AD6FAEC
	.quad	0x6C44198C4A475817
	.size	key_value, . - key_value
