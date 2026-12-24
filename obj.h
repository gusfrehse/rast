/**
 * Simple OBJ reader.
 */

#ifndef RAST_OBJ_H
#define RAST_OBJ_H

#include <stddef.h>

struct obj {
  float* vertices;
  size_t num_vertices;
  int* indices;
  size_t num_indices;
  float* normals;
  size_t num_normals;
  float* uvs;
  size_t num_uvs;
};

struct obj obj_from_file(char* filename);

#endif
