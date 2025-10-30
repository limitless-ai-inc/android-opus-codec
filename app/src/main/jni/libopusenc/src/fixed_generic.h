/* Fixed-point compatibility shim for libopusenc */
/* Maps speex types to opus fixed-point macros */

#ifndef FIXED_GENERIC_H
#define FIXED_GENERIC_H

/* Use speex types for fixed-point operations in the resampler */
#define opus_val16 spx_word16_t
#define opus_val32 spx_word32_t

/* Basic fixed-point macros using speex conventions */
#define QCONST16(x,bits) ((spx_word16_t)(.5+(x)*(((spx_word32_t)1)<<(bits))))
#define MULT16_16(a,b)     (((spx_word32_t)(spx_word16_t)(a))*((spx_word32_t)(spx_word16_t)(b)))
#define MULT16_16_P15(a,b) (SHR32(ADD32(16384,MULT16_16((a),(b))),15))
#define MULT16_32_Q15(a,b) (SHR32(ADD32(16384,(((spx_word32_t)(a))*(b))),15))

#define ADD32(a,b) ((spx_word32_t)(a)+(spx_word32_t)(b))
#define SUB32(a,b) ((spx_word32_t)(a)-(spx_word32_t)(b))
#define EXTEND32(x) ((spx_word32_t)(x))
#define SHR32(a,shift) ((a)>>(shift))
#define SHL32(a,shift) ((a)<<(shift))
#define PSHR32(a,shift) (SHR32((a)+((EXTEND32(1)<<((shift))>>1)),shift))
#define SATURATE32PSHR(x,shift,a) (((x)>((a)<<(shift))) ? (a) : (((x)<(-(a)<<(shift))) ? -(a) : (PSHR32(x, shift))))
#define PDIV32(a,b) ((spx_word16_t)(((spx_word32_t)(a))/((spx_word16_t)(b))))
#define EXTRACT16(x) ((spx_word16_t)(x))

#endif /* FIXED_GENERIC_H */
