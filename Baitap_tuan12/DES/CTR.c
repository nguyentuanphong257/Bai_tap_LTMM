#include "main.h"

void CTR_encrypt(uint8_t *plaintext,size_t len, uint8_t *ciphertext, uint64_t counter, uint64_t k[16])
{
    uint64_t keystream;
    for (int i = 0; i < len; i+=8)
    {
        keystream = DES_encrypt(counter, k); //Mã hóa từng counter
        for (int j = 0; j < 8 && (i+j)<len; j++)
        {
            ciphertext[i+j] = plaintext[i+j] ^ ((keystream >> (56 - 8*j)) & 0xFF); //Đưa 8 byte cao của keystream về đầu (big-endian) rồi xor với plaintext
        }
        counter++;
    }
}

void CTR_decrypt(uint8_t *ciphertext, size_t len, uint8_t *plaintext, uint64_t counter, uint64_t k[16])
{
    uint64_t keystream;
    for (int i = 0; i<len; i+=8)
    {
        keystream = DES_encrypt(counter, k);
        for (int j = 0; j < 8 && (i+j)<len; j++)
        {
            plaintext[i+j] = ciphertext[i+j] ^ ((keystream >> (56 - 8*j)) & 0xFF); //Đưa 8 byte cao của keystream về đầu (big-endian) rồi xor với plaintext
        }
        counter++;
    }
}