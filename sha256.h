#ifndef SHA256_H
#define SHA256_H

/* 64 caractères hexa + '\0' */
#define SHA256_HEX_LEN 65

/*
 * Calcule le SHA256 de la chaîne le retourne en hexadécimal dans out_hex
 * out_hex doit faire au moins 65 octets
 */
void compute_sha256(const char *input, char *out_hex);

#endif