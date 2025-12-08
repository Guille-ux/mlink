#ifndef MLINK_OBJECT_H
#define MLINK_OBJECT_H

#include <stddef.h>
#include <stdint.h>

typedef enum {
	BLOB_METADATA,
	BLOB_RAW_CODE,
} BlobType;

typedef struct {
	BlobType type;
	size_t size;
	size_t offset; // offset respecto al inicio del primer blob
	uint8_t *blob; // Un puntero al blob binario
} Blob;

typedef struct {
	size_t n_blobs;
	Blob blobs[];
} Object;

#endif
