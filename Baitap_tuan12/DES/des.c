#include "main.h"

uint64_t round_16(uint64_t input, uint64_t k[16])
{
    uint32_t L = (input >> 32) & 0xFFFFFFFF;
    uint32_t R = input & 0xFFFFFFFF;

    for (int i = 0; i<16; i++)
    {
        uint32_t tmp = R;
        R = L ^ f_function(R, k[i]);
        L = tmp;
    }
//Đổi chỗ L và R
    return ((uint64_t)R << 32) | L;
}

uint64_t DES_encrypt(uint64_t plaintext, uint64_t k[16])
{
    uint64_t ip_output = IP_function(plaintext);
    uint64_t round_output = round_16(ip_output, k);
    return IP_inverse_function(round_output);
};

void Daonguoc_k(uint64_t *p)
{
    uint64_t tmp;
    for (int i = 0;i<16;i++){
        tmp = *(p+i);
        *(p+i) = *(p+15-i);
        *(p+15-i) = tmp;
    }
};

//Hàm giải mã DES
uint64_t DES_decrypt(uint64_t ciphertext, uint64_t k[16])
{
    Daonguoc_k(k);
    uint64_t ip_output = IP_function(ciphertext);
    uint64_t round_output = round_16(ip_output, k);
    return IP_inverse_function(round_output);
}