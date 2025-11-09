

#include <string.h>
using namespace std;
const char* chBase64 = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

const unsigned char Base64Ch_2_AnsiCh[128] = {
	0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xE0,0xF0,0xFF,0xFF,0xF1,0xFF,0xFF,
	0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,
	0xE0,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0x3E,0xFF,0xF2,0xFF,0x3F,
	0x34,0x35,0x36,0x37,0x38,0x39,0x3A,0x3B,0x3C,0x3D,0xFF,0xFF,0xFF,0x00,0xFF,0xFF,
	0xFF,0x00,0x01,0x02,0x03,0x04,0x05,0x06,0x07,0x08,0x09,0x0A,0x0B,0x0C,0x0D,0x0E,
	0x0F,0x10,0x11,0x12,0x13,0x14,0x15,0x16,0x17,0x18,0x19,0xFF,0xFF,0xFF,0xFF,0xFF,
	0xFF,0x1A,0x1B,0x1C,0x1D,0x1E,0x1F,0x20,0x21,0x22,0x23,0x24,0x25,0x26,0x27,0x28,
	0x29,0x2A,0x2B,0x2C,0x2D,0x2E,0x2F,0x30,0x31,0x32,0x33,0xFF,0xFF,0xFF,0xFF,0xFF
};



int base64_encode(char* _inBuf, int _inCount, char* _outBuf)
{

	unsigned char b0, b1, b2;
	unsigned char* inBuf = (unsigned char*)_inBuf;
	const char* chBase64_ = chBase64;



	int soutlen = ((_inCount + 2) / 3) * 4;

	if ((inBuf == NULL) || (_inCount < 0) || _outBuf == NULL) return -1;	// 参数错误.

	int i = _inCount;
	while (i > 0)
	{
		if (i >= 3)  //剩余字节数.
		{	// 将3字节数据转换成4个ASCII字符.
			b0 = *inBuf++;
			b1 = *inBuf++;
			b2 = *inBuf++;

			*_outBuf++ = chBase64_[b0 >> 2];
			*_outBuf++ = chBase64_[((b0 << 4) | (b1 >> 4)) & 0x3F];
			*_outBuf++ = chBase64_[((b1 << 2) | (b2 >> 6)) & 0x3F];
			*_outBuf++ = chBase64_[b2 & 0x3F];
		}
		else
		{
			b0 = *inBuf++;
			if (i == 2)b1 = *inBuf++; else b1 = 0;

			*_outBuf++ = chBase64_[b0 >> 2];
			*_outBuf++ = chBase64_[((b0 << 4) | (b1 >> 4)) & 0x3F];
			*_outBuf++ = (i == 1) ? '=' : chBase64_[(b1 << 2) & 0x3F];
			*_outBuf++ = '=';
		}
		i -= 3;
	} // End for i
	*_outBuf++ = 0;	// 添加字符串结束标记.
	return soutlen;
}

int base64_decode(const char* _inBuf, int _inCount, char* _outBuf)
{
	int i, j, rlen;
	unsigned char b[4] = { 0 };
	if ((_inBuf == NULL) || (_inCount < 0) || _outBuf == NULL)
		return -1;	// 参数错误.

	if (_inCount == 0)_inCount = (int)strlen(_inBuf);
	rlen = (_inCount >> 2) * 3;
	i = 0;
	while (i < _inCount)   //for (i = 0; i < _inCount; i += 4)
	{
		j = 0;
		do
		{
			if (*_inBuf == 61)break; 	// 只检查填充字符 '='，四个节字一段，不可能取到字符串结尾符'\0' .
			b[j++] = Base64Ch_2_AnsiCh[*_inBuf++];
		} while (j < 4);

		if (j == 4)
		{
			*_outBuf++ = (b[0] << 2) | (b[1] >> 4);  //0b00123456<<2=0b12345600 | 0b00123456>>4=0b00000012
			*_outBuf++ = (b[1] << 4) | (b[2] >> 2);  //0b00123456<<4=0b34560000 | 0b00123456>>2=0b00001234
			*_outBuf++ = (b[2] << 6) | b[3];		 //0b00123456<<6=0b56000000 | 0b00123456
		}
		else if (j == 3)
		{											// 有效2字节，有1个填充，只用到2+(2/3)个base64字符6*(2+(2/3))=16Bits 刚好2字节
			*_outBuf++ = (b[0] << 2) | (b[1] >> 4); //0b00123456<<2=0b12345600 | 0b00123456>>4=0b00000012
			*_outBuf++ = (b[1] << 4) | (b[2] >> 2); //0b00123456<<4=0b34560000 | 0b00123456>>2=0b00001234
			rlen = (i >> 2) * 3 + 2;
			break;
		}
		else
		{											// 有效1字节，有2个填充，只用到1+(1/3)个base64字符 6*(1+(1/3))=8Bits 刚好1字节
			*_outBuf++ = (b[0] << 2) | (b[1] >> 4); //0b00123456<<2=0b12345600 | 0b00123456>>4=0b00000012
			rlen = (i >> 2) * 3 + 1;
			break;
		}
		i += 4;
	}
	*_outBuf = 0;
	return rlen;
}


char* RC4(char* C, char* key)
{
	int S[256] = { 0 };
	int T[256] = { 0 };

	int  count = 0;
	count = strlen(key);

	for (int i = 0; i < 256; i++)
	{
		S[i] = i;
		int tmp = i % count;
		T[i] = key[tmp];
	}

	int j = 0;

	for (int i = 0; i < 256; i++)
	{
		j = (j + S[i] + T[i]) % 256;
		int tmp;
		tmp = S[j];
		S[j] = S[i];
		S[i] = tmp;
	}

	int length = 0;
	length = strlen(C);

	int i;
	i = 0, j = 0;

	for (int p = 0; p < length; p++)
	{

		i = (i + 1) % 256;
		j = (j + S[i]) % 256;
		int tmp;
		tmp = S[j];
		S[j] = S[i];
		S[i] = tmp;

		int k = S[(S[i] + S[j]) % 256];
		C[p] = C[p] ^ k;
	}

	return C;
}

