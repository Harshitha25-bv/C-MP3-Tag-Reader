#ifndef COMMON_H
#define COMMON_H

// Read ID3 tag size
static inline unsigned int read_syncsafe(unsigned char *size)
{
    return ((unsigned int)(size[0] & 0x7F) << 21) |
           ((unsigned int)(size[1] & 0x7F) << 14) |
           ((unsigned int)(size[2] & 0x7F) << 7) |
           (unsigned int)(size[3] & 0x7F);
}

// Write ID3 tag size
static inline void write_syncsafe(unsigned char *size, unsigned int value)
{
    size[0] = (value >> 21) & 0x7F;
    size[1] = (value >> 14) & 0x7F;
    size[2] = (value >> 7) & 0x7F;
    size[3] = value & 0x7F;
}

// Read frame size
static inline unsigned int read_big_endian(unsigned char *size)
{
    return ((unsigned int)size[0] << 24) |
           ((unsigned int)size[1] << 16) |
           ((unsigned int)size[2] << 8) |
           (unsigned int)size[3];
}

// Write frame size
static inline void write_big_endian(unsigned char *size, unsigned int value)
{
    size[0] = (value >> 24) & 0xFF;
    size[1] = (value >> 16) & 0xFF;
    size[2] = (value >> 8) & 0xFF;
    size[3] = value & 0xFF;
}

#endif
