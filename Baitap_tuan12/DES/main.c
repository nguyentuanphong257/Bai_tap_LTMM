#include "main.h"

void print_binary64(uint64_t value)
{
    for (int i = 63; i >= 0; i--)
    {
        printf("%llu", (value >> i) & 1);
    }
    printf("\n");
}

uint64_t Nhap_plaintext()
{
    uint64_t plaintext;
    printf("Nhap plaintext (hex): ");
    scanf("%llx", &plaintext);
    return plaintext;
}

uint64_t Nhap_key()
{
    uint64_t key;
    printf("Nhap key (hex): ");
    scanf("%llx", &key);
    return key;
}

 // Test vector 1
uint8_t plaintext1[] = "Hello DES!";
uint64_t key1 = 0x133457799BBCDFF1;
uint64_t counter1 = 0x1234567890ABCDEF;

// Test vector 2
uint8_t plaintext2[] = "ABCDEFGH";
uint64_t key2 = 0x133457799BBCDFF1;
uint64_t counter2 = 0x0123456789ABCDEF;

// Test vector 3
uint8_t plaintext3[] = "CTR mode with DES";
uint64_t key3 = 0x0E329232EA6D0D73;
uint64_t counter3 = 0x8787878787878787;

int main(){
    int choice;
    uint8_t *plaintext;
    uint64_t key, counter, k[16];

    printf("Chon test vector (1-3): ");
    if (scanf("%d", &choice) != 1)
    {
        return 1;
    }
    switch (choice)
    {
        case 1:
            plaintext = plaintext1;
            key = key1;
            counter = counter1;
            break;
        case 2:
            plaintext = plaintext2;
            key = key2;
            counter = counter2;
            break;
        case 3:
            plaintext = plaintext3;
            key = key3;
            counter = counter3;
            break;
        default:
            printf("Lua chon khong hop le!\n");
            return 1;
    }
    size_t len = strlen((char *)plaintext);
    uint8_t ciphertext[len];
    uint8_t recovered[len];

    // Sinh 16 subkey
    gen_subkey(key, k);

    // Mã hóa CTR
    CTR_encrypt(plaintext, len, ciphertext, counter, k);

    printf("Ciphertext: ");
    for (size_t i = 0; i < len; i++)
    {
        printf("%02X ",ciphertext[i]);
    }
    printf("\n");

    // Giải mã CTR
    CTR_decrypt(ciphertext, len, recovered, counter, k);
    printf("Plaintext: ");
    for (size_t i = 0; i < len; i++)
    {
        printf("%c", recovered[i]);
    }
    printf("\n");
    return 0;
}