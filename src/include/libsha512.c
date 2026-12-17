#include <psp2/types.h>
#include "libsha512.h"

#ifdef __cplusplus
extern "C" {
#endif

extern void _sceSha512Core(SceUInt64 *blk, SceUInt64 *h);

#ifdef __cplusplus
}
#endif

static __inline__ void _sceSha512SwapEndian(SceUInt64 *dst, const SceUInt64 *src, SceUInt32 len);

static __inline__ void _sceSha512Memcpy(void *pDst, const void *pSrc, SceUInt32 uiSize);

static __inline__ void _sceSha512SwapEndian(SceUInt64 *dst, const SceUInt64 *src, SceUInt32 len)
{
	SceUInt32 i;
	for (i=0; i<len; i++) {
		union {
			SceUInt64 ull;
			SceUInt32 ui[2];
		} s, d;
		s.ull   = src[i];
		d.ui[1] = __builtin_bswap32(s.ui[0]);
		d.ui[0] = __builtin_bswap32(s.ui[1]);
		dst[i]  = d.ull;
	}
	return;
}

static __inline__ void _sceSha512Memcpy(void *pDst, const void *pSrc, SceUInt32 uiSize)
{
	SceUChar8 *pd = (SceUChar8 *)pDst;
	const SceUChar8 *ps = (const SceUChar8 *)pSrc;
	SceUInt32 i;
	for (i=0; i<uiSize; i++) {
		*pd++ = *ps++;
	}
	return;
}

SceInt32 sceSha512Digest(const void *plain, SceUInt32 len, SceUChar8 *digest)
{
	SceSha512Context ctx;

	if (plain == NULL || digest == NULL) {
		return (SCE_SHA512_ERROR_INVALID_POINTER);
	}

	sceSha512BlockInit(&ctx);
	sceSha512BlockUpdate(&ctx, plain, len);
	sceSha512BlockResult(&ctx, digest);
	return (0);
}

int sceSha512BlockInit(SceSha512Context *pContext)
{
	if (!pContext) {
		return (SCE_SHA512_ERROR_INVALID_POINTER);
	}
	pContext->h[0] = 0x6A09E667F3BCC908ULL;
	pContext->h[1] = 0xBB67AE8584CAA73BULL;
	pContext->h[2] = 0x3C6EF372FE94F82BULL;
	pContext->h[3] = 0xA54FF53A5F1D36F1ULL;
	pContext->h[4] = 0x510E527FADE682D1ULL;
	pContext->h[5] = 0x9B05688C2B3E6C1FULL;
	pContext->h[6] = 0x1F83D9ABFB41BD6BULL;
	pContext->h[7] = 0x5BE0CD19137E2179ULL;
	pContext->usRemains  = 0;
	pContext->usComputed = 0;
	pContext->ullTotalLen = 0;
	return (0);
}

SceInt32 sceSha512BlockUpdate(SceSha512Context *pContext, const void *plain, SceUInt32 len)
{
	union {
		SceUChar8 b[SCE_SHA512_BLOCK_SIZE];
		SceUInt32 ui[SCE_SHA512_BLOCK_SIZE / 4];
		SceUInt64 ull[SCE_SHA512_BLOCK_SIZE / 8];
	} blk;
	SceUInt32 n;

	if (!pContext || !plain) {
		return (SCE_SHA512_ERROR_INVALID_POINTER);
	}
	if (pContext->usRemains >= SCE_SHA512_BLOCK_SIZE) {
		return (SCE_SHA512_ERROR_INVALID_STATE);
	}

	pContext->ullTotalLen += len;
	n = pContext->usRemains + len;

	while (n >= SCE_SHA512_BLOCK_SIZE) {
		if (pContext->usRemains > 0) {
			SceUInt32 cont = SCE_SHA512_BLOCK_SIZE - pContext->usRemains;
			_sceSha512Memcpy(blk.b, pContext->buf, pContext->usRemains);
			_sceSha512Memcpy(&blk.b[pContext->usRemains], plain, cont);
			pContext->usRemains = 0;
			plain = (const SceUChar8 *)plain + cont;
		} else {
			_sceSha512Memcpy(blk.b, plain, SCE_SHA512_BLOCK_SIZE);
			plain = (const SceUChar8 *)plain + SCE_SHA512_BLOCK_SIZE;
		}
		_sceSha512SwapEndian(blk.ull, blk.ull, (SCE_SHA512_BLOCK_SIZE / 8));

		_sceSha512Core(blk.ull, pContext->h);

		n -= SCE_SHA512_BLOCK_SIZE;
	}
	if (n > 0) {
		_sceSha512Memcpy(&pContext->buf[pContext->usRemains], plain, (n - pContext->usRemains));
	}
	pContext->usRemains = (SceUInt16)n;
	pContext->usComputed = 0;
	return (0);
}

SceInt32 sceSha512BlockResult(SceSha512Context *pContext, SceUChar8 *digest)
{
	if (!pContext || !digest) {
		return (SCE_SHA512_ERROR_INVALID_POINTER);
	}
	if (pContext->usComputed==0) {
		union {
			SceUChar8 b[SCE_SHA512_BLOCK_SIZE];
			SceUInt32 ui[SCE_SHA512_BLOCK_SIZE / 4];
			SceUInt64 ull[SCE_SHA512_BLOCK_SIZE / 8];
		} blk;
		SceUInt64 h[8];

		SceUInt32 n;
		SceUInt32 i;
		n = pContext->usRemains;

		for (i=0; i<(SCE_SHA512_BLOCK_SIZE / 4); i++) {
			blk.ui[i] = 0;
		}
		_sceSha512Memcpy(blk.b, pContext->buf, n);
		blk.b[n] = 0x80;

		_sceSha512Memcpy(h, pContext->h, sizeof(h));
		if (n >= (SCE_SHA512_BLOCK_SIZE - 16)) {
			_sceSha512SwapEndian(blk.ull, blk.ull, (SCE_SHA512_BLOCK_SIZE / 8));

			_sceSha512Core(blk.ull, h);

			for (i=0; i<(SCE_SHA512_BLOCK_SIZE / 4); i++) {
				blk.ui[i] = 0;
			}
		}
		for (i=0; i<16; i++) {
			if (i < 8) {
				blk.b[SCE_SHA512_BLOCK_SIZE - 16 + i] = 0;
			} else {
				blk.b[SCE_SHA512_BLOCK_SIZE - 16 + i] = (SceUChar8)((pContext->ullTotalLen<<3) >> ((15 - i)*8));
			}
		}
		_sceSha512SwapEndian(blk.ull, blk.ull, (SCE_SHA512_BLOCK_SIZE / 8));

		_sceSha512Core(blk.ull, h);

		_sceSha512SwapEndian(h, h, 8);

		_sceSha512Memcpy(pContext->result, h, SCE_SHA512_DIGEST_SIZE);
		pContext->usComputed = 1;
	}
	_sceSha512Memcpy(digest, pContext->result, SCE_SHA512_DIGEST_SIZE);
	return (0);
}