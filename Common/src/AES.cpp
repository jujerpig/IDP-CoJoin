#include"../include/AES.h"

namespace CoJoin
{
    block keyGenHelper(block key, block keyRcon)
	{
		keyRcon = _mm_shuffle_epi32(keyRcon, _MM_SHUFFLE(3, 3, 3, 3));
		key = _mm_xor_si128(key, _mm_slli_si128(key, 4));
		key = _mm_xor_si128(key, _mm_slli_si128(key, 4));
		key = _mm_xor_si128(key, _mm_slli_si128(key, 4));
		return _mm_xor_si128(key, keyRcon);
	}

    block AES::ecbEncBlock(const block & plaintext)
    {
        block cyphertext;
        cyphertext = _mm_xor_si128(plaintext, mRoundKey[0]);
		cyphertext = _mm_aesenc_si128(cyphertext, mRoundKey[1]);
		cyphertext = _mm_aesenc_si128(cyphertext, mRoundKey[2]);
		cyphertext = _mm_aesenc_si128(cyphertext, mRoundKey[3]);
		cyphertext = _mm_aesenc_si128(cyphertext, mRoundKey[4]);
		cyphertext = _mm_aesenc_si128(cyphertext, mRoundKey[5]);
		cyphertext = _mm_aesenc_si128(cyphertext, mRoundKey[6]);
		cyphertext = _mm_aesenc_si128(cyphertext, mRoundKey[7]);
		cyphertext = _mm_aesenc_si128(cyphertext, mRoundKey[8]);
		cyphertext = _mm_aesenc_si128(cyphertext, mRoundKey[9]);
		cyphertext = _mm_aesenclast_si128(cyphertext, mRoundKey[10]);
        return cyphertext;
    }
    
    void AES::setKey(const block & userKey)
    {
        mRoundKey[0] = userKey;
		mRoundKey[1] = keyGenHelper(mRoundKey[0], _mm_aeskeygenassist_si128(mRoundKey[0], 0x01));
		mRoundKey[2] = keyGenHelper(mRoundKey[1], _mm_aeskeygenassist_si128(mRoundKey[1], 0x02));
		mRoundKey[3] = keyGenHelper(mRoundKey[2], _mm_aeskeygenassist_si128(mRoundKey[2], 0x04));
		mRoundKey[4] = keyGenHelper(mRoundKey[3], _mm_aeskeygenassist_si128(mRoundKey[3], 0x08));
		mRoundKey[5] = keyGenHelper(mRoundKey[4], _mm_aeskeygenassist_si128(mRoundKey[4], 0x10));
		mRoundKey[6] = keyGenHelper(mRoundKey[5], _mm_aeskeygenassist_si128(mRoundKey[5], 0x20));
		mRoundKey[7] = keyGenHelper(mRoundKey[6], _mm_aeskeygenassist_si128(mRoundKey[6], 0x40));
		mRoundKey[8] = keyGenHelper(mRoundKey[7], _mm_aeskeygenassist_si128(mRoundKey[7], 0x80));
		mRoundKey[9] = keyGenHelper(mRoundKey[8], _mm_aeskeygenassist_si128(mRoundKey[8], 0x1B));
		mRoundKey[10] = keyGenHelper(mRoundKey[9], _mm_aeskeygenassist_si128(mRoundKey[9], 0x36));
    }

    block AES::ecbDecBlock(const block & cyphertext)
    {
        block plaintext;
        plaintext = _mm_xor_si128(cyphertext, mRoundKey[0]);
		plaintext = _mm_aesdec_si128(plaintext, mRoundKey[1]);
		plaintext = _mm_aesdec_si128(plaintext, mRoundKey[2]);
		plaintext = _mm_aesdec_si128(plaintext, mRoundKey[3]);
		plaintext = _mm_aesdec_si128(plaintext, mRoundKey[4]);
		plaintext = _mm_aesdec_si128(plaintext, mRoundKey[5]);
		plaintext = _mm_aesdec_si128(plaintext, mRoundKey[6]);
		plaintext = _mm_aesdec_si128(plaintext, mRoundKey[7]);
		plaintext = _mm_aesdec_si128(plaintext, mRoundKey[8]);
		plaintext = _mm_aesdec_si128(plaintext, mRoundKey[9]);
		plaintext = _mm_aesdeclast_si128(plaintext, mRoundKey[10]);
        return plaintext;
    }
}