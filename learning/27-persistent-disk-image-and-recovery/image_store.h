#ifndef LEARNING27_IMAGE_STORE_H
#define LEARNING27_IMAGE_STORE_H
#include <stdint.h>
#define IMG_SLOTS 8
#define IMG_NAME 24
#define IMG_DATA 64
typedef struct { char name[IMG_NAME]; char data[IMG_DATA]; } ImageEntry;
typedef struct { ImageEntry entries[IMG_SLOTS]; } ImageStore;
void image_init(ImageStore *s);
int image_put(ImageStore *s,const char *name,const char *value);
const char *image_get(const ImageStore *s,const char *name);
int image_save(const ImageStore *s,const char *path);
int image_load(ImageStore *s,const char *path);
#endif
