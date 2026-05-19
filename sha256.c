#include <stdio.h>
#include <string.h>
#include <openssl/evp.h>
#include "sha256.h"

void compute_sha256(const char *input, char *out_hex)
{
  unsigned char digest[32]; /* SHA256 = 32 octets */
  unsigned int digest_len = 0;

  /* Nouvelle API OpenSSL 3.0 EVP */
  EVP_MD_CTX *ctx = EVP_MD_CTX_new();          /* crée le contexte */
  EVP_DigestInit(ctx, EVP_sha256());           /* initialise le hash*/
  EVP_DigestUpdate(ctx, input, strlen(input)); /* ça renvoie les données */
  EVP_DigestFinal(ctx, digest, &digest_len);   /* je récupère le résultat */
  EVP_MD_CTX_free(ctx);                        /* libère la mémoire */

  /* Convertir les 32 octets en 64 caractères hexa */
  for (int i = 0; i < 32; i++)
  {
    sprintf(out_hex + (i * 2), "%02x", digest[i]);
  }
  out_hex[64] = '\0';
}