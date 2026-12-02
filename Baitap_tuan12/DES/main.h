#ifndef MAIN_H
#define MAIN_H

#include <stdio.h>
#include <stdint.h>
#include <string.h>

extern int IP[64];

uint64_t IP_function(uint64_t plaintext);
uint64_t IP_inverse_function(uint64_t input);

//Hàm vòng f
uint32_t P_function(uint32_t input);
uint64_t E_function(uint32_t input);
uint32_t f_function(uint32_t R, uint64_t ki);
uint64_t PC1_function(uint64_t key);
uint64_t PC2_function(uint64_t input);
uint64_t left_shift(uint64_t input, int s);
void gen_subkey(uint64_t key, uint64_t k[16]);
uint64_t round_16(uint64_t input, uint64_t k[16]);

//Hàm mã hóa
uint64_t DES_encrypt(uint64_t plaintext, uint64_t k[16]);
//Hàm giải mã
uint64_t DES_decrypt(uint64_t ciphertext, uint64_t k[16]);
void Daonguoc_k(uint64_t k[16]);

//Hàm mã hóa CTR
void CTR_encrypt(uint8_t *plaintext, size_t len, uint8_t *ciphertext, uint64_t counter, uint64_t k[16]);
void CTR_decrypt(uint8_t *ciphertext, size_t len, uint8_t *plaintext, uint64_t counter, uint64_t k[16]);

#endif