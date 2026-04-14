#ifndef STM32F103C8T6_MACROS_H_
#define STM32F103C8T6_MACROS_H_

// ---------------------------------------
// 				Internal helper macros
//				DO NOT USE PLZZZ
// ---------------------------------------

#define _bitmask_1(b1)   (1U << (b1))
#define _bitmask_2(b1, b2)   (_bitmask_1(b1) | (1U << (b2)))
#define _bitmask_3(b1, b2, b3)   (_bitmask_2(b1, b2) | (1U << (b3)))
#define _bitmask_4(b1, b2, b3, b4)   (_bitmask_3(b1, b2, b3) | (1U << (b4)))
#define _bitmask_5(b1, b2, b3, b4, b5)   (_bitmask_4(b1, b2, b3, b4) | (1U << (b5)))
#define _bitmask_6(b1, b2, b3, b4, b5, b6)   (_bitmask_5(b1, b2, b3, b4, b5) | (1U << (b6)))
#define _bitmask_7(b1, b2, b3, b4, b5, b6, b7)   (_bitmask_6(b1, b2, b3, b4, b5, b6) | (1U << (b7)))
#define _bitmask_8(b1, b2, b3, b4, b5, b6, b7, b8)   (_bitmask_7(b1, b2, b3, b4, b5, b6, b7) | (1U << (b8)))
#define _bitmask_9(b1, b2, b3, b4, b5, b6, b7, b8, b9)   (_bitmask_8(b1, b2, b3, b4, b5, b6, b7, b8) | (1U << (b9)))
#define _bitmask_10(b1, b2, b3, b4, b5, b6, b7, b8, b9, b10) (_bitmask_9(b1, b2, b3, b4, b5, b6, b7, b8, b9) | (1U << (b10)))
#define _bitmask_11(b1, b2, b3, b4, b5, b6, b7, b8, b9, b10, b11) (_bitmask_10(b1, b2, b3, b4, b5, b6, b7, b8, b9, b10) | (1U << (b11)))
#define _bitmask_12(b1, b2, b3, b4, b5, b6, b7, b8, b9, b10, b11, b12) (_bitmask_11(b1, b2, b3, b4, b5, b6, b7, b8, b9, b10, b11) | (1U << (b12)))
#define _bitmask_13(b1, b2, b3, b4, b5, b6, b7, b8, b9, b10, b11, b12, b13) (_bitmask_12(b1, b2, b3, b4, b5, b6, b7, b8, b9, b10, b11, b12) | (1U << (b13)))
#define _bitmask_14(b1, b2, b3, b4, b5, b6, b7, b8, b9, b10, b11, b12, b13, b14) (_bitmask_13(b1, b2, b3, b4, b5, b6, b7, b8, b9, b10, b11, b12, b13) | (1U << (b14)))
#define _bitmask_15(b1, b2, b3, b4, b5, b6, b7, b8, b9, b10, b11, b12, b13, b14, b15) (_bitmask_14(b1, b2, b3, b4, b5, b6, b7, b8, b9, b10, b11, b12, b13, b14) | (1U << (b15)))
#define _bitmask_16(b1, b2, b3, b4, b5, b6, b7, b8, b9, b10, b11, b12, b13, b14, b15, b16) (_bitmask_15(b1, b2, b3, b4, b5, b6, b7, b8, b9, b10, b11, b12, b13, b14, b15) | (1U << (b16)))
#define _bitmask_17(b1, b2, b3, b4, b5, b6, b7, b8, b9, b10, b11, b12, b13, b14, b15, b16, b17) (_bitmask_16(b1, b2, b3, b4, b5, b6, b7, b8, b9, b10, b11, b12, b13, b14, b15, b16) | (1U << (b17)))
#define _bitmask_18(b1, b2, b3, b4, b5, b6, b7, b8, b9, b10, b11, b12, b13, b14, b15, b16, b17, b18) (_bitmask_17(b1, b2, b3, b4, b5, b6, b7, b8, b9, b10, b11, b12, b13, b14, b15, b16, b17) | (1U << (b18)))
#define _bitmask_19(b1, b2, b3, b4, b5, b6, b7, b8, b9, b10, b11, b12, b13, b14, b15, b16, b17, b18, b19) (_bitmask_18(b1, b2, b3, b4, b5, b6, b7, b8, b9, b10, b11, b12, b13, b14, b15, b16, b17, b18) | (1U << (b19)))
#define _bitmask_20(b1, b2, b3, b4, b5, b6, b7, b8, b9, b10, b11, b12, b13, b14, b15, b16, b17, b18, b19, b20) (_bitmask_19(b1, b2, b3, b4, b5, b6, b7, b8, b9, b10, b11, b12, b13, b14, b15, b16, b17, b18, b19) | (1U << (b20)))
#define _bitmask_21(b1, b2, b3, b4, b5, b6, b7, b8, b9, b10, b11, b12, b13, b14, b15, b16, b17, b18, b19, b20, b21) (_bitmask_20(b1, b2, b3, b4, b5, b6, b7, b8, b9, b10, b11, b12, b13, b14, b15, b16, b17, b18, b19, b20) | (1U << (b21)))
#define _bitmask_22(b1, b2, b3, b4, b5, b6, b7, b8, b9, b10, b11, b12, b13, b14, b15, b16, b17, b18, b19, b20, b21, b22) (_bitmask_21(b1, b2, b3, b4, b5, b6, b7, b8, b9, b10, b11, b12, b13, b14, b15, b16, b17, b18, b19, b20, b21) | (1U << (b22)))
#define _bitmask_23(b1, b2, b3, b4, b5, b6, b7, b8, b9, b10, b11, b12, b13, b14, b15, b16, b17, b18, b19, b20, b21, b22, b23) (_bitmask_22(b1, b2, b3, b4, b5, b6, b7, b8, b9, b10, b11, b12, b13, b14, b15, b16, b17, b18, b19, b20, b21, b22) | (1U << (b23)))
#define _bitmask_24(b1, b2, b3, b4, b5, b6, b7, b8, b9, b10, b11, b12, b13, b14, b15, b16, b17, b18, b19, b20, b21, b22, b23, b24) (_bitmask_23(b1, b2, b3, b4, b5, b6, b7, b8, b9, b10, b11, b12, b13, b14, b15, b16, b17, b18, b19, b20, b21, b22, b23) | (1U << (b24)))
#define _bitmask_25(b1, b2, b3, b4, b5, b6, b7, b8, b9, b10, b11, b12, b13, b14, b15, b16, b17, b18, b19, b20, b21, b22, b23, b24, b25) (_bitmask_24(b1, b2, b3, b4, b5, b6, b7, b8, b9, b10, b11, b12, b13, b14, b15, b16, b17, b18, b19, b20, b21, b22, b23, b24) | (1U << (b25)))
#define _bitmask_26(b1, b2, b3, b4, b5, b6, b7, b8, b9, b10, b11, b12, b13, b14, b15, b16, b17, b18, b19, b20, b21, b22, b23, b24, b25, b26) (_bitmask_25(b1, b2, b3, b4, b5, b6, b7, b8, b9, b10, b11, b12, b13, b14, b15, b16, b17, b18, b19, b20, b21, b22, b23, b24, b25) | (1U << (b26)))
#define _bitmask_27(b1, b2, b3, b4, b5, b6, b7, b8, b9, b10, b11, b12, b13, b14, b15, b16, b17, b18, b19, b20, b21, b22, b23, b24, b25, b26, b27) (_bitmask_26(b1, b2, b3, b4, b5, b6, b7, b8, b9, b10, b11, b12, b13, b14, b15, b16, b17, b18, b19, b20, b21, b22, b23, b24, b25, b26) | (1U << (b27)))
#define _bitmask_28(b1, b2, b3, b4, b5, b6, b7, b8, b9, b10, b11, b12, b13, b14, b15, b16, b17, b18, b19, b20, b21, b22, b23, b24, b25, b26, b27, b28) (_bitmask_27(b1, b2, b3, b4, b5, b6, b7, b8, b9, b10, b11, b12, b13, b14, b15, b16, b17, b18, b19, b20, b21, b22, b23, b24, b25, b26, b27) | (1U << (b28)))
#define _bitmask_29(b1, b2, b3, b4, b5, b6, b7, b8, b9, b10, b11, b12, b13, b14, b15, b16, b17, b18, b19, b20, b21, b22, b23, b24, b25, b26, b27, b28, b29) (_bitmask_28(b1, b2, b3, b4, b5, b6, b7, b8, b9, b10, b11, b12, b13, b14, b15, b16, b17, b18, b19, b20, b21, b22, b23, b24, b25, b26, b27, b28) | (1U << (b29)))
#define _bitmask_30(b1, b2, b3, b4, b5, b6, b7, b8, b9, b10, b11, b12, b13, b14, b15, b16, b17, b18, b19, b20, b21, b22, b23, b24, b25, b26, b27, b28, b29, b30) (_bitmask_29(b1, b2, b3, b4, b5, b6, b7, b8, b9, b10, b11, b12, b13, b14, b15, b16, b17, b18, b19, b20, b21, b22, b23, b24, b25, b26, b27, b28, b29) | (1U << (b30)))
#define _bitmask_31(b1, b2, b3, b4, b5, b6, b7, b8, b9, b10, b11, b12, b13, b14, b15, b16, b17, b18, b19, b20, b21, b22, b23, b24, b25, b26, b27, b28, b29, b30, b31) (_bitmask_30(b1, b2, b3, b4, b5, b6, b7, b8, b9, b10, b11, b12, b13, b14, b15, b16, b17, b18, b19, b20, b21, b22, b23, b24, b25, b26, b27, b28, b29, b30) | (1U << (b31)))
#define _bitmask_32(b1, b2, b3, b4, b5, b6, b7, b8, b9, b10, b11, b12, b13, b14, b15, b16, b17, b18, b19, b20, b21, b22, b23, b24, b25, b26, b27, b28, b29, b30, b31, b32) (_bitmask_31(b1, b2, b3, b4, b5, b6, b7, b8, b9, b10, b11, b12, b13, b14, b15, b16, b17, b18, b19, b20, b21, b22, b23, b24, b25, b26, b27, b28, b29, b30, b31) | (1U << (b32)))

