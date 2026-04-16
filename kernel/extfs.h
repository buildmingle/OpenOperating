#pragma once

// -----------------------------------------------------------------
// ETFS - ext2-inspired filesystem for BuildOS.
//
// Block size: 4096 bytes
// Max file size: 12 direct + 1 indirect = (12 + 1024) × 4096 = ~4.1 MiB
// Max inodes: 1024
// Max filename: 255 chars
// Max path component depth: 16
//
// Disk layout (all offsets in 4096-byte blocks):
//   Block 0      : Boot block (unused, reserved)
//   Block 1      : Superblock
//   Block 2      : Inode bitmap  (1024 bits = 128 bytes, fits in one block)
//   Block 3      : Block bitmap  (up to 32768 bits = 4096 bytes = one block)
//   Blocks 4–19  : Inode table   (1024 inodes × 128 bytes = 16 blocks)
//   Blocks 20+   : Data blocks
// -----------------------------------------------------------------

static constexpr uint32_t ETFS_MAGIC = 0x4D594653;
static constexpr uint32_t ETFS_VERSION = 1;
static constexpr uint32_t ETFS_BLOCK_SIZE = 4096;
static constexpr uint32_t ETFS_SEC_P_BLOCK = ETFS_BLOCK_SIZE / 512;
static constexpr uint32_t ETFS_MAX_INODES = 1024;
static constexpr uint32_t ETFS_NAME_MAX = 255;
static constexpr uint32_t ETFS_DIRECT_BLOCKS = 12;
static constexpr uint32_t ETFS_PTRS_PER_BLOCK = ETFS_BLOCK_SIZE / sizeof(uint32_t);

static constexpr uint32_t ETFS_BLOCK_SUPER = 1;
static constexpr uint32_t ETFS_BLOCK_IBITMAP = 2;
static constexpr uint32_t ETFS_BLOCK_BBITMAP = 3;
static constexpr uint32_t ETFS_BLOCK_ITABLE = 4;
static constexpr uint32_t ETFS_ITABLE_BLOCKS = 32;
static constexpr uint32_t ETFS_BLOCK_DATA = ETFS_BLOCK_ITABLE + ETFS_ITABLE_BLOCKS;

static constexpr uint32_t ETFS_INODES_PER_BLOCK = ETFS_BLOCK_SIZE / 128;
static constexpr uint32_t ETFS_ROOT_INODE = 1;

static constexpr uint16_t ETFS_IFDIR  = 0x4000;
static constexpr uint16_t ETFS_IFREG  = 0x8000;
static constexpr uint16_t ETFS_PERM_RWX = 0x01FF; 

struct EtFsSuperBlock {
    uint32_t magic;
    uint32_t version;
    uint32_t block_size;
    uint32_t total_blocks;
    uint32_t free_blocks;
    uint32_t total_inodes;
    uint32_t free_inodes;
    uint32_t root_inode;
    uint32_t first_data_block;
    uint8_t _pad(4096 - 36);
};
static_assert(sizeof(EtFsSuperBlock) == 4096);

struct EtFsInode {
    uint16_t mode;
    uint16_t uid;
    uint32_t size;
    uint32_t atime;
    uint32_t mtime;
    uint32_t ctime;
    uint32_t nlinks;
    uint32_t direct[ETFS_DIRECT_BLOCKS];
    uint32_t indirect;
    uint8_t _pad[128 - 80];
};
static_assert(sizeof(EtFsInode) == 128);