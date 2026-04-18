#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <sys/stat.h>

#include "lexer.h"
#include "filesys.h"

static uint16_t read16(const unsigned char *buf)
{
    return (uint16_t)buf[0] | ((uint16_t)buf[1] << 8);
}

static uint32_t read32(const unsigned char *buf)
{
    return (uint32_t)buf[0] | ((uint32_t)buf[1] << 8) |
           ((uint32_t)buf[2] << 16) | ((uint32_t)buf[3] << 24);
}

static const char *basename_of(const char *path)
{
    const char *name = strrchr(path, '/');
    return name != NULL ? name + 1 : path;
}

static bool read_boot_sector(FAT32Image *image)
{
    unsigned char boot[512];
    if (fseek(image->fp, 0, SEEK_SET) != 0)
        return false;
    if (fread(boot, 1, sizeof(boot), image->fp) != sizeof(boot))
        return false;

    image->bytes_per_sector = read16(boot + 11);
    image->sectors_per_cluster = boot[13];
    image->reserved_sector_count = read16(boot + 14);
    image->num_fats = boot[16];

    uint16_t fat_size_16 = read16(boot + 22);
    uint32_t fat_size_32 = read32(boot + 36);
    image->fat_size = fat_size_16 != 0 ? fat_size_16 : fat_size_32;

    uint16_t total_sec_16 = read16(boot + 19);
    uint32_t total_sec_32 = read32(boot + 32);
    image->total_sectors = total_sec_16 != 0 ? total_sec_16 : total_sec_32;

    image->root_cluster = read32(boot + 44);

    if (image->bytes_per_sector == 0 || image->sectors_per_cluster == 0 ||
        image->fat_size == 0 || image->total_sectors == 0)
    {
        return false;
    }

    uint32_t data_sectors = image->total_sectors - image->reserved_sector_count -
                            ((uint32_t)image->num_fats * image->fat_size);
    image->total_clusters = data_sectors / image->sectors_per_cluster;
    image->fat_entry_count = (image->fat_size * image->bytes_per_sector) / 4;

    return true;
}

bool open_image(const char *path, FAT32Image *image)
{
    if (path == NULL || image == NULL)
        return false;

    image->fp = fopen(path, "rb");
    if (image->fp == NULL) {
        perror("Error opening image file");
        return false;
    }

    struct stat st;
    if (stat(path, &st) != 0) {
        perror("Error stating image file");
        fclose(image->fp);
        return false;
    }
    image->image_size = (uint64_t)st.st_size;

    const char *name = basename_of(path);
    strncpy(image->image_name, name, sizeof(image->image_name) - 1);
    image->image_name[sizeof(image->image_name) - 1] = '\0';
    strncpy(image->current_path, "/", sizeof(image->current_path) - 1);
    image->current_path[sizeof(image->current_path) - 1] = '\0';

    if (!read_boot_sector(image)) {
        fprintf(stderr, "Error: invalid or unreadable FAT32 boot sector\n");
        fclose(image->fp);
        return false;
    }

    return true;
}

void cleanup_image(FAT32Image *image)
{
    if (image != NULL && image->fp != NULL) {
        fclose(image->fp);
        image->fp = NULL;
    }
}

void print_info(const FAT32Image *image)
{
    if (image == NULL)
        return;

    printf("position of root cluster (in cluster #): %u\n", image->root_cluster);
    printf("bytes per sector: %u\n", image->bytes_per_sector);
    printf("sectors per cluster: %u\n", image->sectors_per_cluster);
    printf("total # of clusters in data region: %u\n", image->total_clusters);
    printf("# of entries in one FAT: %u\n", image->fat_entry_count);
    printf("size of image (in bytes): %llu\n", (unsigned long long)image->image_size);
}

bool filesys_execute(FAT32Image *image, tokenlist *tokens)
{
    if (tokens == NULL || tokens->size == 0)
        return true;

    const char *command = tokens->items[0];

    if (strcmp(command, "exit") == 0) {
        return false;
    }

    if (strcmp(command, "info") == 0) {
        print_info(image);
        return true;
    }

    fprintf(stderr, "Error: unknown command '%s'\n", command);
    return true;
}


