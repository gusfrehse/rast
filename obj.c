
#include "obj.h"

#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

/**
 *
 * TODO(gus):
 *
 * Faces readings are wrong:
 *  - We need to account for slashes (/) even if we just ignore them.
 *  - We need to account for negative indices. Do we treat it here (simple
 * maybe, we have num_vertices).
 *
 * Non faces:
 *  - We need to account for 'g' - also can just ignore it.
 */

struct growable {
  void* data;
  size_t size;
  size_t cap;
  size_t msize;  // member size
};

static void ggrow(struct growable* g, size_t count) {
  if (g->cap >= g->size + count) return;

  do {
    g->cap = g->cap * 1.5;
  } while (g->cap < g->size + count);

  g->data = realloc(g->data, g->msize * g->cap);
}

static struct growable gcreate(size_t msize) {
  struct growable g;
  g.size = 0;
  g.cap = 16;
  g.msize = msize;
  g.data = calloc(msize, g.cap);

  return g;
}

static void gpush(struct growable* g, size_t n, void* data) {
  ggrow(g, n);
  memcpy(&g->data[g->size], data, g->msize * n);
  g->size += n;
}

struct obj obj_from_file(char* filename) {
  FILE* f;
  char* line = NULL;
  size_t size = 0;
  ssize_t nread;
  struct obj obj;
  float* data = NULL;
  size_t data_pos = 0;
  size_t data_cap = 1024;
  data = calloc(data_cap, sizeof(float));
  struct growable vertices = gcreate(sizeof(float));
  struct growable normals = gcreate(sizeof(float));
  struct growable uvs = gcreate(sizeof(float));
  struct growable indices = gcreate(sizeof(int));

  f = fopen(filename, "r");
  if (f == NULL) {
    perror("fopen");
    exit(EXIT_FAILURE);
  }

  while ((nread = getline(&line, &size, f)) != -1) {
    // for this implementation we will assume there is only comments, vertices,
    // texture, normals and faces lines.

    if (!nread) continue;

    switch (line[0]) {
      case '#':
        continue;
      case 'v': {
        if (line[1] == ' ') {
          float v[3];
          sscanf(line + 1, "%f %f %f", &v[0], &v[1], &v[2]);
          gpush(&vertices, 3, v);
        } else if (line[1] == 't') {
          float uv[2];
          sscanf(line + 1, "%f %f", &uv[0], &uv[1]);
          gpush(&vertices, 2, uv);
        } else if (line[1] == 'n') {
          float n[3];
          sscanf(line + 1, "%f %f %f", &n[0], &n[1], &n[2]);
          gpush(&vertices, 3, n);
        }
        break;
      }
      case 'f': {
        int i[3];
        sscanf(line, "%i %i %i", &i[0], &i[1], &i[2]);
        gpush(&indices, 3, i);
        break;
      }
    }
  }

  return (struct obj) {
    .vertices = vertices.data,
    .num_vertices = vertices.size,
    .indices = indices.data,
    .num_indices = indices.size,
    .normals = normals.data,
    .num_normals = normals.size,
    .uvs = uvs.data,
    .num_uvs = uvs.size,
  };
}
