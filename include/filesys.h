#ifndef FILESYS_H
#define FILESYS_H

#include "lexer.h"
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

typedef struct {
    FILE *fp;
    char image_name[256];
    char current_path[256];

    uint16_t bytes_per_sector;
    uint8_t sectors_per_cluster;
    uint16_t reserved_sector_count;
    uint8_t num_fats;
    uint32_t fat_size;
    uint32_t total_sectors;
    uint32_t root_cluster;
    uint32_t total_clusters;
    uint32_t fat_entry_count;
    uint64_t image_size;
} FAT32Image;

bool open_image(const char *path, FAT32Image *image);
void cleanup_image(FAT32Image *image);
void print_info(const FAT32Image *image);
bool filesys_execute(FAT32Image *image, tokenlist *tokens);

#endif