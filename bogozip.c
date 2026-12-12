// BogoZIP - the library for compressing files by BogoZIP algorithm

#include <stdint.h>
#include <stddef.h>
#include <string.h>

void hash(
    uint8_t *const restrict output,
    const size_t outputSize,
    const void *const restrict input,
    const size_t inputSize
) {
    static const uint32_t IV[8] = {
        0x6A09E667u, 0xBB67AE58u, 0x3C6EF372u, 0xA54FF53Au,
        0x510E527Fu, 0x9B05688Cu, 0x1F83D9ABu, 0x5BE0CD19u
    };
    static const uint8_t MSG_PERM[16] = {
        2, 6, 3, 10, 7, 0, 4, 13, 1, 11, 12, 5, 9, 14, 15, 8
    };
    static const uint8_t G_IDX[8][4] = {
        {0, 4,  8, 12}, {1, 5,  9, 13}, {2, 6, 10, 14}, {3, 7, 11, 15},
        {0, 5, 10, 15}, {1, 6, 11, 12}, {2, 7,  8, 13}, {3, 4,  9, 14}
    };

    #define CHUNK_START 1u << 0
    #define CHUNK_END   1u << 1
    #define PARENT      1u << 2
    #define ROOT        1u << 3

    const uint8_t *inBytes = (const uint8_t *)input;
    uint32_t cvStack[54][8];
    size_t /* потом короче */

struct BogoZipArchiveHeader {
    uint8_t signature[4];
    uint32_t blockSize;
    uint32_t blocksCount;
    uint32_t flags;
};

void BogoZipCompressFile(
    uint8_t *const restrict destination,
    const size_t destinationSize,
    size_t *const restrict destinationWritten,
    struct BogoZipArchiveHeader *const restrict header,
    const uint8_t *const restrict source,
    const size_t sourceSize,
    const uint16_t blockSize,
    const uint16_t blocksCount
) {