#define _dispatcher_macro_bitmask(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27, _28, _29, _30, _31, _32, NAME, ...) NAME

#define _bits(...) _dispatcher_macro_bitmask(__VA_ARGS__, _bitmask_32, _bitmask_31, _bitmask_30, _bitmask_29, _bitmask_28, _bitmask_27, _bitmask_26, _bitmask_25, _bitmask_24, _bitmask_23, _bitmask_22, _bitmask_21, _bitmask_20, _bitmask_19, _bitmask_18, _bitmask_17, _bitmask_16, _bitmask_15, _bitmask_14, _bitmask_13, _bitmask_12, _bitmask_11, _bitmask_10, _bitmask_9, _bitmask_8, _bitmask_7, _bitmask_6, _bitmask_5, _bitmask_4, _bitmask_3, _bitmask_2, _bitmask_1)(__VA_ARGS__)
#define _field_bitmask(START, END) 0xFFFFFFFFU >> 31 - (END) & 0xFFFFFFFFU << (START)

// ---------------------------------------
// 				Useful macros
// ---------------------------------------

#define SET_BIT(REG32, BITPOS) ((REG32) |= 1U << (BITPOS))
#define CLR_BIT(REG32, BITPOS) ((REG32) &= ~(1U << (BITPOS)))
#define TOG_BIT(REG32, BITPOS) ((REG32) ^= 1U << (BITPOS))
#define GET_BIT(REG32, BITPOS) ((REG32) >> (BITPOS) & 1U)

#define SET_BITS(REG32, ...) ((REG32) |= _bits(__VA_ARGS__))
#define CLR_BITS(REG32, ...) ((REG32) &= ~(_bits(__VA_ARGS__)))
#define TOG_BITS(REG32, ...) ((REG32) ^= _bits(__VA_ARGS__))

#define SET_ALL_BITS(REG32) ((REG32) = 0xFFFFFFFFU)
#define CLR_ALL_BITS(REG32) ((REG32) = 0x00000000U)

#define WAIT_UNTIL_BIT_SET(REG32, BITPOS) while(!GET_BIT(REG32, BITPOS))
#define WAIT_UNTIL_BIT_CLR(REG32, BITPOS) while(GET_BIT(REG32, BITPOS))

#define MODIFY_FIELD(REG32, START, END, VALUE) ((REG32) = (((REG32) & ~(_field_bitmask(START, END))) | ((VALUE) << (START) & _field_bitmask(START, END))))
#define READ_FIELD(REG32, START, END) ((REG32) >> (START) & 0xFFFFFFFFU >> 31 - (END) + (START))

#endif /* STM32F103C8T6_MACROS_H_ */
